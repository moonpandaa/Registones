#include "global.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "field_camera.h"
#include "fieldmap.h"
#include "global.fieldmap.h"
#include "gpu_regs.h"
#include "mt_vor_scenes.h"
#include "overworld.h"
#include "palette.h"
#include "random.h"
#include "scanline_effect.h"
#include "script.h"
#include "sprite.h"
#include "task.h"
#include "trig.h"
#include "util.h"
#include "constants/field_specials.h"
#include "constants/flags.h"
#include "constants/map_event_ids.h"
#include "constants/rgb.h"

// Registones: the places on MT. VOR that are one big painting.
// The still water, where you wake up after paying for the SOUL STONE, is painted on BG3 alone. Every line below
// the horizon slides sideways by its own amount, so the painting moves like water does.
// The end of the path is where HE comes out of the eclipse, and where the last battle is fought.

#define TAG_STILL_WATER 0x7E30

#define STILL_WATER_HORIZON 88 // in the painting, in pixels from the top
#define NUM_STILL_WATER_LIGHTS 12
#define RING_INTERVAL 44

#define ECLIPSE_CENTER_Y 48 // in the painting
#define NUM_PATH_END_LIGHTS 8
#define FIRST_STONE_COLOR 10 // in HIS palette, in the order of STONE_GLOW_*

extern const u16 gObjectEventPal_Thanatos[];

static EWRAM_DATA u8 sEclipseLight = 0;

#include "data/mt_vor_morning.h"

static const u32 sRing_Gfx[] = INCGFX_U32("graphics/registones/still_water/ring.png", ".4bpp", "-mwidth 8 -mheight 4");
static const u32 sLight_Gfx[] = INCGFX_U32("graphics/registones/still_water/light.png", ".4bpp");
static const u16 sStillWater_Pal[] = INCGFX_U16("graphics/registones/still_water/ring.png", ".gbapal");

static const struct ScanlineEffectParams sStillWaterWaveParams =
{
    &REG_BG3HOFS,
    ((DMA_ENABLE | DMA_START_HBLANK | DMA_REPEAT | DMA_DEST_RELOAD) << 16) | 1,
    1,
    0,
};

static const struct OamData sOamData_Ring =
{
    .objMode = ST_OAM_OBJ_BLEND,
    .shape = SPRITE_SHAPE(64x32),
    .size = SPRITE_SIZE(64x32),
    .priority = 3,
};

static const struct OamData sOamData_Light =
{
    .shape = SPRITE_SHAPE(8x8),
    .size = SPRITE_SIZE(8x8),
    .priority = 2,
};

static const struct SpriteFrameImage sPicTable_Ring[] =
{
    overworld_frame(sRing_Gfx, 8, 4, 0),
    overworld_frame(sRing_Gfx, 8, 4, 1),
    overworld_frame(sRing_Gfx, 8, 4, 2),
    overworld_frame(sRing_Gfx, 8, 4, 3),
    overworld_frame(sRing_Gfx, 8, 4, 4),
    overworld_frame(sRing_Gfx, 8, 4, 5),
};

static const struct SpriteFrameImage sPicTable_Light[] =
{
    overworld_frame(sLight_Gfx, 1, 1, 0),
    overworld_frame(sLight_Gfx, 1, 1, 1),
    overworld_frame(sLight_Gfx, 1, 1, 2),
    overworld_frame(sLight_Gfx, 1, 1, 3),
};

static const union AnimCmd sAnim_Ring[] =
{
    ANIMCMD_FRAME(0, 10),
    ANIMCMD_FRAME(1, 11),
    ANIMCMD_FRAME(2, 12),
    ANIMCMD_FRAME(3, 13),
    ANIMCMD_FRAME(4, 14),
    ANIMCMD_FRAME(5, 15),
    ANIMCMD_END,
};

static const union AnimCmd *const sAnims_Ring[] = { sAnim_Ring };

static const union AnimCmd sAnim_Light[] =
{
    ANIMCMD_FRAME(3, 14),
    ANIMCMD_FRAME(2, 14),
    ANIMCMD_FRAME(1, 18),
    ANIMCMD_FRAME(0, 24),
    ANIMCMD_FRAME(1, 16),
    ANIMCMD_FRAME(0, 24),
    ANIMCMD_FRAME(1, 18),
    ANIMCMD_FRAME(2, 14),
    ANIMCMD_FRAME(3, 14),
    ANIMCMD_END,
};

static const union AnimCmd *const sAnims_Light[] = { sAnim_Light };

static void SpriteCB_Ring(struct Sprite *sprite)
{
    if (sprite->animEnded)
        DestroySprite(sprite);
}

#define sWait  data[0]
#define sRise  data[1]
#define sSway  data[2]

// Rises out of the water, sways a little, goes out, and starts again somewhere else
static void SpriteCB_Light(struct Sprite *sprite)
{
    if (sprite->sWait != 0)
    {
        if (--sprite->sWait != 0)
            return;
        sprite->x = Random() % DISPLAY_WIDTH;
        sprite->y = 40 + Random() % 110;
        sprite->sRise = 0;
        sprite->sSway = Random() & 0xFF;
        sprite->invisible = FALSE;
        StartSpriteAnim(sprite, 0);
    }

    sprite->sRise++;
    sprite->sSway++;
    sprite->y2 = -(sprite->sRise / 5);
    sprite->x2 = Sin(sprite->sSway & 0xFF, 5);
    if (sprite->animEnded)
    {
        sprite->invisible = TRUE;
        sprite->sWait = 10 + Random() % 60;
    }
}

#undef sWait
#undef sRise
#undef sSway

static const struct SpriteTemplate sSpriteTemplate_Ring =
{
    .tileTag = TAG_NONE,
    .paletteTag = TAG_STILL_WATER,
    .oam = &sOamData_Ring,
    .anims = sAnims_Ring,
    .images = sPicTable_Ring,
    .callback = SpriteCB_Ring,
};

static const struct SpriteTemplate sSpriteTemplate_Light =
{
    .tileTag = TAG_NONE,
    .paletteTag = TAG_STILL_WATER,
    .oam = &sOamData_Light,
    .anims = sAnims_Light,
    .images = sPicTable_Light,
    .callback = SpriteCB_Light,
};

static void CreateRingAroundFeet(const struct ObjectEvent *object)
{
    struct Sprite *person = &gSprites[object->spriteId];
    u32 spriteId = CreateSprite(&sSpriteTemplate_Ring, person->x, person->y + 14, 0xFE);

    if (spriteId != MAX_SPRITES)
        gSprites[spriteId].coordOffsetEnabled = TRUE;
}

#define tState data[0]
#define tTime  data[1]

static void Task_StillWater(u8 taskId)
{
    s16 *data = gTasks[taskId].data;
    const struct ObjectEvent *player = &gObjectEvents[gPlayerAvatar.objectEventId];
    const struct Sprite *sprite = &gSprites[player->spriteId];
    u16 *buffer = gScanlineEffectRegBuffers[gScanlineEffect.srcBuffer];
    s32 i, horizon;
    u32 angle = 0;
    s16 scrollX, scrollY;

    // The map is still being put together
    if (!player->active || !player->isPlayer)
        return;

    if (tState == 0)
    {
        struct SpritePalette palette = {sStillWater_Pal, TAG_STILL_WATER};

        LoadSpritePalette(&palette);
        for (i = 0; i < NUM_STILL_WATER_LIGHTS; i++)
        {
            u32 spriteId = CreateSprite(&sSpriteTemplate_Light, 0, 0, 1);

            if (spriteId == MAX_SPRITES)
                break;
            gSprites[spriteId].invisible = TRUE;
            gSprites[spriteId].data[0] = 1 + i * 13;
        }
        tState++;
    }

    // Where the horizon is on the screen right now. The player doesn't walk in here, only the camera does
    horizon = sprite->y + sprite->centerToCornerVecY + gSpriteCoordOffsetY + 16
            - ((player->currentCoords.y - MAP_OFFSET) * 16 - STILL_WATER_HORIZON);
    GetCameraOffsetWithPan(&scrollX, &scrollY);

    for (i = 0; i < DISPLAY_HEIGHT; i++)
    {
        s32 depth = i - horizon;

        if (depth < 2)
        {
            buffer[i] = scrollX;
            continue;
        }
        // Short, tight waves far away. Long, wide ones at your feet
        angle += 58 - min(depth, 96) / 3;
        buffer[i] = scrollX
                  + ((gSineTable[(angle + tTime * 2) & 0xFF] * (7 + depth / 5)) >> 11)
                  + ((gSineTable[(depth * 5 - tTime) & 0xFF] * (2 + depth / 12)) >> 11);
    }

    if (++tTime % RING_INTERVAL == 0)
    {
        CreateRingAroundFeet(player);
    }
    else if (tTime % RING_INTERVAL == RING_INTERVAL / 2)
    {
        u32 james = GetObjectEventIdByLocalId(LOCALID_STILL_WATER_JAMES);

        if (james < OBJECT_EVENTS_COUNT && gObjectEvents[james].active)
            CreateRingAroundFeet(&gObjectEvents[james]);
    }
}

#undef tState
#undef tTime

// Script use, in ON_RESUME: the water starts to move
void StartStillWater(void)
{
    ScanlineEffect_SetParams(sStillWaterWaveParams);
    CreateTask(Task_StillWater, 90);
}

#define tTimer data[0]

#define FLASH_BEAT 28
#define NUM_FLASHES 2

static void Task_FlashEclipse(u8 taskId)
{
    s16 *data = gTasks[taskId].data;
    s32 beat = tTimer % FLASH_BEAT;
    s32 wave = (beat < FLASH_BEAT / 2) ? beat : FLASH_BEAT - beat;

    if (tTimer++ < FLASH_BEAT * NUM_FLASHES)
    {
        BlendPalettes(PALETTES_MAP, wave * 10 / (FLASH_BEAT / 2), RGB(19, 5, 31));
        return;
    }

    BlendPalettes(PALETTES_MAP, 0, RGB(19, 5, 31));
    ScriptContext_Enable();
    DestroyTask(taskId);
}

#undef tTimer

// Script use, with waitstate: something purple happens to the light, twice
void FlashEclipse(void)
{
    CreateTask(Task_FlashEclipse, 80);
}

// ---------------------------------------------------------------- the end of the path

static void WriteEclipsePalettes(u32 from, u32 to, s32 step, bool32 hidden);

static void Task_PathEndLights(u8 taskId)
{
    u32 i;
    struct SpritePalette palette = {sStillWater_Pal, TAG_STILL_WATER};

    if (!gObjectEvents[gPlayerAvatar.objectEventId].active)
        return;

    // HE is waiting, so the light is still the light he came with. The screen is black right now, and fades in to this
    if (VarGet(VAR_MT_VOR_STATE) == 6)
    {
        sEclipseLight = ECLIPSE_LIGHT_PORTAL;
        WriteEclipsePalettes(sEclipseLight, sEclipseLight, 16, TRUE);
    }

    LoadSpritePalette(&palette);
    for (i = 0; i < NUM_PATH_END_LIGHTS; i++)
    {
        u32 spriteId = CreateSprite(&sSpriteTemplate_Light, 0, 0, 1);

        if (spriteId == MAX_SPRITES)
            break;
        gSprites[spriteId].invisible = TRUE;
        gSprites[spriteId].data[0] = 1 + i * 19;
    }
    DestroyTask(taskId);
}

// Script use, in ON_RESUME: the map was just painted, so the light starts out the way it always is
void StartPathEnd(void)
{
    sEclipseLight = ECLIPSE_LIGHT_ORANGE;
    CreateTask(Task_PathEndLights, 90);
}

// The painting's own colours, or those colours in the light of the open eclipse
static u16 GetEclipseColor(u16 color, u32 light)
{
    s32 r = GET_R(color), g = GET_G(color), b = GET_B(color);
    s32 bright = (r * 5 + g * 9 + b * 2) / 16;

    if (light != ECLIPSE_LIGHT_PORTAL)
        return color;

    r = (r * 7 + (bright * 24 / 31) * 9) / 16;
    g = (g * 7 + (bright * 10 / 31) * 9) / 16;
    b = (b * 7 + min(31, bright * 38 / 31 + 3) * 9) / 16;
    return RGB2(min(r, 31), min(g, 31), min(b, 31));
}

static void WriteEclipsePalettes(u32 from, u32 to, s32 step, bool32 hidden)
{
    u32 i;
    const struct MapLayout *layout = gMapHeader.mapLayout;

    for (i = 1; i < NUM_PALS_TOTAL * 16; i++)
    {
        const struct Tileset *tileset = (i / 16 < NUM_PALS_IN_PRIMARY) ? layout->primaryTileset : layout->secondaryTileset;
        u16 color = tileset->palettes[i / 16][i % 16];
        u16 a = (from == ECLIPSE_LIGHT_MORNING) ? sMorningPalettes[i / 16][i % 16] : GetEclipseColor(color, from);
        u16 b = (to == ECLIPSE_LIGHT_MORNING) ? sMorningPalettes[i / 16][i % 16] : GetEclipseColor(color, to);
        s32 red = GET_R(a) + (GET_R(b) - GET_R(a)) * step / 16;
        s32 green = GET_G(a) + (GET_G(b) - GET_G(a)) * step / 16;
        s32 blue = GET_B(a) + (GET_B(b) - GET_B(a)) * step / 16;

        gPlttBufferUnfaded[i] = RGB2(red, green, blue);
        // Behind a white or black screen nobody sees it happen
        if (!hidden)
            gPlttBufferFaded[i] = gPlttBufferUnfaded[i];
    }
}

#define tTimer data[0]
#define tTo    data[1]

static void Task_ChangeEclipseLight(u8 taskId)
{
    s16 *data = gTasks[taskId].data;

    if (++tTimer % 4 != 0)
        return;

    WriteEclipsePalettes(sEclipseLight, tTo, tTimer / 4, FALSE);
    if (tTimer / 4 == 16)
    {
        sEclipseLight = tTo;
        ScriptContext_Enable();
        DestroyTask(taskId);
    }
}

// Script use: setvar VAR_0x8004, ECLIPSE_LIGHT_*; setvar VAR_0x8005, FALSE; special ChangeEclipseLight; waitstate
// With VAR_0x8005 = TRUE it happens at once, while the screen is faded out, and there is nothing to wait for
void ChangeEclipseLight(void)
{
    u32 taskId;

    if (gSpecialVar_0x8005)
    {
        WriteEclipsePalettes(sEclipseLight, gSpecialVar_0x8004, 16, TRUE);
        sEclipseLight = gSpecialVar_0x8004;
        return;
    }

    taskId = CreateTask(Task_ChangeEclipseLight, 80);
    gTasks[taskId].tTo = gSpecialVar_0x8004;
}

#undef tTimer
#undef tTo

// Script use: setvar VAR_0x8004, <direction>; special TurnPortal. South opens it, north closes it.
// It keeps turning while a script has everybody else standing still
void TurnPortal(void)
{
    u32 objectId = GetObjectEventIdByLocalId(LOCALID_PATH_END_PORTAL);

    if (objectId < OBJECT_EVENTS_COUNT)
    {
        struct Sprite *sprite = &gSprites[gObjectEvents[objectId].spriteId];

        // Already standing still, so that nothing pauses it later
        FreezeObjectEvent(&gObjectEvents[objectId]);
        StartSpriteAnim(sprite, (gSpecialVar_0x8004 == DIR_NORTH) ? ANIM_STD_FACE_NORTH : ANIM_STD_FACE_SOUTH);
        // Nobody else may touch it, or it would be paused again at once
        sprite->animPaused = FALSE;
        sprite->callback = SpriteCallbackDummy;
        sprite->subpriority = 0xF0;
        gObjectEvents[objectId].noShadow = TRUE;
    }
}

#define tTimer    data[0]
#define tBack     data[1]
#define tMatrix   data[2]
#define tObjectId data[3]

#define WALK_TIME 110 // from far away up to the edge of the eclipse
#define LEAP_TIME 16  // and out of it
#define FAR_SCALE 28  // out of 256
#define EDGE_SCALE 184
#define BODY_CENTER 11 // how far below the middle of his picture HE is

// HE is far away inside the eclipse, gets closer, and steps out onto the stone. Or all of that backwards
static void Task_HeSteps(u8 taskId)
{
    s16 *data = gTasks[taskId].data;
    struct ObjectEvent *object = &gObjectEvents[tObjectId];
    struct Sprite *sprite = &gSprites[object->spriteId];
    s32 time = tBack ? WALK_TIME + LEAP_TIME - tTimer : tTimer;
    // from the middle of his picture to the middle of the eclipse
    s32 rise = ECLIPSE_CENTER_Y - ((object->currentCoords.y - MAP_OFFSET) * 16 + 16 - 32);
    s32 scale, dark, y;

    if (time < WALK_TIME)
    {
        scale = FAR_SCALE + (EDGE_SCALE - FAR_SCALE) * time / WALK_TIME;
        dark = 15;
        y = rise - BODY_CENTER * scale / 256;
        // one heavy step after another
        y += (time / 14) & 1;
    }
    else
    {
        s32 leap = min(time - WALK_TIME, LEAP_TIME);

        scale = EDGE_SCALE + (256 - EDGE_SCALE) * leap / LEAP_TIME;
        dark = 15 - 15 * leap / LEAP_TIME;
        y = (rise - BODY_CENTER * EDGE_SCALE / 256) * (LEAP_TIME * LEAP_TIME - leap * leap) / (LEAP_TIME * LEAP_TIME);
    }

    sprite->oam.affineMode = ST_OAM_AFFINE_NORMAL;
    sprite->oam.matrixNum = tMatrix;
    sprite->affineAnimBeginning = FALSE;
    sprite->affineAnimPaused = TRUE;
    sprite->subspriteMode = SUBSPRITES_OFF;
    SetOamMatrix(tMatrix, 0x10000 / scale, 0, 0, 0x10000 / scale);
    sprite->y2 = y;
    object->invisible = FALSE;
    sprite->invisible = FALSE;
    BlendPalette(OBJ_PLTT_ID(sprite->oam.paletteNum), 16, dark, RGB(2, 0, 5));

    if (tTimer++ < WALK_TIME + LEAP_TIME)
        return;

    sprite->oam.affineMode = ST_OAM_AFFINE_OFF;
    sprite->oam.matrixNum = 0;
    sprite->subspriteMode = SUBSPRITES_IGNORE_PRIORITY;
    sprite->y2 = 0;
    FreeOamMatrix(tMatrix);
    if (tBack)
    {
        object->invisible = TRUE;
        sprite->invisible = TRUE;
    }
    ScriptContext_Enable();
    DestroyTask(taskId);
}

static void StartHisSteps(bool32 back)
{
    u32 objectId = GetObjectEventIdByLocalId(LOCALID_PATH_END_THANATOS);
    u32 matrix = AllocOamMatrix();
    u32 taskId;

    if (objectId >= OBJECT_EVENTS_COUNT || matrix == 0xFF)
    {
        ScriptContext_Enable();
        return;
    }

    taskId = CreateTask(Task_HeSteps, 80);
    gTasks[taskId].tBack = back;
    gTasks[taskId].tMatrix = matrix;
    gTasks[taskId].tObjectId = objectId;
    Task_HeSteps(taskId);
}

#undef tTimer
#undef tBack
#undef tMatrix
#undef tObjectId

// Script use, with waitstate
void HeStepsOut(void)
{
    StartHisSteps(FALSE);
}

// Script use, with waitstate
void HeStepsBack(void)
{
    StartHisSteps(TRUE);
}

static void SetStoneColor(u32 stone, bool32 lit)
{
    u32 objectId = GetObjectEventIdByLocalId(LOCALID_PATH_END_THANATOS);
    u32 offset;

    if (objectId >= OBJECT_EVENTS_COUNT)
        return;

    offset = OBJ_PLTT_ID(gSprites[gObjectEvents[objectId].spriteId].oam.paletteNum) + FIRST_STONE_COLOR + stone;
    gPlttBufferUnfaded[offset] = lit ? gObjectEventPal_Thanatos[FIRST_STONE_COLOR + stone] : RGB(3, 3, 5);
    gPlttBufferFaded[offset] = gPlttBufferUnfaded[offset];
}

// Script use, whenever HE has just appeared: which of the six holes in the gauntlet are full
void SetHisGauntlet(void)
{
    u32 i;

    for (i = STONE_GLOW_POWER; i <= STONE_GLOW_TIME; i++)
        SetStoneColor(i, FlagGet(FLAG_GAUNTLET_HAS_STONES) && !(i == STONE_GLOW_SOUL && FlagGet(FLAG_PAID_THE_STONE)));
}

// Script use: setvar VAR_0x8004, STONE_GLOW_*; setvar VAR_0x8005, <lit>; special SetHisGauntletStone
void SetHisGauntletStone(void)
{
    SetStoneColor(gSpecialVar_0x8004, gSpecialVar_0x8005);
}
