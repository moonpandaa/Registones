#include "global.h"
#include "decompress.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "field_camera.h"
#include "fieldmap.h"
#include "overworld.h"
#include "malloc.h"
#include "palette.h"
#include "rebirth.h"
#include "pokemon.h"
#include "post_game.h"
#include "gpu_regs.h"
#include "scanline_effect.h"
#include "script.h"
#include "sprite.h"
#include "sound.h"
#include "stone_hue.h"
#include "task.h"
#include "trig.h"
#include "constants/event_object_movement.h"
#include "constants/event_objects.h"
#include "constants/field_specials.h"
#include "constants/map_event_ids.h"
#include "constants/maps.h"
#include "constants/rgb.h"
#include "constants/songs.h"
#include "constants/species.h"
#include "constants/vars.h"

// Registones: the places where a Regi guards its stone.
// After the story the stones are back, and it all starts to shine again until the Regi is caught.
// While the stone is there, the whole room and the battles fought in it take on its colour, and the Regi has a pixel glow around it.

#define TAG_STONE_HUE_GLOW 0x7E10

#define HUE_STRENGTH_MAX 13 // out of 16

#define NUM_GLOW_CORNERS 4

enum
{
    GLOW_ANIM_REST,
    GLOW_ANIM_FLARE,
};

struct StonePlace
{
    u16 map;
    u16 stateVar; // 0 = the general is here, 1 = the Regi is waiting, 2 = the stone is won
    u8 stone;
    u8 localId; // LOCALID_NONE: only the light reaches this room, not the stone itself
    u8 strength; // out of 16
    u8 firstState;
    u8 endState; // the state in which the light is gone. 0 = the usual, 2
    u8 homeLocalId; // who shines after the story, if that is somebody else
    u8 homeStrength; // how brightly it shines after the story, if that is different
    u8 pileLocalId; // the room is dark, and this pile of stones is the only light in it until it wakes up. See "The sleeping stones" below
    u8 pileX, pileY;
    u8 lakePalette; // the water in this room shines in the color of the stone more than anything else
    u8 darkUntilY; // the room is dark down to this row until the Regi shows its true form. 0 = it is never dark. See "True forms" below
};

static const struct StonePlace sStonePlaces[] =
{
    {MAP_GRANITE_CAVE_STEVENS_ROOM, VAR_UNUSED_0x408B, STONE_GLOW_POWER, LOCALID_GRANITE_CAVE_REGIPOWER, HUE_STRENGTH_MAX, .pileLocalId = LOCALID_GRANITE_CAVE_PILE, .pileX = 9, .pileY = 7},
    {MAP_DESERT_RUINS,              VAR_UNUSED_0x40B8, STONE_GLOW_TIME,  LOCALID_DESERT_RUINS_REGITIME, HUE_STRENGTH_MAX, .pileX = 8, .pileY = 7, .darkUntilY = 14},
    {MAP_ANCIENT_TOMB,              VAR_UNUSED_0x4091, STONE_GLOW_SPACE, LOCALID_ANCIENT_TOMB_REGISPACE, HUE_STRENGTH_MAX, .pileX = 8, .pileY = 7, .darkUntilY = 14},
    {MAP_SHOAL_CAVE_LOW_TIDE_ICE_ROOM, VAR_MIND_STONE_STATE, STONE_GLOW_MIND, LOCALID_SHOAL_CAVE_REGIMIND, HUE_STRENGTH_MAX, .pileX = 8, .pileY = 7, .darkUntilY = 30},
    {MAP_SEAFLOOR_CAVERN_ENTRANCE, VAR_SEAFLOOR_CAVERN_STATE, STONE_GLOW_REALITY, LOCALID_NONE, 2},
    {MAP_SEAFLOOR_CAVERN_ROOM1, VAR_SEAFLOOR_CAVERN_STATE, STONE_GLOW_REALITY, LOCALID_NONE, 4},
    {MAP_SEAFLOOR_CAVERN_ROOM2, VAR_SEAFLOOR_CAVERN_STATE, STONE_GLOW_REALITY, LOCALID_NONE, 5},
    {MAP_SEAFLOOR_CAVERN_ROOM4, VAR_SEAFLOOR_CAVERN_STATE, STONE_GLOW_REALITY, LOCALID_NONE, 5},
    {MAP_SEAFLOOR_CAVERN_ROOM5, VAR_SEAFLOOR_CAVERN_STATE, STONE_GLOW_REALITY, LOCALID_NONE, 5},
    {MAP_SEAFLOOR_CAVERN_ROOM6, VAR_SEAFLOOR_CAVERN_STATE, STONE_GLOW_REALITY, LOCALID_NONE, 6},
    {MAP_SEAFLOOR_CAVERN_ROOM7, VAR_SEAFLOOR_CAVERN_STATE, STONE_GLOW_REALITY, LOCALID_NONE, 6},
    {MAP_SEAFLOOR_CAVERN_ROOM3, VAR_SEAFLOOR_CAVERN_STATE, STONE_GLOW_REALITY, LOCALID_NONE, 8},
    {MAP_SEAFLOOR_CAVERN_ROOM8, VAR_SEAFLOOR_CAVERN_STATE, STONE_GLOW_REALITY, LOCALID_NONE, 10},
    {MAP_SEAFLOOR_CAVERN_ROOM9, VAR_SEAFLOOR_CAVERN_STATE, STONE_GLOW_REALITY, LOCALID_SEAFLOOR_CAVERN_HAND, HUE_STRENGTH_MAX, .lakePalette = 4},
    // The top of MT. VOR stays orange until the stones fly home
    {MAP_MT_PYRE_SUMMIT, VAR_MT_VOR_STATE, STONE_GLOW_SOUL, LOCALID_MT_VOR_STONE_HEAD, 12, .firstState = 2, .endState = 7, .homeLocalId = LOCALID_MT_VOR_REGISOUL, .homeStrength = 7},
    // Not a stone: this is the kind of light VICTOR walks around in
    {MAP_LITTLEROOT_TOWN_PROFESSOR_BIRCHS_LAB, VAR_AFTER_CREDITS, STONE_GLOW_VICTOR, LOCALID_NONE, 12, .firstState = 1, .endState = 2},
    // Not a stone: this is what the hole in the sky does to the light over the city
    {MAP_SOOTOPOLIS_CITY, VAR_EISEN_CITY_STATE, STONE_GLOW_BROKEN_SKY, LOCALID_NONE, 9, .firstState = 4, .endState = 6},
};

static const u16 sStoneColors[] =
{
    [STONE_GLOW_POWER]   = RGB(20, 6, 31),
    [STONE_GLOW_SPACE]   = RGB(4, 14, 31),
    [STONE_GLOW_REALITY] = RGB(31, 4, 5),
    [STONE_GLOW_SOUL]    = RGB(31, 16, 2),
    [STONE_GLOW_MIND]    = RGB(31, 27, 4),
    [STONE_GLOW_TIME]    = RGB(3, 28, 15),
    [STONE_GLOW_VICTOR]  = RGB(4, 22, 6),
    [STONE_GLOW_BROKEN_SKY] = RGB(20, 3, 7),
};

static const u32 sStoneGlow_Gfx[] = INCGFX_U32("graphics/stone_glow/glow.png", ".4bpp.smol");

static const struct OamData sOamData_StoneGlow =
{
    .objMode = ST_OAM_OBJ_BLEND,
    .shape = SPRITE_SHAPE(64x64),
    .size = SPRITE_SIZE(64x64),
    .priority = 2,
};

static const union AnimCmd sAnim_GlowRest[] =
{
    ANIMCMD_FRAME(0, 30),
    ANIMCMD_FRAME(64, 30),
    ANIMCMD_JUMP(0),
};

static const union AnimCmd sAnim_GlowFlare[] =
{
    ANIMCMD_FRAME(64, 5),
    ANIMCMD_FRAME(128, 5),
    ANIMCMD_FRAME(192, 9),
    ANIMCMD_FRAME(128, 5),
    ANIMCMD_JUMP(0),
};

static const union AnimCmd *const sAnims_StoneGlow[] =
{
    [GLOW_ANIM_REST]  = sAnim_GlowRest,
    [GLOW_ANIM_FLARE] = sAnim_GlowFlare,
};

static void SpriteCB_StoneGlow(struct Sprite *sprite);
static bool32 LightRoomFromPile(const struct StonePlace *place, u32 offset, u32 count, bool32 skipFaded);
static void Task_LightFromPile(u8 taskId);
static void Task_LightDarkRoom(u8 taskId);
static bool32 IsRoomDark(const struct StonePlace *place);
static u32 GetDarkRoomLight(void);
static u16 ScaleColor(u16 color, u32 light);
static bool32 IsTrueFormOnScreen(void);
static u32 MixLight(u32 asleep, u32 awake);
static bool32 IsEyeOpen(void);
static bool32 IsSpaceGem(const struct ObjectEvent *object);
static bool32 IsLightInLake(const struct ObjectEvent *object);
static void TryCreateLakeLight(const struct StonePlace *place);

#define LAKE_LIGHT_Y 17 // pixels, below the middle of the hand that isn't there yet

static EWRAM_DATA s8 sTrueFormGlowX = 0;
static EWRAM_DATA s8 sTrueFormGlowY = 0;
static EWRAM_DATA u8 sEyeOnPlayer = 0; // out of 16: how much of REGIMIND's look falls on you
static EWRAM_DATA u8 sRegiAwake = 0; // 0 = a pile of stones in the dark, 16 = up on its feet, and the whole room shines with it

static const struct SpriteTemplate sSpriteTemplate_StoneGlow =
{
    .tileTag = TAG_STONE_HUE_GLOW,
    .paletteTag = TAG_STONE_HUE_GLOW,
    .oam = &sOamData_StoneGlow,
    .anims = sAnims_StoneGlow,
    .callback = SpriteCB_StoneGlow,
};

static const struct StonePlace *GetCurrentStonePlace(void)
{
    u32 i;
    u32 map = (gSaveBlock1Ptr->location.mapGroup << 8) | (u8)gSaveBlock1Ptr->location.mapNum;

    for (i = 0; i < ARRAY_COUNT(sStonePlaces); i++)
    {
        if (sStonePlaces[i].map == map)
            return &sStonePlaces[i];
    }
    return NULL;
}

static bool32 IsStonePlaceLit(const struct StonePlace *place)
{
    u32 state, endState;

    if (place == NULL)
        return FALSE;

    if (IsRegiBackHome(place->stone))
        return TRUE;

    state = VarGet(place->stateVar);
    endState = place->endState ? place->endState : 2;
    return state >= place->firstState && state < endState;
}

static u32 GetStoneStrength(const struct StonePlace *place)
{
    return (place->homeStrength && VarGet(VAR_POST_GAME_STATE) != 0) ? place->homeStrength : place->strength;
}

static u32 GetGuardianLocalId(const struct StonePlace *place)
{
    if (place->pileLocalId && VarGet(VAR_POST_GAME_STATE) == 0)
        return place->pileLocalId;
    return (place->homeLocalId && VarGet(VAR_POST_GAME_STATE) != 0) ? place->homeLocalId : place->localId;
}

// Dims a colour and trades what colour it is for the stone's, as if the stone were the only light in the room
static u16 GetHuedColor(u16 color, u16 hue, u32 strength)
{
    s32 r = GET_R(color), g = GET_G(color), b = GET_B(color);
    s32 light = (r * 5 + g * 9 + b * 2) / 16;
    s32 glare = (light > 18) ? (light - 18) / 3 : 0;
    s32 hr = min(31, GET_R(hue) * (light + 2) / 34 + glare);
    s32 hg = min(31, GET_G(hue) * (light + 2) / 34 + glare);
    s32 hb = min(31, GET_B(hue) * (light + 2) / 34 + glare);

    r += (hr - r) * (s32)strength / 16;
    g += (hg - g) * (s32)strength / 16;
    b += (hb - b) * (s32)strength / 16;
    return RGB2(r, g, b);
}

// The same for the map, where the lake is redder than the rest
static u16 GetHuedMapColor(const struct StonePlace *place, u32 i, u16 color, u32 strength)
{
    s32 light, share;

    if (place->lakePalette == 0 || i / 16 != place->lakePalette)
        return GetHuedColor(color, sStoneColors[place->stone], strength);
    light = (GET_R(color) * 5 + GET_G(color) * 9 + GET_B(color) * 2) / 16;
    share = min(16, strength * 16 / place->strength);
    return RGB2(GET_R(color) + (min(31, light * 9 / 8) - GET_R(color)) * share / 16,
                GET_G(color) + (light / 12 - GET_G(color)) * share / 16,
                GET_B(color) + (light / 8 - GET_B(color)) * share / 16);
}

// Called right after map or battle background palettes were loaded
void TintPalettesWithStoneHue(u16 offset, u32 count, bool32 skipFaded, bool32 isMap)
{
    u32 i;
    const struct StonePlace *place = GetCurrentStonePlace();

    if (!IsStonePlaceLit(place))
        return;
    if (!gMain.inBattle && LightRoomFromPile(place, offset, count, skipFaded))
        return;

    for (i = offset; i < offset + count; i++)
    {
        if (!isMap)
        {
            gPlttBufferUnfaded[i] = GetHuedColor(gPlttBufferUnfaded[i], sStoneColors[place->stone], GetStoneStrength(place));
            if (!skipFaded)
                gPlttBufferFaded[i] = GetHuedColor(gPlttBufferFaded[i], sStoneColors[place->stone], GetStoneStrength(place));
        }
        else
        {
            gPlttBufferUnfaded[i] = GetHuedMapColor(place, i, gPlttBufferUnfaded[i], GetStoneStrength(place));
            if (!skipFaded)
                gPlttBufferFaded[i] = GetHuedMapColor(place, i, gPlttBufferFaded[i], GetStoneStrength(place));
        }
        if (!gMain.inBattle && IsRoomDark(place))
        {
            gPlttBufferUnfaded[i] = ScaleColor(gPlttBufferUnfaded[i], GetDarkRoomLight());
            if (!skipFaded)
                gPlttBufferFaded[i] = ScaleColor(gPlttBufferFaded[i], GetDarkRoomLight());
        }
    }
}

#define sObjectId data[0]
#define sCornerX  data[1]
#define sCornerY  data[2]
#define sLocalId  data[3]

static bool32 IsStoneGlowOnScreen(void)
{
    u32 i;

    for (i = 0; i < MAX_SPRITES; i++)
    {
        if (gSprites[i].inUse && gSprites[i].callback == SpriteCB_StoneGlow)
            return TRUE;
    }
    return FALSE;
}

static void DestroyStoneGlow(void)
{
    u32 i;

    for (i = 0; i < MAX_SPRITES; i++)
    {
        if (gSprites[i].inUse && gSprites[i].callback == SpriteCB_StoneGlow)
            DestroySprite(&gSprites[i]);
    }
    FreeSpriteTilesByTag(TAG_STONE_HUE_GLOW);
    FreeSpritePaletteByTag(TAG_STONE_HUE_GLOW);
}

static void SetStoneGlowAnim(u32 anim)
{
    u32 i;

    for (i = 0; i < MAX_SPRITES; i++)
    {
        if (gSprites[i].inUse && gSprites[i].callback == SpriteCB_StoneGlow)
            StartSpriteAnim(&gSprites[i], anim);
    }
}

static void SpriteCB_StoneGlow(struct Sprite *sprite)
{
    struct ObjectEvent *object = &gObjectEvents[sprite->sObjectId];

    // Whoever was glowing is gone
    if (!object->active || object->localId != sprite->sLocalId)
    {
        DestroyStoneGlow();
        return;
    }

    sprite->x = gSprites[object->spriteId].x + gSprites[object->spriteId].x2 + sprite->sCornerX;
    sprite->y = gSprites[object->spriteId].y + gSprites[object->spriteId].y2 + sprite->sCornerY;
    // The stone face lies at the bottom of its big picture
    if (object->graphicsId == OBJ_EVENT_GFX_SOUL_HEAD)
        sprite->y += 18;
    // and so does the pile, until it gets up
    if (object->graphicsId == OBJ_EVENT_GFX_POWER_PILE)
        sprite->y += (16 - sRegiAwake) * 3 / 2;
    if (IsSpaceGem(object) && !IsTrueFormOnScreen())
        sprite->y += 7;
    // Until REGIREAL breaks out, all there is of it is a light in the middle of the lake
    if (IsLightInLake(object) && !(IsTrueFormOnScreen() && sRegiAwake == 16))
    {
        sprite->y += LAKE_LIGHT_Y;
        sprite->invisible = FALSE;
        return;
    }
    if (IsTrueFormOnScreen())
    {
        // It starts at the gem, and spreads over all of it
        sprite->x += sTrueFormGlowX * (16 - sRegiAwake) / 16;
        sprite->y += sTrueFormGlowY + (-14 - sTrueFormGlowY) * sRegiAwake / 16;
        sprite->invisible = FALSE;
        return;
    }
    // Its stone is in the palm of its hand, so there's nothing to see until the hand is out of the water
    sprite->invisible = object->invisible || (object->graphicsId == OBJ_EVENT_GFX_GIANT_HAND && object->facingDirection != DIR_NORTH);
}

// Four copies of one corner. They blend with the map the same way overworld shadows and reflections do, so no register is touched
static void CreateStoneGlow(u32 stone, u32 localId)
{
    u32 i;
    u16 palette[16] = {0};
    u16 color = sStoneColors[stone];
    u32 objectId = GetObjectEventIdByLocalId(localId);
    struct CompressedSpriteSheet sheet = {sStoneGlow_Gfx, 4 * 64 * TILE_SIZE_4BPP, TAG_STONE_HUE_GLOW};
    struct SpritePalette spritePalette = {palette, TAG_STONE_HUE_GLOW};

    if (objectId >= OBJECT_EVENTS_COUNT)
        return;

    for (i = 0; i < 4; i++)
    {
        static const u8 sShare[] = {7, 11, 15, 16}; // out of 16, from the rim to the middle
        s32 white = (i == 3) ? 12 : 0;
        palette[i + 1] = RGB2(min(31, GET_R(color) * sShare[i] / 16 + white), min(31, GET_G(color) * sShare[i] / 16 + white), min(31, GET_B(color) * sShare[i] / 16 + white));
    }

    LoadCompressedSpriteSheet(&sheet);
    if (GetSpriteTileStartByTag(TAG_STONE_HUE_GLOW) == 0xFFFF)
        return;
    LoadSpritePalette(&spritePalette);

    for (i = 0; i < NUM_GLOW_CORNERS; i++)
    {
        u32 spriteId = CreateSprite(&sSpriteTemplate_StoneGlow, 0, 0, 0xFE); // behind everybody, but in front of fog (0xFF)
        struct Sprite *sprite = &gSprites[spriteId];

        if (spriteId == MAX_SPRITES)
            return;
        sprite->sObjectId = objectId;
        sprite->sLocalId = localId;
        sprite->sCornerX = (i & 1) ? -32 : 32;
        sprite->sCornerY = (i & 2) ? -32 : 32;
        sprite->hFlip = (i & 1) != 0;
        sprite->vFlip = (i & 2) != 0;
        sprite->coordOffsetEnabled = TRUE;
        sprite->invisible = TRUE;
        StartSpriteAnim(sprite, GLOW_ANIM_REST);
    }
}

// In a big room the stone's guardian only exists once it is near the screen, so keep looking for it
static void Task_WaitForStoneGlow(u8 taskId)
{
    const struct StonePlace *place = GetCurrentStonePlace();

    if (!IsStonePlaceLit(place))
        DestroyTask(taskId);
    else if (++gTasks[taskId].data[0] % 8 == 0)
    {
        if (!IsStoneGlowOnScreen())
            CreateStoneGlow(place->stone, GetGuardianLocalId(place));
        TryCreateLakeLight(place);
    }
}

// Called once the map's object events have been put in place
void TryCreateStoneGlow(void)
{
    const struct StonePlace *place = GetCurrentStonePlace();

    if (!IsStonePlaceLit(place) || place->localId == LOCALID_NONE)
        return;

    CreateStoneGlow(place->stone, GetGuardianLocalId(place));
    TryCreateLakeLight(place);
    if (!FuncIsActiveTask(Task_WaitForStoneGlow))
        CreateTask(Task_WaitForStoneGlow, 80);
    if (place->pileLocalId && !FuncIsActiveTask(Task_LightFromPile))
        CreateTask(Task_LightFromPile, 79);
    if (IsRoomDark(place) && !FuncIsActiveTask(Task_LightDarkRoom))
        CreateTask(Task_LightDarkRoom, 79);
}

#define tTimer       data[0]
#define tColor       data[1]
#define tIsTemporary data[2]

#define FLARE_TIME 96
#define FLARE_BEAT 24

// The glow flares up and the room brightens with it, four beats long
static void Task_StoneFlare(u8 taskId)
{
    s16 *data = gTasks[taskId].data;
    s32 beat = tTimer % FLARE_BEAT;
    s32 wave = (beat < FLARE_BEAT / 2) ? beat : FLARE_BEAT - beat;

    if (tTimer < FLARE_TIME)
    {
        BlendPalettes(PALETTES_MAP, wave / 3, tColor);
        tTimer++;
        return;
    }

    BlendPalettes(PALETTES_MAP, 0, tColor);
    if (tIsTemporary)
        DestroyStoneGlow();
    else
        SetStoneGlowAnim(GLOW_ANIM_REST);
    ScriptContext_Enable();
    DestroyTask(taskId);
}

// Script use: setvar VAR_0x8004, STONE_GLOW_*; setvar VAR_0x8005, <local id>; special DoStoneGlowEffect; waitstate
void DoStoneGlowEffect(void)
{
    u32 stone = (gSpecialVar_0x8004 < ARRAY_COUNT(sStoneColors)) ? gSpecialVar_0x8004 : STONE_GLOW_TIME;
    u32 taskId = CreateTask(Task_StoneFlare, 80);

    gTasks[taskId].tColor = sStoneColors[stone];
    if (!IsStoneGlowOnScreen())
    {
        CreateStoneGlow(stone, gSpecialVar_0x8005);
        gTasks[taskId].tIsTemporary = TRUE;
    }
    SetStoneGlowAnim(GLOW_ANIM_FLARE);
}

#undef tTimer
#undef tColor
#undef tIsTemporary

#define NUM_DISTANCES 15
#define NUM_CAVE_COLORS 5
#define PIXELS_PER_DISTANCE 17 // half pixels

// out of 32
static const u8 sRoomLightAsleep[NUM_DISTANCES] = {34, 32, 28, 24, 20, 16, 12, 9, 7, 5, 4, 3, 2, 2, 2};
static const u8 sRoomLightAwake[NUM_DISTANCES]  = {44, 43, 42, 40, 38, 37, 36, 35, 34, 33, 32, 31, 30, 29, 28};
static const u8 sPeopleLightAsleep[NUM_DISTANCES] = {58, 56, 52, 44, 34, 25, 19, 15, 12, 10, 9, 8, 7, 7, 7};

static u16 ScaleColor(u16 color, u32 light)
{
    return RGB2(min(31, GET_R(color) * light / 32), min(31, GET_G(color) * light / 32), min(31, GET_B(color) * light / 32));
}

#define tTimer    data[0]
#define tStrength data[1]

static void WriteMapPalettes(const struct StonePlace *place, u32 strength)
{
    u32 i;
    const struct MapLayout *layout = gMapHeader.mapLayout;
    u32 numPrimary = GetNumPalsInPrimary(layout);

    for (i = 1; i < NUM_PALS_TOTAL * 16; i++)
    {
        const struct Tileset *tileset = (i / 16 < numPrimary) ? layout->primaryTileset : layout->secondaryTileset;
        u16 color = GetHuedMapColor(place, i, tileset->palettes[i / 16][i % 16], strength);

        if (place->pileLocalId && i % 16 != 0) // brighter the closer it is
            color = ScaleColor(color, 32 + (sRoomLightAwake[min(NUM_DISTANCES - 1, i / 16 + (i % 16 - 1) / NUM_CAVE_COLORS)] - 32) * (s32)strength / place->strength);

        gPlttBufferUnfaded[i] = gPlttBufferFaded[i] = color;
    }
}

// The light leaves the people in the room, too
static void WritePeoplePalettes(const struct StonePlace *place, u32 strength)
{
    u32 i, j;

    for (i = 0; i < OBJECT_EVENTS_COUNT; i++)
    {
        const u16 *colors;
        u32 slot = gSprites[gObjectEvents[i].spriteId].oam.paletteNum;

        if (!gObjectEvents[i].active)
            continue;
        colors = GetObjectEventPaletteColors(GetSpritePaletteTagByPaletteNum(slot));
        if (colors == NULL)
            continue;
        for (j = 1; j < 16; j++)
            gPlttBufferUnfaded[OBJ_PLTT_ID(slot) + j] = gPlttBufferFaded[OBJ_PLTT_ID(slot) + j] = GetHuedColor(colors[j], sStoneColors[place->stone], strength);
    }
}

static void Task_DrainStoneHue(u8 taskId)
{
    s16 *data = gTasks[taskId].data;

    if (++tTimer < 6)
        return;

    tTimer = 0;
    tStrength--;
    WriteMapPalettes(GetCurrentStonePlace(), tStrength);
    WritePeoplePalettes(GetCurrentStonePlace(), tStrength / 3);
    if (tStrength == 0)
    {
        ScriptContext_Enable();
        DestroyTask(taskId);
    }
}

// The stone is out of its place, and its colour runs out of the room.
// Script use: special DrainStoneHue; waitstate
void DrainStoneHue(void)
{
    u32 taskId;

    if (GetCurrentStonePlace() == NULL)
    {
        ScriptContext_Enable();
        return;
    }
    taskId = CreateTask(Task_DrainStoneHue, 80);
    gTasks[taskId].tStrength = GetStoneStrength(GetCurrentStonePlace());
}

#undef tTimer
#undef tStrength

#define SHIFT_STRENGTH 11
#define SHIFT_STEPS 12

#define tTimer data[0]
#define tFrom  data[1]
#define tTo    data[2]

static u16 GetShiftedColor(u16 color, u32 stone)
{
    if (stone >= ARRAY_COUNT(sStoneColors))
        return color;
    return GetHuedColor(color, sStoneColors[stone], SHIFT_STRENGTH);
}

static void Task_ShiftRoomHue(u8 taskId)
{
    s16 *data = gTasks[taskId].data;
    const struct MapLayout *layout = gMapHeader.mapLayout;
    u32 i, step, numPrimary = GetNumPalsInPrimary(layout);

    // Two frames for each step, half of the palettes in each
    step = tTimer / 2 + 1;
    for (i = 1 + (tTimer % 2); i < NUM_PALS_TOTAL * 16; i += 2)
    {
        const struct Tileset *tileset = (i / 16 < numPrimary) ? layout->primaryTileset : layout->secondaryTileset;
        u16 color = tileset->palettes[i / 16][i % 16];
        u16 from = GetShiftedColor(color, tFrom);
        u16 to = GetShiftedColor(color, tTo);
        s32 r = GET_R(from) + ((s32)GET_R(to) - (s32)GET_R(from)) * (s32)step / SHIFT_STEPS;
        s32 g = GET_G(from) + ((s32)GET_G(to) - (s32)GET_G(from)) * (s32)step / SHIFT_STEPS;
        s32 b = GET_B(from) + ((s32)GET_B(to) - (s32)GET_B(from)) * (s32)step / SHIFT_STEPS;

        gPlttBufferUnfaded[i] = gPlttBufferFaded[i] = RGB2(r, g, b);
    }

    if (++tTimer == SHIFT_STEPS * 2)
    {
        ScriptContext_Enable();
        DestroyTask(taskId);
    }
}

// REGIMON's cave: the light in the room goes from one stone's colour to the next.
// Script use: setvar VAR_0x8004, <old STONE_GLOW_*>; setvar VAR_0x8005, <new STONE_GLOW_*>; special ShiftRoomHue; waitstate
// STONE_GLOW_NONE is the cave's own light.
void ShiftRoomHue(void)
{
    u32 taskId = CreateTask(Task_ShiftRoomHue, 80);

    gTasks[taskId].tFrom = gSpecialVar_0x8004;
    gTasks[taskId].tTo = gSpecialVar_0x8005;
}

#undef tTimer
#undef tFrom
#undef tTo

// SCARLET's magic: the room and everybody in it turns red, but text boxes stay as they are.
// Script use: special TurnRoomRed; delay 40   (special TurnRoomBack puts the colours back)
#define PALETTES_ROOM (PALETTES_OBJECTS | 0x1FFF)
#define RED_STRENGTH 9
#define COLOR_SCARLET RGB(28, 0, 5)

void TurnRoomRed(void)
{
    BeginNormalPaletteFade(PALETTES_ROOM, 2, 0, RED_STRENGTH, COLOR_SCARLET);
}

// Somebody walked in while the room was red: colours them too, without a flash
void KeepRoomRed(void)
{
    BeginNormalPaletteFade(PALETTES_ROOM, 0, RED_STRENGTH, RED_STRENGTH, COLOR_SCARLET);
}

void TurnRoomBack(void)
{
    BeginNormalPaletteFade(PALETTES_ROOM, 2, RED_STRENGTH, 0, COLOR_SCARLET);
}

// The sleeping stones.
// The tilesets of these rooms (scripts/wake/room_power.py) know how far every pixel is from the pile: palette p has the five colors of the cave
// three times, for the distances p, p + 1 and p + 2. So each distance can be as bright as it likes. The people get the light of the place they stand in.
struct LitPalette
{
    u16 tag;
    u16 check; // two of the colors it was given, to notice when somebody loads the palette again
    u8 light;
    u8 awake;
};

static EWRAM_DATA struct LitPalette sLitPalettes[16] = {0};

static bool32 IsRoomLitByPile(const struct StonePlace *place)
{
    return place != NULL && place->pileLocalId && IsStonePlaceLit(place);
}

static u32 GetRegiAwake(void)
{
    return VarGet(VAR_POST_GAME_STATE) != 0 ? 16 : sRegiAwake; // back home after the story it never sleeps
}

static u32 MixLightBy(u32 asleep, u32 awake, u32 share)
{
    return asleep + ((s32)awake - (s32)asleep) * (s32)share / 16;
}

static u32 MixLight(u32 asleep, u32 awake)
{
    return MixLightBy(asleep, awake, GetRegiAwake());
}

// The light breathes, slowly while it sleeps
static u32 GetBreath(void)
{
    static const u8 sBreath[] = {32, 32, 31, 30, 29, 28, 27, 26, 26, 26, 27, 28, 29, 30, 31, 32};

    return sBreath[(gMain.vblankCounter1 >> 3) % ARRAY_COUNT(sBreath)];
}

// Works out every distance once and gives it to all the palettes that need it
static bool32 LightRoomFromPile(const struct StonePlace *place, u32 offset, u32 count, bool32 skipFaded)
{
    u16 colors[NUM_DISTANCES][NUM_CAVE_COLORS];
    u16 cave[NUM_CAVE_COLORS];
    u32 i, j, breath;
    u16 hue;

    if (!IsRoomLitByPile(place))
        return FALSE;

    hue = sStoneColors[place->stone];
    breath = GetBreath();
    for (i = 0; i < NUM_CAVE_COLORS; i++)
        cave[i] = GetHuedColor(gMapHeader.mapLayout->primaryTileset->palettes[0][i + 1], hue, place->strength);
    for (i = 0; i < NUM_DISTANCES; i++)
    {
        u32 light = MixLight(sRoomLightAsleep[i] * breath / 32, sRoomLightAwake[i]);

        for (j = 0; j < NUM_CAVE_COLORS; j++)
            colors[i][j] = ScaleColor(cave[j], light);
    }

    for (i = offset; i < offset + count; i++)
    {
        u32 index = i % 16;

        if (index == 0)
            gPlttBufferUnfaded[i] = RGB_BLACK;
        else
            gPlttBufferUnfaded[i] = colors[min(NUM_DISTANCES - 1, i / 16 + (index - 1) / NUM_CAVE_COLORS)][(index - 1) % NUM_CAVE_COLORS];
        if (!skipFaded)
            gPlttBufferFaded[i] = gPlttBufferUnfaded[i];
    }
    return TRUE;
}

static u32 GetDistanceFromPile(const struct StonePlace *place, const struct ObjectEvent *object)
{
    // Half pixels. They are close enough to a circle without a square root
    s32 x = abs(object->currentCoords.x - MAP_OFFSET - place->pileX) * 32;
    s32 y = abs(object->currentCoords.y - MAP_OFFSET - place->pileY) * 32;
    s32 distance = (x > y) ? x + y * 3 / 8 : y + x * 3 / 8;

    return min(NUM_DISTANCES - 1, distance / PIXELS_PER_DISTANCE);
}

static u16 GetPaletteCheck(u32 offset)
{
    return gPlttBufferUnfaded[offset + 2] ^ (gPlttBufferUnfaded[offset + 5] << 1);
}

// Everybody in the room is as bright as the place they're standing in
// Out of 16
static u32 GetLightOnPerson(const struct StonePlace *place, const struct ObjectEvent *object)
{
    // REGIMIND only lights up what it looks at
    if (place->stone == STONE_GLOW_MIND && place->darkUntilY && VarGet(VAR_POST_GAME_STATE) == 0)
        return (IsEyeOpen() && object->isPlayer) ? sEyeOnPlayer : 0;
    return GetRegiAwake();
}

static void LightPeopleFromPile(const struct StonePlace *place, bool32 all)
{
    u32 i, j;
    u8 distances[16];
    u8 awake[16];

    memset(distances, 0xFF, sizeof(distances));
    for (i = 0; i < OBJECT_EVENTS_COUNT; i++)
    {
        const struct ObjectEvent *object = &gObjectEvents[i];
        u32 slot;

        if (!object->active || object->localId == place->pileLocalId || object->localId == place->localId)
            continue;
        slot = gSprites[object->spriteId].oam.paletteNum;
        distances[slot] = min(distances[slot], GetDistanceFromPile(place, object));
        awake[slot] = GetLightOnPerson(place, object);
    }

    for (i = 0; i < 16; i++)
    {
        u16 tag;
        const u16 *colors;
        u32 light, strength, offset = OBJ_PLTT_ID(i);

        if (distances[i] == 0xFF)
            continue;
        tag = GetSpritePaletteTagByPaletteNum(i);
        light = distances[i];
        if (!all && sLitPalettes[i].tag == tag && sLitPalettes[i].light == light && sLitPalettes[i].awake == awake[i] && sLitPalettes[i].check == GetPaletteCheck(offset))
            continue;
        colors = GetObjectEventPaletteColors(tag);
        if (colors == NULL)
            continue;

        strength = MixLightBy(max(5, 14 - (s32)light), 4, awake[i]);
        light = MixLightBy(sPeopleLightAsleep[light], 32, awake[i]);
        for (j = 1; j < 16; j++)
            gPlttBufferUnfaded[offset + j] = ScaleColor(GetHuedColor(colors[j], sStoneColors[place->stone], strength), light);
        if (!gPaletteFade.active)
            CpuCopy16(&gPlttBufferUnfaded[offset + 1], &gPlttBufferFaded[offset + 1], 15 * sizeof(u16));
        sLitPalettes[i].tag = tag;
        sLitPalettes[i].light = distances[i];
        sLitPalettes[i].awake = awake[i];
        sLitPalettes[i].check = GetPaletteCheck(offset);
    }
}

static struct Sprite *GetPileSprite(const struct StonePlace *place)
{
    u32 objectId = GetObjectEventIdByLocalId(place->pileLocalId);

    if (objectId >= OBJECT_EVENTS_COUNT || !gObjectEvents[objectId].active)
        return NULL;
    return &gSprites[gObjectEvents[objectId].spriteId];
}

static void Task_LightFromPile(u8 taskId)
{
    s16 *data = gTasks[taskId].data;
    const struct StonePlace *place = GetCurrentStonePlace();
    struct Sprite *pile;

    if (!IsRoomLitByPile(place))
    {
        DestroyTask(taskId);
        return;
    }

    // It breathes in steps of eight frames
    if (++data[0] % 8 == 0 && GetRegiAwake() == 0 && !gPaletteFade.active)
        LightRoomFromPile(place, 0, NUM_PALS_TOTAL * 16, FALSE);
    LightPeopleFromPile(place, FALSE);

    pile = GetPileSprite(place);
    if (pile != NULL)
    {
        pile->animPaused = FALSE; // it doesn't hold still because somebody is talking
        // Back from the battle
        if (sRegiAwake == 16 && pile->animNum < POWER_PILE_ANIM_BUILDS)
            StartSpriteAnim(pile, POWER_PILE_ANIM_AWAKE);
    }
}

// Script use, in OnTransition: special PutRegiToSleep
void PutRegiToSleep(void)
{
    sRegiAwake = 0;
    memset(sLitPalettes, 0, sizeof(sLitPalettes));
}

#define tTimer data[0]
#define tStep  data[1]

enum
{
    WAKE_STIRS, // the stones tremble. Doesn't wait
    WAKE_BUILDS, // they build themselves up into the Regi, and the light goes up with it
    WAKE_ROARS, // it opens its jaw
};

// It's too tall for the screen, so the camera looks up while it builds itself
static s32 GetPanOverRegi(void)
{
    return -(s32)sRegiAwake * 5 / 4;
}

static void ShakeScreen(s32 timer, s32 strength)
{
    SetCameraPanning(0, GetPanOverRegi() + ((timer / 2) % 2 ? strength : -strength));
}

static void Task_WakeRegi(u8 taskId)
{
    s16 *data = gTasks[taskId].data;
    const struct StonePlace *place = GetCurrentStonePlace();
    struct Sprite *pile = GetPileSprite(place);
    bool32 done = FALSE;

    if (pile == NULL)
    {
        ScriptContext_Enable();
        DestroyTask(taskId);
        return;
    }
    pile->animPaused = FALSE;

    if (tTimer == 0)
    {
        SetCameraPanningCallback(NULL);
        StartSpriteAnim(pile, tStep == WAKE_BUILDS ? POWER_PILE_ANIM_BUILDS : POWER_PILE_ANIM_ROARS);
        if (tStep == WAKE_BUILDS)
            SetStoneGlowAnim(GLOW_ANIM_FLARE);
    }

    if (tStep == WAKE_BUILDS)
    {
        static const u8 sCracks[] = {0, 18, 30, 42, 52, 62};
        u32 i;

        for (i = 0; i < ARRAY_COUNT(sCracks); i++)
        {
            if (tTimer == sCracks[i])
                PlaySE(SE_M_ROCK_THROW);
        }
        if (tTimer == 76)
            PlaySE(SE_M_EXPLOSION);

        // The room gets brighter with every stone, and is all purple by the time it stands
        if (tTimer % 6 == 0 && sRegiAwake < 16)
        {
            sRegiAwake++;
            LightRoomFromPile(place, 0, NUM_PALS_TOTAL * 16, FALSE);
        }
        if (tTimer < 76)
            ShakeScreen(tTimer, 1);
        else if (tTimer < 96)
        {
            ShakeScreen(tTimer, 3);
            BlendPalettes(PALETTES_MAP, (96 - tTimer) / 2, RGB(29, 22, 31));
        }
        else if (tTimer == 96)
        {
            sRegiAwake = 16;
            LightRoomFromPile(place, 0, NUM_PALS_TOTAL * 16, FALSE);
            SetCameraPanning(0, GetPanOverRegi());
        }
        done = (tTimer >= 140);
    }
    else
    {
        // Mouth shut, and then all of it at once. The light beats with its voice
        if (tTimer == 26)
            PlayRegiRoar(gSpecialVar_0x8005);
        if (tTimer >= 28 && tTimer < 112)
        {
            s32 beat = tTimer % 12;

            ShakeScreen(tTimer, tTimer < 90 ? 3 : 1);
            BlendPalettes(PALETTES_MAP, tTimer < 100 ? (beat < 6 ? beat : 12 - beat) : 0, sStoneColors[place->stone]);
        }
        else if (tTimer == 112)
        {
            BlendPalettes(PALETTES_MAP, 0, RGB_BLACK);
            SetCameraPanning(0, GetPanOverRegi());
        }
        done = (tTimer >= 150);
    }

    tTimer++;
    if (done)
    {
        StartSpriteAnim(pile, POWER_PILE_ANIM_AWAKE);
        SetStoneGlowAnim(GLOW_ANIM_REST);
        ScriptContext_Enable();
        DestroyTask(taskId);
    }
}

// Script use: setvar VAR_0x8004, <step>; setvar VAR_0x8005, <species>; special WakeRegi; and waitstate if the step isn't 0
void WakeRegi(void)
{
    const struct StonePlace *place = GetCurrentStonePlace();
    struct Sprite *pile = place != NULL ? GetPileSprite(place) : NULL;

    if (gSpecialVar_0x8004 == WAKE_STIRS)
    {
        if (pile != NULL)
        {
            StartSpriteAnim(pile, POWER_PILE_ANIM_STIRS);
            SetStoneGlowAnim(GLOW_ANIM_FLARE);
        }
        return;
    }
    if (pile == NULL)
    {
        ScriptContext_Enable();
        return;
    }
    gTasks[CreateTask(Task_WakeRegi, 78)].tStep = gSpecialVar_0x8004;
}

#undef tTimer
#undef tStep

// So that nobody stands in the stones: the pile is wider than one block.
// Script use, in OnLoad: setvar VAR_0x8004, TRUE; special BlockSidesOfPile
void BlockSidesOfPile(void)
{
    const struct StonePlace *place = GetCurrentStonePlace();

    if (place == NULL || !place->pileLocalId)
        return;
    MapGridSetMetatileImpassabilityAt(place->pileX - 1 + MAP_OFFSET, place->pileY + MAP_OFFSET, gSpecialVar_0x8004);
    MapGridSetMetatileImpassabilityAt(place->pileX + 1 + MAP_OFFSET, place->pileY + MAP_OFFSET, gSpecialVar_0x8004);
}

// True forms.
// REGIREAL and REGISOUL do it in the open: there the world goes dark for as long as it takes.
// REGITIME, REGISPACE and REGIMIND wait in a dark room, and all you can see is the light around them. When you touch them
// they show you what they really look like: as big as in a battle, with the pictures of graphics/pokemon/*/wake.png and film.png.
#define TAG_TRUE_FORM 0x7E11
#define TAG_WHIRLPOOL 0x7E12
#define TRUE_FORM_SIZE (64 * 64 / 2)

#define LIGHT_ASLEEP 8 // out of 32
#define CAMERA_OVER_TRUE_FORM 24 // pixels
#define FRAMES_ROAR_STARTS 24
#define FRAMES_ROAR_FADES 128
#define FRAMES_ROAR_ENDS 170
#define REGIREAL_NOTHING 0xFF // only the lake

enum
{
    TRUE_FORM_COMES, // the pictures up to the roar. The room lights up with them
    TRUE_FORM_ROARS,
};

struct TrueFormStep
{
    u8 picture;
    u8 ticks; // 0 ends it
    u8 light; // of the room, out of 16
    u8 shake;
    s8 look; // REGIMIND: where the eye looks. The slope of its look, out of 64
    u8 wide; // REGIMIND: how far it sees to both sides. 0 = the eye is closed
    bool8 flips; // REGIREAL: every color turns into its opposite
    bool8 whirlpool; // REGIREAL: from here on the lake spins
    u16 sound; // instead of the one below
};

struct TrueForm
{
    u16 species;
    const u8 *pictures; // packed
    const struct TrueFormStep *steps;
    u8 roarFrom, roarTo; // these pictures go round while it roars
    u8 ticks;
    u16 sound; // for every new picture that shakes the room
    s8 gemX, gemY; // where its light begins
};

static const u8 ALIGNED(4) sTrueFormRegitime_Gfx[] = INCBIN_U8("graphics/pokemon/regitime/wake.bin");
static const u8 ALIGNED(4) sTrueFormRegimind_Gfx[] = INCBIN_U8("graphics/pokemon/regimind/wake.bin");
static const u8 ALIGNED(4) sTrueFormRegisoul_Gfx[] = INCBIN_U8("graphics/pokemon/regisoul/wake.bin");
static const u8 ALIGNED(4) sTrueFormRegireal_Gfx[] = INCBIN_U8("graphics/pokemon/regireal/wake.bin");
static const u8 ALIGNED(4) sWhirlpool_Gfx[] = INCBIN_U8("graphics/pokemon/regireal/whirlpool.bin");
static const u16 sWhirlpool_Pal[] = INCGFX_U16("graphics/pokemon/regireal/whirlpool.png", ".gbapal");
static const u8 ALIGNED(4) sTrueFormRegispace_Gfx[] = INCBIN_U8("graphics/pokemon/regispace/film.bin");

// The gem swings alone, then a shape holds it, and then you can see what it is
static const struct TrueFormStep sTrueFormStepsRegitime[] =
{
    {0, 7}, {1, 7}, {2, 7}, {3, 7}, {4, 7}, {5, 7}, {6, 7}, {7, 7}, {8, 7}, {9, 7}, {10, 7}, {11, 7},
    {12, 7, 2}, {13, 7, 2}, {14, 7, 2}, {15, 7, 2}, {16, 7, 3}, {17, 7, 3}, {18, 7, 3}, {19, 7, 3}, {20, 7, 4}, {21, 7, 4}, {22, 7, 4}, {23, 7, 4},
    {24, 6, 10, 2}, {25, 6, 16}, {26, 6, 16}, {27, 6, 16}, {28, 6, 16}, {29, 6, 16}, {30, 6, 16}, {31, 6, 16}, {32, 6, 16}, {33, 6, 16},
    {0, 0},
};

// Its gem cracks, and a galaxy pours up out of it
static const struct TrueFormStep sTrueFormStepsRegispace[] =
{
    {0, 40}, {1, 6, 0, 1}, {0, 24}, {1, 6, 0, 1}, {0, 12}, {1, 14, 1, 1},
    {2, 6, 2, 2}, {3, 6, 3}, {4, 6, 4}, {5, 6, 6}, {6, 6, 8}, {7, 6, 10, 1}, {8, 6, 12}, {9, 6, 13}, {10, 6, 14}, {11, 6, 15},
    {12, 6, 16, 2}, {13, 6, 16}, {14, 6, 16}, {15, 7, 16}, {16, 7, 16}, {17, 8, 16}, {18, 8, 16}, {19, 14, 16},
    {0, 0},
};

// It opens, it looks for you, and it finds you
static const struct TrueFormStep sTrueFormStepsRegimind[] =
{
    {0, 50}, {1, 5, 1, 0, 0, 3}, {0, 30}, {1, 5, 1, 0, 0, 3}, {2, 6, 3, 1, 0, 10}, {3, 6, 6, 0, 0, 20}, {4, 6, 9, 0, 0, 26}, {5, 34, 10, 0, 0, 28},
    {6, 44, 10, 0, -84, 28}, {5, 5, 10, 0, 0, 26}, {7, 44, 10, 0, 84, 28}, {5, 5, 10, 0, 0, 26}, {10, 4, 10}, {0, 5, 10}, {10, 4, 10}, {5, 40, 10, 0, 0, 24},
    {8, 16, 16, 2, 0, 18},
    {0, 0},
};

// There's a light in the red lake, and its heart beats. Then the lake begins to spin around it. In the middle of the whirlpool a red void tears open and grows,
// a mirror comes up out of it, and something on the other side of the mirror bangs on it until it breaks
static const struct TrueFormStep sTrueFormStepsRegireal[] =
{
    {REGIREAL_NOTHING, 36, 14}, {REGIREAL_NOTHING, 34, 13, 1, .sound = SE_M_BELLY_DRUM}, {REGIREAL_NOTHING, 28, 12, 1, .sound = SE_M_BELLY_DRUM}, {REGIREAL_NOTHING, 22, 11, 1, .sound = SE_M_BELLY_DRUM},
    {REGIREAL_NOTHING, 90, 10, .whirlpool = TRUE, .sound = SE_M_WHIRLPOOL}, {REGIREAL_NOTHING, 50, 8, 1, .sound = SE_M_WHIRLPOOL},
    {0, 5, 7, .sound = SE_M_FLAME_WHEEL2}, {REGIREAL_NOTHING, 26, 7}, {0, 5, 7}, {1, 7, 7, 1, .sound = SE_M_FLAME_WHEEL2}, {2, 5, 7}, {1, 5, 7}, {2, 16, 7},
    {3, 6, 7, 2, .sound = SE_ICE_CRACK}, {4, 7, 7}, {5, 6, 7, 1}, {6, 14, 7}, {7, 6, 8, 2, .sound = SE_ICE_CRACK}, {8, 7, 8}, {9, 6, 8, 1}, {10, 12, 8},
    {11, 6, 9, 3, .sound = SE_M_SELF_DESTRUCT}, {12, 6, 9, 2}, {13, 6, 9, 1}, {14, 6, 9}, {12, 6, 8}, {13, 6, 8}, {14, 6, 8}, {12, 6, 7}, {13, 6, 7},
    {15, 7, 6, 1, .sound = SE_M_WHIRLPOOL}, {16, 7, 6}, {17, 7, 6}, {18, 7, 6}, {19, 7, 6}, {20, 7, 6}, {21, 7, 6}, {22, 7, 6}, {23, 7, 6}, {24, 7, 6},
    {25, 7, 6}, {26, 7, 6}, {27, 7, 6}, {25, 7, 6}, {26, 7, 6}, {27, 7, 6}, {25, 7, 6}, {26, 7, 5}, {27, 7, 5}, {25, 7, 5}, {26, 7, 5}, {27, 7, 5},
    {30, 5, 7, 2, .sound = SE_M_HEADBUTT}, {29, 20, 6}, {26, 7, 6}, {27, 7, 6}, {25, 7, 6}, {26, 7, 6},
    {31, 5, 8, 2, .sound = SE_M_HEADBUTT}, {29, 14, 7}, {25, 7, 7}, {26, 7, 7},
    {32, 5, 9, 3, .sound = SE_M_STRENGTH}, {29, 8, 8}, {30, 5, 9, 3, .sound = SE_M_HEADBUTT}, {29, 7, 8}, {31, 5, 9, 3, .sound = SE_M_HEADBUTT}, {29, 22, 7},
    {33, 6, 11, 3, .sound = SE_ICE_CRACK}, {34, 24, 9}, {33, 5, 11, 3, .sound = SE_M_HEADBUTT}, {34, 14, 10},
    {35, 6, 13, 4, .sound = SE_ICE_CRACK}, {36, 30, 12},
    {37, 7, 16, 4, .flips = TRUE, .sound = SE_ICE_BREAK}, {38, 9, 16, 2, .flips = TRUE}, {39, 30, 16},
    {0, 0},
};

// First the head of an old one: all of its stones come back to it, and it stands up like it used to
#define REGISOUL_STONES_COME_BACK \
    {24, 40, 12}, {25, 10, 10, 1, .sound = SE_M_FLAME_WHEEL2}, {24, 20, 8}, {25, 24, 8, 1, .sound = SE_M_FLAME_WHEEL2}, \
    {22, 5, 8, 1, .sound = SE_M_ROCK_THROW}, {21, 5, 8}, {20, 5, 8, 1, .sound = SE_M_ROCK_THROW}, {19, 5, 8}, {18, 5, 8, 1, .sound = SE_M_STRENGTH}

// Then it starts to act strangely, its head throbs, it breaks to pieces, and its head breaks open
#define REGISOUL_BREAKS_OUT \
    {0, 30, 8}, {1, 16, 8}, {0, 16, 8}, {1, 16, 8}, {0, 24, 8}, \
    {2, 3, 7, 1, .sound = SE_M_ROCK_THROW}, {3, 3, 7}, {2, 3, 7}, {0, 34, 7}, {4, 5, 7, 1, .sound = SE_M_ROCK_THROW}, {0, 14, 7}, {5, 5, 7, 1, .sound = SE_M_ROCK_THROW}, {6, 26, 7}, {0, 8, 6}, \
    {2, 3, 6, 1, .sound = SE_M_ROCK_THROW}, {3, 3, 6}, {5, 3, 6}, {4, 3, 6}, {6, 3, 6}, {3, 3, 6}, {0, 20, 6}, \
    {7, 26, 5}, {8, 7, 6, 1, .sound = SE_M_BELLY_DRUM}, {7, 24, 5}, {8, 7, 6, 1, .sound = SE_M_BELLY_DRUM}, {9, 18, 5}, {10, 7, 7, 1, .sound = SE_M_BELLY_DRUM}, {9, 14, 5}, \
    {10, 7, 7, 1, .sound = SE_M_BELLY_DRUM}, {11, 10, 6}, {12, 7, 9, 2, .sound = SE_M_BELLY_DRUM}, {11, 8, 6}, {12, 7, 9, 2, .sound = SE_M_BELLY_DRUM}, {11, 6, 6}, {12, 7, 9, 2, .sound = SE_M_BELLY_DRUM}, \
    {13, 22, 6, 1, .sound = SE_ICE_CRACK}, {14, 18, 8, 1, .sound = SE_ICE_CRACK}, {15, 12, 12, 2, .sound = SE_ICE_CRACK}, \
    {16, 4, 16, 4, .sound = SE_M_SELF_DESTRUCT}, {17, 5, 16, 4}, {18, 5, 14, 3}, {19, 5, 11, 2}, {20, 5, 9, 1}, {21, 5, 8}, {22, 5, 7}, {23, 9, 6, 2, .sound = SE_M_STRENGTH}, {24, 60, 5}

#define REGISOUL_COMES_OUT \
    {25, 14, 6, .sound = SE_M_FLAME_WHEEL2}, {24, 10, 6}, {25, 22, 7, .sound = SE_M_FLAME_WHEEL2}, {26, 14, 8, 1, .sound = SE_ICE_CRACK}, {27, 16, 10, 1, .sound = SE_ICE_CRACK}, \
    {28, 6, 16, 3, .sound = SE_M_SELF_DESTRUCT}, {29, 6, 16, 2}, {30, 6, 16, 1}, {31, 6, 16}, {32, 6, 16}, {33, 6, 16}, {34, 6, 16}, {35, 6, 16}, \
    {0, 0}

static const struct TrueFormStep sTrueFormStepsRegisoul[] = {REGISOUL_BREAKS_OUT, REGISOUL_COMES_OUT};
static const struct TrueFormStep sTrueFormStepsRegisoulAltar[] = {REGISOUL_STONES_COME_BACK, REGISOUL_BREAKS_OUT, REGISOUL_COMES_OUT};

static const struct TrueForm sTrueForms[] =
{
    {SPECIES_REGITIME, sTrueFormRegitime_Gfx, sTrueFormStepsRegitime, 36, 47, 3, SE_M_SELF_DESTRUCT, -14, 4},
    {SPECIES_REGISPACE, sTrueFormRegispace_Gfx, sTrueFormStepsRegispace, 7, 19, 3, SE_M_ROCK_THROW, 0, 7},
    {SPECIES_REGIMIND, sTrueFormRegimind_Gfx, sTrueFormStepsRegimind, 8, 9, 4, SE_M_DETECT, 0, -16},
    {SPECIES_REGIREAL, sTrueFormRegireal_Gfx, sTrueFormStepsRegireal, 39, 43, 5, SE_ICE_CRACK, 0, 0},
    {SPECIES_REGISOUL, sTrueFormRegisoul_Gfx, sTrueFormStepsRegisoul, 36, 49, 4, SE_M_ROCK_THROW, 0, 2},
};

static const struct OamData sOamData_TrueForm =
{
    .shape = SPRITE_SHAPE(64x64),
    .size = SPRITE_SIZE(64x64),
    .priority = 1,
};

static const struct SpriteTemplate sSpriteTemplate_TrueForm =
{
    .tileTag = TAG_TRUE_FORM,
    .paletteTag = TAG_TRUE_FORM,
    .oam = &sOamData_TrueForm,
    .anims = gDummySpriteAnimTable,
    .callback = SpriteCallbackDummy,
};

static bool32 IsTrueFormOnScreen(void)
{
    return GetSpriteTileStartByTag(TAG_TRUE_FORM) != 0xFFFF;
}

static bool32 IsRoomDark(const struct StonePlace *place)
{
    return place != NULL
        && place->darkUntilY > gSaveBlock1Ptr->pos.y
        && VarGet(VAR_POST_GAME_STATE) == 0
        && VarGet(place->stateVar) == 1;
}

static u32 GetDarkRoomLight(void)
{
    // REGIMIND doesn't light up the room. While it's looking, the darkness is laid over everything its look doesn't reach
    if (GetCurrentStonePlace()->stone == STONE_GLOW_MIND)
        return IsEyeOpen() ? 34 : LIGHT_ASLEEP;
    return MixLight(LIGHT_ASLEEP, 32);
}

static void LightDarkRoom(const struct StonePlace *place)
{
    u32 i;
    const struct MapLayout *layout = gMapHeader.mapLayout;
    u32 numPrimary = GetNumPalsInPrimary(layout);

    for (i = 1; i < NUM_PALS_TOTAL * 16; i++)
    {
        const struct Tileset *tileset = (i / 16 < numPrimary) ? layout->primaryTileset : layout->secondaryTileset;

        gPlttBufferUnfaded[i] = ScaleColor(GetHuedColor(tileset->palettes[i / 16][i % 16], sStoneColors[place->stone], place->strength), GetDarkRoomLight());
        if (!gPaletteFade.active)
            gPlttBufferFaded[i] = gPlttBufferUnfaded[i];
    }
}

static void Task_LightDarkRoom(u8 taskId)
{
    const struct StonePlace *place = GetCurrentStonePlace();

    if (IsRoomDark(place))
        LightPeopleFromPile(place, FALSE);
    else
        DestroyTask(taskId);
}

// The lights go out while you're in the room.
// Script use, on a black screen: special DarkenRegiRoom
void DarkenRegiRoom(void)
{
    const struct StonePlace *place = GetCurrentStonePlace();

    PutRegiToSleep();
    if (!IsRoomDark(place))
        return;
    LightDarkRoom(place);
    if (!FuncIsActiveTask(Task_LightDarkRoom))
        CreateTask(Task_LightDarkRoom, 79);
}

#define tTimer    data[0]
#define tPart     data[1]
#define tStep     data[2]
#define tSpriteId data[3]
#define tFrame    data[4]
#define tForm     data[5]
#define tPan      data[6]
#define tFromAltar data[7]

// The look of REGIMIND: a beam that falls out of its eye. Outside of it the screen is darkened, and the beam is a window without that
#define EYE_DARKNESS 12 // out of 16. As dark as LIGHT_ASLEEP
#define EYE_SOFT_EDGE 4 // pixels, on every second line

static EWRAM_DATA s16 sEyeLook = 0; // where it looks now, and how wide. It gets there step by step. Slopes, out of 1024
static EWRAM_DATA s16 sEyeWide = 0;
static EWRAM_DATA s16 sEyeLookGoal = 0;
static EWRAM_DATA s16 sEyeWideGoal = 0;

static const struct ScanlineEffectParams sEyeBeamParams =
{
    &REG_WIN0H,
    ((DMA_ENABLE | DMA_START_HBLANK | DMA_REPEAT | DMA_DEST_RELOAD) << 16) | 1,
    1,
    0,
};

static void DrawEyeBeam(const struct Sprite *sprite, u16 *lines)
{
    s32 y;
    s32 eyeX = sprite->x + gSpriteCoordOffsetX + sEyeLook / 128; // the pupil moves with it
    s32 eyeY = sprite->y + gSpriteCoordOffsetY;

    for (y = 0; y < DISPLAY_HEIGHT; y++)
    {
        s32 down = y - eyeY, left, right, edge;

        if (down < 0 || sEyeWide < 32)
        {
            lines[y] = 0;
            continue;
        }
        edge = (y % 2) ? min(down / 6, EYE_SOFT_EDGE) : 0;
        left = eyeX - 4 - edge + down * (sEyeLook - sEyeWide) / 1024;
        right = eyeX + 4 + edge + down * (sEyeLook + sEyeWide) / 1024;
        lines[y] = WIN_RANGE(max(0, min(left, DISPLAY_WIDTH)), max(0, min(right, DISPLAY_WIDTH)));
    }
}

static void Task_EyeBeam(u8 taskId)
{
    s32 onPlayer = 0;

    sEyeLook += (sEyeLookGoal - sEyeLook) / 6;
    sEyeWide += (sEyeWideGoal - sEyeWide) / 3;
    if (sEyeWideGoal == 0)
        sEyeWide = 0; // an eye shuts at once
    if (sEyeWide >= 32 && abs(sEyeLook) < sEyeWide + 160)
        onPlayer = 16;
    if (sEyeOnPlayer < onPlayer)
        sEyeOnPlayer += 4;
    else if (sEyeOnPlayer > onPlayer)
        sEyeOnPlayer -= 4;
    if (gScanlineEffect.state != 0)
        DrawEyeBeam(&gSprites[gTasks[taskId].tSpriteId], gScanlineEffectRegBuffers[gScanlineEffect.srcBuffer]);
}

static bool32 IsEyeOpen(void)
{
    return FuncIsActiveTask(Task_EyeBeam);
}

static void OpenEye(const struct StonePlace *place, u32 spriteId)
{
    u32 taskId = CreateTask(Task_EyeBeam, 79);

    gTasks[taskId].tSpriteId = spriteId;
    sEyeLook = sEyeWide = sEyeLookGoal = sEyeWideGoal = 0;
    sEyeOnPlayer = 0;
    CpuFill16(0, gScanlineEffectRegBuffers, sizeof(gScanlineEffectRegBuffers));
    ScanlineEffect_SetParams(sEyeBeamParams);
    SetGpuReg(REG_OFFSET_WIN0V, WIN_RANGE(0, DISPLAY_HEIGHT));
    SetGpuReg(REG_OFFSET_WINOUT, WINOUT_WIN01_BG_ALL | WINOUT_WIN01_OBJ | WINOUT_WIN01_CLR | WINOUT_WINOBJ_BG0);
    SetGpuReg(REG_OFFSET_BLDCNT, BLDCNT_TGT1_BG1 | BLDCNT_TGT1_BG2 | BLDCNT_TGT1_BG3 | BLDCNT_TGT2_BG1 | BLDCNT_TGT2_BG2 | BLDCNT_TGT2_BG3 | BLDCNT_TGT2_OBJ | BLDCNT_EFFECT_DARKEN);
    SetGpuReg(REG_OFFSET_BLDY, EYE_DARKNESS);
    LightDarkRoom(place);
}

#define OPEN_WORLD_DARKNESS 13 // out of 16
#define FRAMES_WORLD_FLIPS 40 // REGIREAL snaps its fingers this often

static EWRAM_DATA u8 sOpenWorldDarkness = 0;
static EWRAM_DATA bool8 sIsWorldFlipped = FALSE;
static EWRAM_DATA u16 *sOpenWorldColors = NULL; // the world as it looked before, with the night or the morning in it

static u32 GetPalettesAroundTrueForm(void)
{
    u32 palettes = PALETTES_ALL & ~(0x10000 << IndexOfSpritePaletteTag(TAG_TRUE_FORM));
    u32 whirlpool = IndexOfSpritePaletteTag(TAG_WHIRLPOOL);

    if (whirlpool != 0xFF)
        palettes &= ~(0x10000 << whirlpool);
    return palettes;
}

// Everything but the REGI goes dark, and sometimes every color turns into its opposite
static void LightOpenWorld(u32 darkness, bool32 flips)
{
    if (sOpenWorldDarkness == darkness && sIsWorldFlipped == flips)
        return;
    sOpenWorldDarkness = darkness;
    sIsWorldFlipped = flips;
    if (sOpenWorldColors != NULL)
        BlendPalettesFine(GetPalettesAroundTrueForm(), sOpenWorldColors, gPlttBufferFaded, darkness, RGB_BLACK);
    if (flips)
        InvertPlttBuffer(GetPalettesAroundTrueForm());
}

// REGIREAL's lake: two sprites next to each other. First there's a light under the water, then a whirlpool grows out of it and keeps turning
#define WHIRLPOOL_SIZE (2 * TRUE_FORM_SIZE)
#define WHIRLPOOL_LOWER 15 // pixels, so that its middle is where the void opens
#define WHIRLPOOL_TICKS 4
#define LAKE_LIGHT_TICKS 9
#define NUM_LAKE_LIGHTS 4
#define NUM_WHIRLPOOL_GROWS 14
#define NUM_WHIRLPOOL_TURNS 10

#define sTicks     data[0]
#define sPicture   data[1]
#define sHandObjectId  data[2]
#define sRightId   data[3]
#define sIsTurning data[4]
#define sHandLocalId data[5]

static EWRAM_DATA u8 ALIGNED(4) sTrueFormBuffer[TRUE_FORM_SIZE] = {0};
static EWRAM_DATA u8 ALIGNED(4) sWhirlpoolBuffer[WHIRLPOOL_SIZE] = {0};

static void UnpackWhirlpool(u32 picture)
{
    UnpackStripPicture(sWhirlpool_Gfx, picture * 2, sWhirlpoolBuffer);
    UnpackStripPicture(sWhirlpool_Gfx, picture * 2 + 1, sWhirlpoolBuffer + TRUE_FORM_SIZE);
}

// It's REGIREAL, but nobody has seen it yet
static bool32 IsLightInLake(const struct ObjectEvent *object)
{
    return object->graphicsId == OBJ_EVENT_GFX_GIANT_HAND && object->movementType == MOVEMENT_TYPE_INVISIBLE && object->invisible;
}

static void SpriteCB_Whirlpool(struct Sprite *sprite)
{
    const struct ObjectEvent *object = &gObjectEvents[sprite->sHandObjectId];
    const struct Sprite *hand = &gSprites[object->spriteId];
    struct Sprite *right = &gSprites[sprite->sRightId];
    u32 picture;

    if (!object->active || object->localId != sprite->sHandLocalId)
    {
        DestroySprite(right);
        DestroySprite(sprite);
        FreeSpriteTilesByTag(TAG_WHIRLPOOL);
        FreeSpritePaletteByTag(TAG_WHIRLPOOL);
        return;
    }
    sprite->x = hand->x - 32;
    right->x = hand->x + 32;
    sprite->y = right->y = hand->y + WHIRLPOOL_LOWER;
    sprite->invisible = right->invisible = !object->invisible;

    if (++sprite->sTicks < (sprite->sIsTurning ? WHIRLPOOL_TICKS : LAKE_LIGHT_TICKS))
        return;
    sprite->sTicks = 0;
    sprite->sPicture++;
    if (sprite->sIsTurning)
    {
        if (sprite->sPicture >= NUM_LAKE_LIGHTS + NUM_WHIRLPOOL_GROWS + NUM_WHIRLPOOL_TURNS)
            sprite->sPicture = NUM_LAKE_LIGHTS + NUM_WHIRLPOOL_GROWS;
        picture = sprite->sPicture;
    }
    else
    {
        // brighter and darker
        sprite->sPicture %= 2 * (NUM_LAKE_LIGHTS - 1);
        picture = min(sprite->sPicture, 2 * (NUM_LAKE_LIGHTS - 1) - sprite->sPicture);
    }
    UnpackWhirlpool(picture);
    RequestSpriteCopy(sWhirlpoolBuffer, (u8 *)OBJ_VRAM0 + sprite->oam.tileNum * TILE_SIZE_4BPP, WHIRLPOOL_SIZE, FALSE, 0);
}

static void TryCreateLakeLight(const struct StonePlace *place)
{
    static const struct SpriteSheet sheet = {sWhirlpoolBuffer, WHIRLPOOL_SIZE, TAG_WHIRLPOOL};
    static const struct SpritePalette palette = {sWhirlpool_Pal, TAG_WHIRLPOOL};
    struct SpriteTemplate template = sSpriteTemplate_TrueForm;
    struct OamData oam = sOamData_TrueForm;
    u32 left, right;
    u32 objectId = GetObjectEventIdByLocalId(place->localId);

    if (place->lakePalette == 0 || objectId >= OBJECT_EVENTS_COUNT || gObjectEvents[objectId].movementType != MOVEMENT_TYPE_INVISIBLE
     || GetSpriteTileStartByTag(TAG_WHIRLPOOL) != 0xFFFF)
        return;

    UnpackWhirlpool(0);
    LoadSpriteSheet(&sheet);
    if (GetSpriteTileStartByTag(TAG_WHIRLPOOL) == 0xFFFF)
        return;
    if (LoadSpritePalette(&palette) == 0xFF)
    {
        FreeSpriteTilesByTag(TAG_WHIRLPOOL);
        return;
    }
    oam.priority = 2;
    template.tileTag = template.paletteTag = TAG_WHIRLPOOL;
    template.oam = &oam;
    left = CreateSprite(&template, 0, 0, 0xF2);
    right = CreateSprite(&template, 0, 0, 0xF2);
    if (left == MAX_SPRITES || right == MAX_SPRITES)
    {
        if (left != MAX_SPRITES)
            DestroySprite(&gSprites[left]);
        FreeSpriteTilesByTag(TAG_WHIRLPOOL);
        FreeSpritePaletteByTag(TAG_WHIRLPOOL);
        return;
    }
    gSprites[left].coordOffsetEnabled = gSprites[right].coordOffsetEnabled = TRUE;
    gSprites[left].invisible = gSprites[right].invisible = TRUE;
    gSprites[left].callback = SpriteCB_Whirlpool;
    gSprites[left].sHandObjectId = objectId;
    gSprites[left].sHandLocalId = place->localId;
    gSprites[left].sRightId = right;
    gSprites[right].oam.tileNum += TRUE_FORM_SIZE / TILE_SIZE_4BPP;
}

static void StartWhirlpool(void)
{
    u32 i;

    for (i = 0; i < MAX_SPRITES; i++)
    {
        if (gSprites[i].inUse && gSprites[i].callback == SpriteCB_Whirlpool)
        {
            gSprites[i].sIsTurning = TRUE;
            gSprites[i].sPicture = NUM_LAKE_LIGHTS - 1;
            gSprites[i].sTicks = 0;
        }
    }
}

#undef sTicks
#undef sPicture
#undef sHandObjectId
#undef sRightId
#undef sIsTurning
#undef sHandLocalId

static void ShowTrueFormPicture(const struct TrueForm *form, const struct Sprite *sprite, u32 picture)
{
    UnpackStripPicture(form->pictures, picture, sTrueFormBuffer);
    RequestSpriteCopy(sTrueFormBuffer, (u8 *)OBJ_VRAM0 + sprite->oam.tileNum * TILE_SIZE_4BPP, TRUE_FORM_SIZE, FALSE, 0);
}

static void Task_ShowTrueForm(u8 taskId)
{
    s16 *data = gTasks[taskId].data;
    const struct StonePlace *place = GetCurrentStonePlace();
    const struct TrueForm *form = &sTrueForms[tForm];
    struct Sprite *sprite = &gSprites[tSpriteId];

    if (tPart == TRUE_FORM_COMES)
    {
        const struct TrueFormStep *step = &(tFromAltar ? sTrueFormStepsRegisoulAltar : form->steps)[tStep];

        if (step->ticks == 0)
        {
            tPart = TRUE_FORM_ROARS;
            tTimer = 0;
            tFrame = 0;
            return;
        }
        if (tTimer == 0)
        {
            sprite->invisible = (step->picture == REGIREAL_NOTHING);
            if (!sprite->invisible)
                ShowTrueFormPicture(form, sprite, step->picture);
            if (step->whirlpool)
                StartWhirlpool();
            if (step->sound)
                PlaySE(step->sound);
            else if (step->shake)
                PlaySE(form->sound);
            sEyeLookGoal = step->look * 16;
            sEyeWideGoal = step->wide * 16;
        }
        if (!IsRoomDark(place))
        {
            s32 goal = OPEN_WORLD_DARKNESS * (16 - step->light) / 16;

            if (tTimer % 2 == 0)
                goal = sOpenWorldDarkness;
            else
                goal = sOpenWorldDarkness + (goal > sOpenWorldDarkness) - (goal < sOpenWorldDarkness);
            sRegiAwake = step->light;
            LightOpenWorld(goal, step->flips);
        }
        else if (sRegiAwake < step->light)
        {
            sRegiAwake++;
            LightDarkRoom(place);
        }
        if (tPan < CAMERA_OVER_TRUE_FORM && tTimer % 2)
            tPan++;
        SetCameraPanning(0, -tPan + ((tTimer / 2) % 2 ? step->shake : -step->shake));
        if (++tTimer >= step->ticks)
        {
            tTimer = 0;
            tStep++;
        }
        return;
    }

    // It holds still. And then all of it at once
    if (tTimer == FRAMES_ROAR_STARTS)
    {
        sRegiAwake = 16;
        if (IsRoomDark(place))
            LightDarkRoom(place);
        else
            LightOpenWorld(0, FALSE);
        SetStoneGlowAnim(GLOW_ANIM_FLARE);
        PlayRegiRoar(form->species);
    }
    if (tTimer >= FRAMES_ROAR_STARTS && tTimer % form->ticks == 0)
    {
        ShowTrueFormPicture(form, sprite, form->roarFrom + tFrame);
        if (++tFrame > form->roarTo - form->roarFrom)
            tFrame = 0;
    }
    if (tTimer >= FRAMES_ROAR_STARTS && tTimer < FRAMES_ROAR_FADES)
    {
        s32 beat = tTimer % 12;
        s32 strength = tTimer < FRAMES_ROAR_FADES - 30 ? 3 : 1;

        SetCameraPanning(0, -tPan + ((tTimer / 2) % 2 ? strength : -strength));
        sEyeWideGoal = 440 + (beat < 6 ? beat : 12 - beat) * 24;
        if (form->species == SPECIES_REGIREAL)
            LightOpenWorld(0, (tTimer - FRAMES_ROAR_STARTS) % FRAMES_WORLD_FLIPS >= FRAMES_WORLD_FLIPS / 2);
        else
            BlendPalettesFine(PALETTES_MAP, sOpenWorldColors != NULL ? sOpenWorldColors : gPlttBufferUnfaded, gPlttBufferFaded, tTimer < FRAMES_ROAR_FADES - 12 ? (beat < 6 ? beat : 12 - beat) : 0, sStoneColors[place != NULL ? place->stone : STONE_GLOW_SOUL]);
    }
    else if (tTimer == FRAMES_ROAR_FADES)
    {
        if (sOpenWorldColors != NULL)
        {
            BlendPalettesFine(GetPalettesAroundTrueForm(), sOpenWorldColors, gPlttBufferFaded, 0, RGB_BLACK);
            FREE_AND_SET_NULL(sOpenWorldColors);
        }
        else
        {
            BlendPalettes(PALETTES_MAP, 0, RGB_BLACK);
        }
        SetCameraPanning(0, -tPan);
        sEyeWideGoal = 400;
        SetStoneGlowAnim(GLOW_ANIM_REST);
    }
    if (tTimer == FRAMES_ROAR_ENDS)
        ScriptContext_Enable(); // but it doesn't stop moving
    if (tTimer <= FRAMES_ROAR_ENDS)
        tTimer++;
    else if (++tTimer >= FRAMES_ROAR_ENDS + 1 + form->ticks * 12)
        tTimer = FRAMES_ROAR_ENDS + 1;
}

// Script use: setvar VAR_0x8005, <species>; special ShowRegiTrueForm; waitstate
// In a place without a gem of its own also: setvar VAR_0x8004, <local id of whoever stands in its place>
// It stays until the battle begins
void ShowRegiTrueForm(void)
{
    const struct StonePlace *place = GetCurrentStonePlace();
    u32 i, spriteId, taskId, objectId;
    struct SpriteSheet sheet = {NULL, TRUE_FORM_SIZE, TAG_TRUE_FORM};
    struct SpritePalette palette = {NULL, TAG_TRUE_FORM};

    for (i = 0; i < ARRAY_COUNT(sTrueForms); i++)
    {
        if (sTrueForms[i].species == gSpecialVar_0x8005)
            break;
    }
    if (i == ARRAY_COUNT(sTrueForms))
    {
        ScriptContext_Enable();
        return;
    }
    // Where there's no gem around, the script says who it is
    objectId = GetObjectEventIdByLocalId(place != NULL ? place->localId : gSpecialVar_0x8004);
    if (objectId >= OBJECT_EVENTS_COUNT)
    {
        ScriptContext_Enable();
        return;
    }

    UnpackStripPicture(sTrueForms[i].pictures, 0, sTrueFormBuffer);
    sheet.data = sTrueFormBuffer;
    palette.data = GetMonSpritePalFromSpecies(sTrueForms[i].species, FALSE, FALSE);
    LoadSpriteSheet(&sheet);
    LoadSpritePalette(&palette);
    spriteId = CreateSprite(&sSpriteTemplate_TrueForm, 0, 0, 0xF0);
    if (spriteId == MAX_SPRITES)
    {
        FreeSpriteTilesByTag(TAG_TRUE_FORM);
        FreeSpritePaletteByTag(TAG_TRUE_FORM);
        ScriptContext_Enable();
        return;
    }
    // It stands where the small one stood, on the same ground
    gSprites[spriteId].x = gSprites[gObjectEvents[objectId].spriteId].x;
    gSprites[spriteId].y = gSprites[gObjectEvents[objectId].spriteId].y - gSprites[gObjectEvents[objectId].spriteId].centerToCornerVecY - 32;
    gSprites[spriteId].coordOffsetEnabled = TRUE;
    gSprites[spriteId].invisible = TRUE;
    sTrueFormGlowX = sTrueForms[i].gemX;
    sTrueFormGlowY = sTrueForms[i].gemY;
    gObjectEvents[objectId].invisible = TRUE;

    SetCameraPanningCallback(NULL);
    taskId = CreateTask(Task_ShowTrueForm, 78);
    gTasks[taskId].tSpriteId = spriteId;
    gTasks[taskId].tForm = i;
    gTasks[taskId].tFromAltar = (sTrueForms[i].species == SPECIES_REGISOUL && place != NULL);
    sOpenWorldDarkness = 0;
    sIsWorldFlipped = FALSE;
    sOpenWorldColors = NULL;
    if (!IsRoomDark(place) && (sOpenWorldColors = Alloc(PLTT_SIZE)) != NULL)
        CpuCopy32(gPlttBufferFaded, sOpenWorldColors, PLTT_SIZE);
    if (place != NULL && place->stone == STONE_GLOW_MIND)
        OpenEye(place, spriteId);
}

#undef tTimer
#undef tPart
#undef tStep
#undef tSpriteId
#undef tFrame
#undef tForm
#undef tPan
#undef tFromAltar

#define tTimer data[0]

static void Task_RegiRoars(u8 taskId)
{
    s16 *data = gTasks[taskId].data;

    SetCameraPanning(0, tTimer >= 96 ? 0 : ((tTimer / 2) % 2 ? 1 : -1) * (tTimer < 66 ? 2 : 1));
    if (++tTimer > 96)
    {
        InstallCameraPanAheadCallback();
        DestroyTask(taskId);
    }
}

// Script use: setvar VAR_0x8004, <species>; special RegiRoars; and waitmoncry
void RegiRoars(void)
{
    PlayRegiRoar(gSpecialVar_0x8004);
    SetCameraPanningCallback(NULL);
    CreateTask(Task_RegiRoars, 80);
}

#undef tTimer

// REGISPACE's gem shoots off and spirals around the room, faster and faster, until it stops dead where it began
#define SWIRL_GROWS 90
#define SWIRL_SHRINKS 200
#define SWIRL_STOPS 280
#define SWIRL_ENDS 296
#define SWIRL_WIDTH 92
#define SWIRL_HEIGHT 48
#define NUM_SWIRL_TRAILS 7

#define tTimer  data[0]
#define tObject data[1]
#define tLap    data[2]
#define tTrail  data[3] // and the ones after it

static bool32 IsSpaceGem(const struct ObjectEvent *object)
{
    return object->graphicsId == OBJ_EVENT_GFX_VAR_0 && VarGet(VAR_OBJ_GFX_ID_0) == OBJ_EVENT_GFX_SPACE_GEM;
}

static u32 GetSwirlAngle(s32 time)
{
    return 192 + time * 2 + time * time / 64;
}

static void GetSwirlPosition(s32 time, s32 *x, s32 *y)
{
    s32 angle, size;

    time = max(0, min(time, SWIRL_STOPS));
    angle = GetSwirlAngle(time) & 0xFF;
    if (time < SWIRL_GROWS)
        size = time * 256 / SWIRL_GROWS;
    else if (time < SWIRL_SHRINKS)
        size = 256;
    else
        size = (SWIRL_STOPS - time) * 256 / (SWIRL_STOPS - SWIRL_SHRINKS);
    *x = Cos(angle, SWIRL_WIDTH) * size / 256;
    *y = (Sin(angle, SWIRL_HEIGHT) + 14) * size / 256;
}

// The faster it is, the closer together they follow it
static s32 GetTrailTime(s32 time, u32 trail)
{
    return time - (s32)(trail + 1) * (time < SWIRL_GROWS ? 2 : 1);
}

static void Task_SwirlSpaceGem(u8 taskId)
{
    s16 *data = gTasks[taskId].data;
    struct ObjectEvent *object = &gObjectEvents[tObject];
    struct Sprite *gem = &gSprites[object->spriteId];
    s32 x, y, i;

    GetSwirlPosition(tTimer, &x, &y);
    gem->x2 = x;
    gem->y2 = y;
    gem->subpriority = y > 24 ? 0 : 0xF0; // in front of you, and behind you
    for (i = 0; i < NUM_SWIRL_TRAILS; i++)
    {
        struct Sprite *trail = &gSprites[(&tTrail)[i]];

        if ((&tTrail)[i] == MAX_SPRITES)
            continue;
        GetSwirlPosition(GetTrailTime(tTimer, i), &x, &y);
        trail->x = gem->x + x;
        trail->y = gem->y + y;
        trail->subpriority = y > 24 ? 1 : 0xF1;
        // The end of the trail is only half there
        trail->invisible = tTimer < 4 || GetTrailTime(tTimer, i) >= SWIRL_STOPS || (i > 2 && (tTimer + i) % 2);
    }
    if (tTimer < SWIRL_STOPS && GetSwirlAngle(tTimer) / 256 != tLap)
    {
        tLap = GetSwirlAngle(tTimer) / 256;
        PlaySE(tTimer < SWIRL_SHRINKS ? SE_M_RAZOR_WIND : SE_M_RAZOR_WIND2);
    }
    if (tTimer == SWIRL_STOPS)
        PlaySE(SE_M_ICY_WIND);
    if (tTimer >= SWIRL_STOPS)
        SetCameraPanning(0, tTimer < SWIRL_ENDS ? ((tTimer / 2) % 2 ? 2 : -2) : 0);
    if (++tTimer <= SWIRL_ENDS)
        return;

    for (i = 0; i < NUM_SWIRL_TRAILS; i++)
    {
        if ((&tTrail)[i] != MAX_SPRITES)
            DestroySprite(&gSprites[(&tTrail)[i]]);
    }
    object->fixedPriority = FALSE;
    InstallCameraPanAheadCallback();
    ScriptContext_Enable();
    DestroyTask(taskId);
}

// Script use: special SwirlSpaceGem; waitstate
void SwirlSpaceGem(void)
{
    u32 i, objectId = GetObjectEventIdByLocalId(LOCALID_ANCIENT_TOMB_REGISPACE);
    u32 taskId;
    const struct Sprite *gem;

    if (objectId >= OBJECT_EVENTS_COUNT)
    {
        ScriptContext_Enable();
        return;
    }
    gem = &gSprites[gObjectEvents[objectId].spriteId];
    gObjectEvents[objectId].fixedPriority = TRUE;
    SetCameraPanningCallback(NULL);
    taskId = CreateTask(Task_SwirlSpaceGem, 78);
    gTasks[taskId].tObject = objectId;
    for (i = 0; i < NUM_SWIRL_TRAILS; i++)
    {
        // They borrow the picture of the gem
        u32 spriteId = CreateSprite(&gDummySpriteTemplate, 0, 0, 0xF1);

        (&gTasks[taskId].tTrail)[i] = spriteId;
        if (spriteId == MAX_SPRITES)
            continue;
        gSprites[spriteId].oam = gem->oam;
        gSprites[spriteId].oam.objMode = ST_OAM_OBJ_BLEND;
        gSprites[spriteId].usingSheet = TRUE;
        gSprites[spriteId].centerToCornerVecX = gem->centerToCornerVecX;
        gSprites[spriteId].centerToCornerVecY = gem->centerToCornerVecY;
        gSprites[spriteId].coordOffsetEnabled = TRUE;
        gSprites[spriteId].invisible = TRUE;
    }
}

#undef tTimer
#undef tObject
#undef tLap
#undef tTrail
