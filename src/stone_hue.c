#include "global.h"
#include "decompress.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "field_camera.h"
#include "fieldmap.h"
#include "overworld.h"
#include "palette.h"
#include "post_game.h"
#include "script.h"
#include "sprite.h"
#include "sound.h"
#include "stone_hue.h"
#include "task.h"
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
};

static const struct StonePlace sStonePlaces[] =
{
    {MAP_GRANITE_CAVE_STEVENS_ROOM, VAR_UNUSED_0x408B, STONE_GLOW_POWER, LOCALID_GRANITE_CAVE_REGIPOWER, HUE_STRENGTH_MAX, .pileLocalId = LOCALID_GRANITE_CAVE_PILE, .pileX = 9, .pileY = 7},
    {MAP_DESERT_RUINS,              VAR_UNUSED_0x40B8, STONE_GLOW_TIME,  LOCALID_DESERT_RUINS_REGITIME, HUE_STRENGTH_MAX},
    {MAP_ANCIENT_TOMB,              VAR_UNUSED_0x4091, STONE_GLOW_SPACE, LOCALID_ANCIENT_TOMB_REGISPACE, HUE_STRENGTH_MAX},
    {MAP_SHOAL_CAVE_LOW_TIDE_ICE_ROOM, VAR_MIND_STONE_STATE, STONE_GLOW_MIND, LOCALID_SHOAL_CAVE_REGIMIND, HUE_STRENGTH_MAX},
    {MAP_SEAFLOOR_CAVERN_ENTRANCE, VAR_SEAFLOOR_CAVERN_STATE, STONE_GLOW_REALITY, LOCALID_NONE, 2},
    {MAP_SEAFLOOR_CAVERN_ROOM1, VAR_SEAFLOOR_CAVERN_STATE, STONE_GLOW_REALITY, LOCALID_NONE, 4},
    {MAP_SEAFLOOR_CAVERN_ROOM2, VAR_SEAFLOOR_CAVERN_STATE, STONE_GLOW_REALITY, LOCALID_NONE, 5},
    {MAP_SEAFLOOR_CAVERN_ROOM4, VAR_SEAFLOOR_CAVERN_STATE, STONE_GLOW_REALITY, LOCALID_NONE, 5},
    {MAP_SEAFLOOR_CAVERN_ROOM5, VAR_SEAFLOOR_CAVERN_STATE, STONE_GLOW_REALITY, LOCALID_NONE, 5},
    {MAP_SEAFLOOR_CAVERN_ROOM6, VAR_SEAFLOOR_CAVERN_STATE, STONE_GLOW_REALITY, LOCALID_NONE, 6},
    {MAP_SEAFLOOR_CAVERN_ROOM7, VAR_SEAFLOOR_CAVERN_STATE, STONE_GLOW_REALITY, LOCALID_NONE, 6},
    {MAP_SEAFLOOR_CAVERN_ROOM3, VAR_SEAFLOOR_CAVERN_STATE, STONE_GLOW_REALITY, LOCALID_NONE, 8},
    {MAP_SEAFLOOR_CAVERN_ROOM8, VAR_SEAFLOOR_CAVERN_STATE, STONE_GLOW_REALITY, LOCALID_NONE, 10},
    {MAP_SEAFLOOR_CAVERN_ROOM9, VAR_SEAFLOOR_CAVERN_STATE, STONE_GLOW_REALITY, LOCALID_SEAFLOOR_CAVERN_HAND, HUE_STRENGTH_MAX},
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

// Called right after map or battle background palettes were loaded
void TintPalettesWithStoneHue(u16 offset, u32 count, bool32 skipFaded)
{
    u32 i;
    const struct StonePlace *place = GetCurrentStonePlace();

    if (!IsStonePlaceLit(place))
        return;
    if (!gMain.inBattle && LightRoomFromPile(place, offset, count, skipFaded))
        return;

    for (i = offset; i < offset + count; i++)
    {
        gPlttBufferUnfaded[i] = GetHuedColor(gPlttBufferUnfaded[i], sStoneColors[place->stone], GetStoneStrength(place));
        if (!skipFaded)
            gPlttBufferFaded[i] = GetHuedColor(gPlttBufferFaded[i], sStoneColors[place->stone], GetStoneStrength(place));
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

    sprite->x = gSprites[object->spriteId].x + sprite->sCornerX;
    sprite->y = gSprites[object->spriteId].y + sprite->sCornerY;
    // The stone face lies at the bottom of its big picture
    if (object->graphicsId == OBJ_EVENT_GFX_SOUL_HEAD)
        sprite->y += 18;
    // and so does the pile, until it gets up
    if (object->graphicsId == OBJ_EVENT_GFX_POWER_PILE)
        sprite->y += (16 - sRegiAwake) * 3 / 2;
    // REGIREAL's stone is in the palm of its hand, so there's nothing to see until the hand is out of the water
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
    else if (++gTasks[taskId].data[0] % 8 == 0 && !IsStoneGlowOnScreen())
        CreateStoneGlow(place->stone, GetGuardianLocalId(place));
}

// Called once the map's object events have been put in place
void TryCreateStoneGlow(void)
{
    const struct StonePlace *place = GetCurrentStonePlace();

    if (!IsStonePlaceLit(place) || place->localId == LOCALID_NONE)
        return;

    CreateStoneGlow(place->stone, GetGuardianLocalId(place));
    if (!FuncIsActiveTask(Task_WaitForStoneGlow))
        CreateTask(Task_WaitForStoneGlow, 80);
    if (place->pileLocalId && !FuncIsActiveTask(Task_LightFromPile))
        CreateTask(Task_LightFromPile, 79);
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
        u16 color = GetHuedColor(tileset->palettes[i / 16][i % 16], sStoneColors[place->stone], strength);

        if (place->pileLocalId && i % 16 != 0) // brighter the closer it is
            color = ScaleColor(color, 32 + (sRoomLightAwake[min(NUM_DISTANCES - 1, i / 16 + (i % 16 - 1) / NUM_CAVE_COLORS)] - 32) * (s32)strength / place->strength);

        gPlttBufferUnfaded[i] = gPlttBufferFaded[i] = color;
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

static u32 MixLight(u32 asleep, u32 awake)
{
    return asleep + ((s32)awake - (s32)asleep) * (s32)GetRegiAwake() / 16;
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
static void LightPeopleFromPile(const struct StonePlace *place, bool32 all)
{
    u32 i, j;
    u8 distances[16];

    memset(distances, 0xFF, sizeof(distances));
    for (i = 0; i < OBJECT_EVENTS_COUNT; i++)
    {
        const struct ObjectEvent *object = &gObjectEvents[i];
        u32 slot;

        if (!object->active || object->localId == place->pileLocalId || object->localId == place->localId)
            continue;
        slot = gSprites[object->spriteId].oam.paletteNum;
        distances[slot] = min(distances[slot], GetDistanceFromPile(place, object));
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
        if (!all && sLitPalettes[i].tag == tag && sLitPalettes[i].light == light && sLitPalettes[i].awake == GetRegiAwake() && sLitPalettes[i].check == GetPaletteCheck(offset))
            continue;
        colors = GetObjectEventPaletteColors(tag);
        if (colors == NULL)
            continue;

        strength = MixLight(max(5, 14 - (s32)light), 4);
        light = MixLight(sPeopleLightAsleep[light], 32);
        for (j = 1; j < 16; j++)
            gPlttBufferUnfaded[offset + j] = ScaleColor(GetHuedColor(colors[j], sStoneColors[place->stone], strength), light);
        if (!gPaletteFade.active)
            CpuCopy16(&gPlttBufferUnfaded[offset + 1], &gPlttBufferFaded[offset + 1], 15 * sizeof(u16));
        sLitPalettes[i].tag = tag;
        sLitPalettes[i].light = distances[i];
        sLitPalettes[i].awake = GetRegiAwake();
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
            PlayCry_Script(gSpecialVar_0x8005, CRY_MODE_ROAR_1);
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
