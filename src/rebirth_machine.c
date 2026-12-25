#include "global.h"
#include "decompress.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "item.h"
#include "main.h"
#include "malloc.h"
#include "move.h"
#include "palette.h"
#include "party_menu.h"
#include "pokemon.h"
#include "pokemon_storage_system.h"
#include "post_game.h"
#include "random.h"
#include "rebirth.h"
#include "rtc.h"
#include "script.h"
#include "sound.h"
#include "sprite.h"
#include "string_util.h"
#include "task.h"
#include "trig.h"
#include "constants/event_objects.h"
#include "constants/map_event_ids.h"
#include "constants/map_types.h"
#include "constants/rgb.h"
#include "constants/songs.h"

// REBIRTH: the machine in the lab that makes one creature out of two REGIS, and takes it apart again.
// The scene is in data/scripts/rebirth.inc, the creatures are in src/rebirth.c

#define DAYS_AFTER_MERGE  1
#define DAYS_AFTER_SPLIT  3
#define DAYS_UNTIL_VISIT  2 // after you caught all six, and after every visitor

#define STATE_CASTLE 38
#define STATE_STORY_OVER 40

static struct Pokemon *GetPlayerMon(u32 slot)
{
    return &gParties[B_TRAINER_PLAYER][slot];
}

static enum Species GetPlayerSpecies(u32 slot)
{
    if (slot >= PARTY_SIZE)
        return SPECIES_NONE;
    return GetMonData(GetPlayerMon(slot), MON_DATA_SPECIES_OR_EGG);
}

static bool32 IsRegi(enum Species species)
{
    return species >= SPECIES_REGIPOWER && species <= SPECIES_REGIREAL;
}

// Real days. Without a clock, every hour of play counts as one
static u32 GetToday(void)
{
    if (RtcGetErrorStatus() & RTC_ERR_FLAG_MASK)
        return gSaveBlock2Ptr->playTimeHours + 1;
    RtcCalcLocalTime();
    return (u16)max(1, gLocalTime.days + 1);
}

// How long until the day in a var. 0 = it is here, or nothing was set. A clock that was turned back never costs more than the longest wait
static u32 GetDaysLeft(u32 var, u32 longest)
{
    u32 day = VarGet(var);
    u32 today = GetToday();

    if (day <= today)
        return 0;
    if (day - today > longest)
    {
        VarSet(var, today + longest);
        return longest;
    }
    return day - today;
}

// Script use: specialvar VAR_RESULT, GetRebirthRepairDays. Also in STR_VAR_1
u16 GetRebirthRepairDays(void)
{
    u32 days = GetDaysLeft(VAR_REBIRTH_READY_DAY, DAYS_AFTER_SPLIT);

    ConvertIntToDecimalStringN(gStringVar1, days, STR_CONV_MODE_LEFT_ALIGN, 2);
    return days;
}

// Script use: setvar VAR_0x8004, <party slot>; specialvar VAR_RESULT, WhatIsInTheMachine. 0 = nothing it can use, 1 = a REGI, 2 = two in one. STR_VAR_1 = its name
u16 WhatIsInTheMachine(void)
{
    enum Species species = GetPlayerSpecies(gSpecialVar_0x8004);

    if (gSpecialVar_0x8004 >= PARTY_SIZE)
        return 0;
    GetMonNickname(GetPlayerMon(gSpecialVar_0x8004), gStringVar1);
    if (IsRegi(species))
        return 1;
    if (GetRebirthForm(species) != NULL)
        return 2;
    return 0;
}

// VAR_0x8006 = the slot of the one that stays, VAR_0x8007 = the slot of the one that goes along. The new species, or 0 if they are the same
// Afterwards VAR_0x8008 and VAR_0x8009 = the two species
u16 CheckRebirthPair(void)
{
    gSpecialVar_0x8008 = GetPlayerSpecies(gSpecialVar_0x8006);
    gSpecialVar_0x8009 = GetPlayerSpecies(gSpecialVar_0x8007);
    GetMonNickname(GetPlayerMon(gSpecialVar_0x8006), gStringVar1);
    GetMonNickname(GetPlayerMon(gSpecialVar_0x8007), gStringVar2);
    return GetRebirthSpecies(gSpecialVar_0x8008, gSpecialVar_0x8009);
}

static void ChangeInto(struct Pokemon *mon, enum Species species)
{
    enum Species before = GetMonData(mon, MON_DATA_SPECIES);
    u32 abilityNum = 0;

    SetMonData(mon, MON_DATA_SPECIES, &species);
    SetMonData(mon, MON_DATA_ABILITY_NUM, &abilityNum);
    EvolutionRenameMon(mon, before, species);
    CalculateMonStats(mon);
    HealPokemon(mon);
}

static void BreakTheMachine(u32 days)
{
    VarSet(VAR_REBIRTH_READY_DAY, GetToday() + days);
}

// Same slots as CheckRebirthPair. Afterwards VAR_0x8004 = the slot of what came out, STR_VAR_1 = what it is called, VAR_0x8008 = its species
void MergeRegis(void)
{
    u32 slot = gSpecialVar_0x8006;
    struct Pokemon *mon = GetPlayerMon(slot);
    struct Pokemon *partner = GetPlayerMon(gSpecialVar_0x8007);
    enum Species species = CheckRebirthPair();
    enum Item item = GetMonData(partner, MON_DATA_HELD_ITEM);

    if (species == SPECIES_NONE)
        return;
    if (item != ITEM_NONE && !AddBagItem(item, 1))
        AddPCItem(item, 1);

    ChangeInto(mon, species);
    ZeroMonData(partner);
    if (gSpecialVar_0x8007 < slot)
        slot--;
    CompactPartySlots();
    CalculatePlayerPartyCount();

    gSpecialVar_0x8004 = slot;
    gSpecialVar_0x8008 = species;
    GetMonNickname(GetPlayerMon(slot), gStringVar1);
    FlagSet(FLAG_REBIRTH_MERGED);
    FlagClear(FLAG_REBIRTH_LAST_WAS_SPLIT);
    BreakTheMachine(DAYS_AFTER_MERGE);
}

// Script use, after MergeRegis: specialvar VAR_RESULT, TeachPartnerMove. 0 = it knows it already, 1 = it knows it now, 2 = there is no room.
// STR_VAR_2 = the move
u16 TeachPartnerMove(void)
{
    struct Pokemon *mon = GetPlayerMon(gSpecialVar_0x8004);
    enum Move move = GetRebirthForm(GetMonData(mon, MON_DATA_SPECIES))->partnerMove;

    StringCopy(gStringVar2, GetMoveName(move));
    switch (GiveMoveToMon(mon, move))
    {
    case MON_HAS_MAX_MOVES:
        return 2;
    case MON_ALREADY_KNOWS_MOVE:
        return 0;
    default:
        return 1;
    }
}

// VAR_0x8005 = which of its four moves makes room. STR_VAR_3 = the one it forgot
void ReplaceWithPartnerMove(void)
{
    struct Pokemon *mon = GetPlayerMon(gSpecialVar_0x8004);

    GetMonNickname(mon, gStringVar1);
    StringCopy(gStringVar2, GetMoveName(GetRebirthForm(GetMonData(mon, MON_DATA_SPECIES))->partnerMove));
    StringCopy(gStringVar3, GetMoveName(GetMonData(mon, MON_DATA_MOVE1 + gSpecialVar_0x8005)));
    RemoveMonPPBonus(mon, gSpecialVar_0x8005);
    SetMonMoveSlot(mon, GetRebirthForm(GetMonData(mon, MON_DATA_SPECIES))->partnerMove, gSpecialVar_0x8005);
}

static void ForgetMove(struct Pokemon *mon, enum Move move)
{
    u32 bonuses = GetMonData(mon, MON_DATA_PP_BONUSES);
    u32 newBonuses = 0, kept = 0;
    enum Move moves[MAX_MON_MOVES] = {MOVE_NONE};

    for (u32 i = 0; i < MAX_MON_MOVES; i++)
    {
        enum Move known = GetMonData(mon, MON_DATA_MOVE1 + i);

        if (known == MOVE_NONE || known == move)
            continue;
        newBonuses |= ((bonuses >> (i * 2)) & 3) << (kept * 2);
        moves[kept++] = known;
    }
    if (kept == 0)
        return;
    for (u32 i = 0; i < MAX_MON_MOVES; i++)
        SetMonData(mon, MON_DATA_MOVE1 + i, &moves[i]);
    SetMonData(mon, MON_DATA_PP_BONUSES, &newBonuses);
}

// Script use: setvar VAR_0x8004, <the slot of a two in one>; specialvar VAR_RESULT, CanSplitRegis. FALSE = there is no room for one more.
// VAR_0x8008 and VAR_0x8009 = the two species in it, STR_VAR_2 and STR_VAR_3 = what they are called
u16 CanSplitRegis(void)
{
    const struct RebirthForm *form = GetRebirthForm(GetPlayerSpecies(gSpecialVar_0x8004));

    gSpecialVar_0x8008 = form->anchor;
    gSpecialVar_0x8009 = form->partner;
    StringCopy(gStringVar2, GetSpeciesName(form->anchor));
    StringCopy(gStringVar3, GetSpeciesName(form->partner));
    if (CalculatePlayerPartyCount() < PARTY_SIZE)
        return TRUE;
    for (u32 box = 0; box < TOTAL_BOXES_COUNT; box++)
    {
        if (GetFirstFreeBoxSpot(box) != -1)
            return TRUE;
    }
    return FALSE;
}

// VAR_0x8004 = the slot of a two in one. Both come out at its level.
// STR_VAR_1 = the one that stayed, STR_VAR_2 = the other one. TRUE = that one went to a BOX
u16 SplitRegis(void)
{
    struct Pokemon *mon = GetPlayerMon(gSpecialVar_0x8004);
    const struct RebirthForm *form = GetRebirthForm(GetMonData(mon, MON_DATA_SPECIES));
    struct Pokemon *partner;
    u32 result;

    if (form == NULL)
        return FALSE;
    partner = Alloc(sizeof(*partner));
    CreateRandomMon(partner, form->partner, GetMonData(mon, MON_DATA_LEVEL));
    GiveMonInitialMoveset(partner);
    if (GetMonData(partner, MON_DATA_MOVE1) != form->partnerMove && GiveMoveToMon(partner, form->partnerMove) == MON_HAS_MAX_MOVES)
        SetMonMoveSlot(partner, form->partnerMove, 0);
    HealPokemon(partner);

    ForgetMove(mon, form->partnerMove);
    ChangeInto(mon, form->anchor);
    GetMonNickname(mon, gStringVar1);
    StringCopy(gStringVar2, GetSpeciesName(form->partner));
    result = GiveCapturedMonToPlayer(partner);
    Free(partner);
    CalculatePlayerPartyCount();

    FlagSet(FLAG_REBIRTH_LAST_WAS_SPLIT);
    BreakTheMachine(DAYS_AFTER_SPLIT);
    return result != MON_GIVEN_TO_PARTY;
}

// ------------------------------------------------------------------ the REGIS that come after the six

static bool32 IsOutdoors(void)
{
    switch (gMapHeader.mapType)
    {
    case MAP_TYPE_TOWN:
    case MAP_TYPE_CITY:
    case MAP_TYPE_ROUTE:
    case MAP_TYPE_OCEAN_ROUTE:
        return TRUE;
    default:
        return FALSE;
    }
}

// Once the story is over and all six are caught, another one of them wakes up in its old home every two days.
// It stays there until you catch it. TRUE = DR. RICHARDS has to call you about it
bool32 ShouldRegiVisitorCall(void)
{
    static EWRAM_DATA u8 sSteps = 0;

    if (++sSteps < 32)
        return FALSE;
    sSteps = 0;

    if (VarGet(VAR_POST_GAME_STATE) < STATE_STORY_OVER || !AreAllRegisCaught() || !IsOutdoors())
        return FALSE;
    if (VarGet(VAR_REGI_VISIT_DAY) == 0)
    {
        VarSet(VAR_REGI_VISIT_DAY, GetToday() + DAYS_UNTIL_VISIT);
        return FALSE;
    }
    if (GetDaysLeft(VAR_REGI_VISIT_DAY, DAYS_UNTIL_VISIT) != 0)
        return FALSE;

    VarSet(VAR_REGI_VISIT_DAY, 0);
    WakeRandomRegi();
    return TRUE;
}

// While your REGIMON is only itself, it is missing something. Three times, spread over the whole post-game.
// STR_VAR_1 = its name, VAR_REBIRTH_HUNGER = which line comes next
bool32 ShouldRegiFeelHungry(void)
{
    static EWRAM_DATA u16 sSteps = 0;
    static const u8 sFrom[] = {1, 12, 25};
    u32 hunger;

    if (++sSteps < 600)
        return FALSE;
    sSteps = 0;

    hunger = VarGet(VAR_REBIRTH_HUNGER);
    if (hunger >= ARRAY_COUNT(sFrom) || FlagGet(FLAG_REBIRTH_MERGED) || !IsOutdoors() || CountCaughtRegis() == 0)
        return FALSE;
    if (VarGet(VAR_POST_GAME_STATE) < sFrom[hunger] || VarGet(VAR_POST_GAME_STATE) > STATE_CASTLE)
        return FALSE;

    for (u32 i = 0; i < PARTY_SIZE; i++)
    {
        if (IsRegi(GetPlayerSpecies(i)) && GetMonData(GetPlayerMon(i), MON_DATA_HP) != 0)
        {
            GetMonNickname(GetPlayerMon(i), gStringVar1);
            return TRUE;
        }
    }
    return FALSE;
}

// ------------------------------------------------------------------ the show

#define TAG_LIGHT   0x7E28 // and the one after it
#define TAG_REBIRTH 0x7E2A

#define NUM_LIGHTS    9 // on each side
#define TIME_RUNNING  250
#define TIME_FLIGHT   52

static const u32 sLight_Gfx[] = INCGFX_U32("graphics/experiment/light.png", ".4bpp.smol", "-mwidth 4 -mheight 4");

#define LIGHT_PAL(r, g, b) {0, RGB((r) / 3, (g) / 3, (b) / 3), RGB((r) * 2 / 3, (g) * 2 / 3, (b) * 2 / 3), RGB(r, g, b), RGB(((r) + 31) / 2, ((g) + 31) / 2, ((b) + 31) / 2), RGB_WHITE}
static const u16 sLightPalettes[][16] =
{
    [SPECIES_REGIPOWER - SPECIES_REGIPOWER] = LIGHT_PAL(24, 10, 31),
    [SPECIES_REGISPACE - SPECIES_REGIPOWER] = LIGHT_PAL(6, 17, 31),
    [SPECIES_REGITIME - SPECIES_REGIPOWER]  = LIGHT_PAL(6, 29, 12),
    [SPECIES_REGIMIND - SPECIES_REGIPOWER]  = LIGHT_PAL(31, 26, 5),
    [SPECIES_REGISOUL - SPECIES_REGIPOWER]  = LIGHT_PAL(31, 15, 3),
    [SPECIES_REGIREAL - SPECIES_REGIPOWER]  = LIGHT_PAL(31, 5, 7),
};

static const struct OamData sOamData_Light =
{
    .shape = SPRITE_SHAPE(32x32),
    .size = SPRITE_SIZE(32x32),
    .priority = 1,
};

static const union AnimCmd sAnim_LightBig[] = {ANIMCMD_FRAME(0, 4), ANIMCMD_FRAME(16, 4), ANIMCMD_JUMP(0)};
static const union AnimCmd sAnim_LightSmall[] = {ANIMCMD_FRAME(32, 30), ANIMCMD_END};
static const union AnimCmd *const sAnims_Light[] = {sAnim_LightBig, sAnim_LightSmall};

#define tTimer data[0]
#define tSplit data[1]

#define sTaskId data[0]
#define sIndex  data[1]
#define sFromX  data[2]
#define sFromY  data[3]
#define sToX    data[4]

static void SpriteCB_Light(struct Sprite *sprite)
{
    s32 time = gTasks[sprite->sTaskId].tTimer - sprite->sIndex * 9 - 20;
    s32 fly = time % (NUM_LIGHTS * 9);
    s32 way;

    sprite->invisible = (time < 0 || fly >= TIME_FLIGHT || time - fly + TIME_FLIGHT > TIME_RUNNING);
    if (sprite->invisible)
        return;
    way = gTasks[sprite->sTaskId].tSplit ? TIME_FLIGHT - fly : fly;
    // slow out of the tube, over the top, and into the one in the middle
    sprite->x = sprite->sFromX + (sprite->sToX - sprite->sFromX) * way * way / (TIME_FLIGHT * TIME_FLIGHT);
    sprite->y = sprite->sFromY - Sin(way * 128 / TIME_FLIGHT, 22 + (sprite->sIndex % 3) * 9) + Sin((time * 9 + sprite->sIndex * 40) & 0xFF, 3);
}

static const struct SpriteTemplate sSpriteTemplate_Light =
{
    .tileTag = TAG_LIGHT,
    .paletteTag = TAG_LIGHT,
    .oam = &sOamData_Light,
    .anims = sAnims_Light,
    .callback = SpriteCB_Light,
};

static struct Sprite *GetTubeSprite(u32 localId)
{
    u32 objectId = GetObjectEventIdByLocalId(localId);

    if (objectId >= OBJECT_EVENTS_COUNT)
        return NULL;
    return &gSprites[gObjectEvents[objectId].spriteId];
}

static void CreateLights(u32 taskId, struct Sprite *const *tubes)
{
    static const struct CompressedSpriteSheet sSheet = {sLight_Gfx, 5 * 16 * TILE_SIZE_4BPP, TAG_LIGHT};

    LoadCompressedSpriteSheet(&sSheet);
    for (u32 side = 0; side < 2; side++)
    {
        u32 species = (side == 0) ? gSpecialVar_0x8008 : gSpecialVar_0x8009;
        struct SpritePalette palette = {sLightPalettes[species - SPECIES_REGIPOWER], TAG_LIGHT + side};
        u32 slot = LoadSpritePalette(&palette);

        for (u32 i = 0; i < NUM_LIGHTS; i++)
        {
            u32 spriteId = CreateSprite(&sSpriteTemplate_Light, 0, 0, i);
            struct Sprite *sprite = &gSprites[spriteId];

            if (spriteId == MAX_SPRITES)
                return;
            sprite->oam.paletteNum = slot;
            sprite->coordOffsetEnabled = TRUE;
            sprite->invisible = TRUE;
            sprite->sTaskId = taskId;
            sprite->sIndex = i;
            sprite->sFromX = tubes[side]->x;
            sprite->sFromY = tubes[side]->y - 4;
            sprite->sToX = (tubes[0]->x + tubes[1]->x) / 2;
            StartSpriteAnim(sprite, i % 3 != 0);
        }
    }
}

static void DestroyLights(void)
{
    for (u32 i = 0; i < MAX_SPRITES; i++)
    {
        if (gSprites[i].inUse && gSprites[i].callback == SpriteCB_Light)
            DestroySprite(&gSprites[i]);
    }
    FreeSpriteTilesByTag(TAG_LIGHT);
    FreeSpritePaletteByTag(TAG_LIGHT);
    FreeSpritePaletteByTag(TAG_LIGHT + 1);
}

static void Task_RunTheMachine(u8 taskId)
{
    s16 *data = gTasks[taskId].data;
    struct Sprite *tubes[] = {GetTubeSprite(LOCALID_REBIRTH_LEFT), GetTubeSprite(LOCALID_REBIRTH_RIGHT)};

    if (tubes[0] == NULL || tubes[1] == NULL)
    {
        ScriptContext_Enable();
        DestroyTask(taskId);
        return;
    }
    if (tTimer == 0)
        CreateLights(taskId, tubes);

    // They tremble, harder and harder
    for (u32 i = 0; i < ARRAY_COUNT(tubes); i++)
    {
        s32 strength = tTimer / 90;

        tubes[i]->x2 = ((tTimer / 2 + i) % 2) ? strength : -strength;
        if (!tSplit)
            BlendPalettes(1 << (16 + tubes[i]->oam.paletteNum), min(14, tTimer * 14 / TIME_RUNNING), RGB_WHITE);
    }
    if (tTimer % max(8, 40 - tTimer / 8) == 0)
        PlaySE((tTimer < 160) ? SE_M_SWIFT : SE_M_THUNDERBOLT2);
    if (tTimer > 150 && tTimer % 26 < 4)
        BlendPalettes(PALETTES_BG, 6 - (tTimer % 26), RGB_WHITE);
    else if (tTimer > 150 && tTimer % 26 == 4)
        BlendPalettes(PALETTES_BG, 0, RGB_WHITE);

    if (++tTimer > TIME_RUNNING)
    {
        PlaySE(SE_M_EXPLOSION);
        ScriptContext_Enable();
        gTasks[taskId].func = TaskDummy; // everything stays until the white is over it
    }
}

// Script use: VAR_0x8008 and VAR_0x8009 = the REGIS in the left and the right tube; special PutRegisInTubes, and then addobject
void PutRegisInTubes(void)
{
    VarSet(VAR_OBJ_GFX_ID_1, OBJ_EVENT_MON + gSpecialVar_0x8008);
    VarSet(VAR_OBJ_GFX_ID_2, OBJ_EVENT_MON + gSpecialVar_0x8009);
}

static void SetTubesInvisible(bool32 invisible)
{
    static const u8 sTubes[] = {LOCALID_REBIRTH_LEFT, LOCALID_REBIRTH_RIGHT};

    for (u32 i = 0; i < ARRAY_COUNT(sTubes); i++)
    {
        u32 objectId = GetObjectEventIdByLocalId(sTubes[i]);

        if (objectId < OBJECT_EVENTS_COUNT)
        {
            gObjectEvents[objectId].invisible = invisible;
            gSprites[gObjectEvents[objectId].spriteId].x2 = 0;
        }
    }
}

// Script use: VAR_0x8008 and VAR_0x8009 = the REGIS in the left and the right tube; VAR_0x800A = TRUE if they come out of the middle; special RunTheMachine; waitstate
void RunTheMachine(void)
{
    gTasks[CreateTask(Task_RunTheMachine, 77)].tSplit = gSpecialVar_0x800A;
    SetTubesInvisible(gSpecialVar_0x800A);
}

// Script use, when the screen is white
void ClearTheMachine(void)
{
    u32 taskId = FindTaskIdByFunc(TaskDummy);

    DestroyLights();
    SetTubesInvisible(FALSE);
    if (taskId != TASK_NONE)
        DestroyTask(taskId);
}

#undef tTimer
#undef tSplit
#undef sTaskId
#undef sIndex
#undef sFromX
#undef sFromY
#undef sToX

// The new creature, as big as in a battle, in front of the dark room
static const struct OamData sOamData_Rebirth =
{
    .shape = SPRITE_SHAPE(64x64),
    .size = SPRITE_SIZE(64x64),
    .priority = 1,
};

static const struct SpriteTemplate sSpriteTemplate_Rebirth =
{
    .tileTag = TAG_REBIRTH,
    .paletteTag = TAG_REBIRTH,
    .oam = &sOamData_Rebirth,
    .anims = gDummySpriteAnimTable,
    .callback = SpriteCallbackDummy,
};

static EWRAM_DATA u8 *sPicture = NULL;
static EWRAM_DATA u16 *sColorsBefore = NULL; // fading out forgets the colors that everybody had before the lights went out

#define tTimer    data[0]
#define tPicture  data[1]
#define tSpecies  data[2]
#define tSpriteId data[3]
#define tShown    data[4]

static void Task_ShowRebirth(u8 taskId)
{
    s16 *data = gTasks[taskId].data;
    struct Sprite *sprite = &gSprites[tSpriteId];

    if (tShown < 24) // out of the light
    {
        BlendPalettes(1 << (16 + sprite->oam.paletteNum), 16 - tShown * 2 / 3, RGB_WHITE);
        tShown++;
    }
    if (tTimer == 0)
    {
        u32 result = LoadRebirthPicture(tSpecies, tPicture, sPicture);

        RequestSpriteCopy(sPicture, (u8 *)OBJ_VRAM0 + sprite->oam.tileNum * TILE_SIZE_4BPP, MON_PIC_SIZE, FALSE, 0);
        if (result == REBIRTH_PICTURE_ROAR)
            PlayRegiRoar(tSpecies);
        else if (result == REBIRTH_PICTURE_LAST_OF_ENTRANCE)
            ScriptContext_Enable();
        tPicture = (result == REBIRTH_PICTURE_LAST_OF_LOOP) ? tPicture - REBIRTH_LOOP_PICTURES + 1 : tPicture + 1;
    }
    if (++tTimer >= 5)
        tTimer = 0;
}

// Script use: VAR_0x8008 = the species, VAR_0x8004 = its party slot; special ShowRebirth; waitstate. It goes on moving until special HideRebirth
void ShowRebirth(void)
{
    struct SpriteSheet sheet = {NULL, MON_PIC_SIZE, TAG_REBIRTH};
    struct SpritePalette palette = {GetMonFrontSpritePal(GetPlayerMon(gSpecialVar_0x8004)), TAG_REBIRTH};
    u32 taskId = CreateTask(Task_ShowRebirth, 77);
    s16 *data = gTasks[taskId].data;

    sColorsBefore = Alloc(OBJ_PLTT_SIZE);
    CpuCopy16(&gPlttBufferUnfaded[OBJ_PLTT_OFFSET], sColorsBefore, OBJ_PLTT_SIZE);
    sPicture = AllocZeroed(MON_PIC_SIZE);
    sheet.data = sPicture;
    LoadSpriteSheet(&sheet);
    LoadSpritePalette(&palette);
    tSpecies = gSpecialVar_0x8008;
    tSpriteId = CreateSprite(&sSpriteTemplate_Rebirth, DISPLAY_WIDTH / 2, 64, 0);
}

// Script use, when the screen is black
void HideRebirth(void)
{
    u32 taskId = FindTaskIdByFunc(Task_ShowRebirth);

    if (taskId == TASK_NONE)
        return;
    DestroySprite(&gSprites[gTasks[taskId].tSpriteId]);
    FreeSpriteTilesByTag(TAG_REBIRTH);
    FreeSpritePaletteByTag(TAG_REBIRTH);
    TRY_FREE_AND_SET_NULL(sPicture);
    CpuCopy16(sColorsBefore, &gPlttBufferUnfaded[OBJ_PLTT_OFFSET], OBJ_PLTT_SIZE);
    TRY_FREE_AND_SET_NULL(sColorsBefore);
    DestroyTask(taskId);
}
