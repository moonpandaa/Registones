#include "global.h"
#include "battle_setup.h"
#include "decompress.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "experiment.h"
#include "field_camera.h"
#include "fieldmap.h"
#include "overworld.h"
#include "palette.h"
#include "script.h"
#include "sound.h"
#include "sprite.h"
#include "task.h"
#include "trig.h"
#include "constants/event_objects.h"
#include "constants/map_event_ids.h"
#include "constants/maps.h"
#include "constants/rgb.h"
#include "constants/songs.h"

// Registones: the big experiment in DR. RICHARDS's LAB. The scene itself is in data/scripts/experiment.inc

enum
{
    LAB_LIGHT_NORMAL,
    LAB_LIGHT_HUM, // the machine is running
    LAB_LIGHT_ALARM,
    LAB_LIGHT_OUT,
    LAB_LIGHT_EMERGENCY, // only the red lamps still work
};

#define VAR_LAB_LIGHT VAR_TEMP_A

#define FULL_LIGHT 32

#define NUM_LIGHTS 3
#define LIGHT_TRAIL 3 // small ones that follow a big one

#define TAG_METEOR_LIGHT 0x7E20 // one palette tag per colour

struct LabLight
{
    u8 low[3];
    u8 high[3];
    u8 beat; // frames
};

static const struct LabLight sLabLights[] =
{
    [LAB_LIGHT_NORMAL]    = {{32, 32, 32}, {32, 32, 32}, 32},
    [LAB_LIGHT_HUM]       = {{22, 24, 32}, {28, 28, 40}, 48},
    [LAB_LIGHT_ALARM]     = {{22, 12, 16}, {44, 16, 16}, 24},
    [LAB_LIGHT_OUT]       = {{4, 4, 8},    {4, 4, 8},    32},
    [LAB_LIGHT_EMERGENCY] = {{17, 9, 14},  {26, 11, 14}, 96},
};

static const u32 sMeteorLight_Gfx[] = INCGFX_U32("graphics/experiment/light.png", ".4bpp.smol", "-mwidth 4 -mheight 4");

static const u16 sMeteorLightPalettes[NUM_LIGHTS][16] =
{
    {0, RGB(2, 11, 5),  RGB(5, 20, 8),  RGB(14, 29, 14), RGB(25, 31, 24), RGB_WHITE},
    {0, RGB(12, 2, 2),  RGB(24, 7, 3),  RGB(31, 17, 7),  RGB(31, 28, 20), RGB_WHITE},
    {0, RGB(2, 6, 14),  RGB(4, 14, 25), RGB(12, 24, 31), RGB(24, 30, 31), RGB_WHITE},
};

static const struct OamData sOamData_MeteorLight =
{
    .shape = SPRITE_SHAPE(32x32),
    .size = SPRITE_SIZE(32x32),
    .priority = 1,
};

#define LIGHT_ANIM(frame) {ANIMCMD_FRAME((frame) * 16, 30), ANIMCMD_END}
static const union AnimCmd sAnim_Light0[] = {ANIMCMD_FRAME(0, 4), ANIMCMD_FRAME(16, 4), ANIMCMD_JUMP(0)};
static const union AnimCmd sAnim_Light1[] = LIGHT_ANIM(2);
static const union AnimCmd sAnim_Light2[] = LIGHT_ANIM(3);
static const union AnimCmd sAnim_Light3[] = LIGHT_ANIM(4);

static const union AnimCmd *const sAnims_MeteorLight[] = {sAnim_Light0, sAnim_Light1, sAnim_Light2, sAnim_Light3};

static void SpriteCB_MeteorLight(struct Sprite *sprite);

static const struct SpriteTemplate sSpriteTemplate_MeteorLight =
{
    .tileTag = TAG_METEOR_LIGHT,
    .paletteTag = TAG_METEOR_LIGHT,
    .oam = &sOamData_MeteorLight,
    .anims = sAnims_MeteorLight,
    .callback = SpriteCB_MeteorLight,
};

static bool32 IsInLab(void)
{
    return gSaveBlock1Ptr->location.mapGroup == MAP_GROUP(MAP_LITTLEROOT_TOWN_PROFESSOR_BIRCHS_LAB)
        && gSaveBlock1Ptr->location.mapNum == MAP_NUM(MAP_LITTLEROOT_TOWN_PROFESSOR_BIRCHS_LAB);
}

static u16 GetLitColor(u16 color, const u8 *light)
{
    return RGB2(min(31, GET_R(color) * light[0] / FULL_LIGHT), min(31, GET_G(color) * light[1] / FULL_LIGHT), min(31, GET_B(color) * light[2] / FULL_LIGHT));
}

// Called right after map palettes were loaded, so the lamps are still red after a battle
void TintPalettesWithLabLight(u16 offset, u32 count, bool32 skipFaded)
{
    u32 i;

    if (gMain.inBattle || !IsInLab() || VarGet(VAR_LAB_LIGHT) != LAB_LIGHT_EMERGENCY)
        return;

    for (i = offset; i < offset + count; i++)
    {
        gPlttBufferUnfaded[i] = GetLitColor(gPlttBufferUnfaded[i], sLabLights[LAB_LIGHT_EMERGENCY].low);
        if (!skipFaded)
            gPlttBufferFaded[i] = GetLitColor(gPlttBufferFaded[i], sLabLights[LAB_LIGHT_EMERGENCY].low);
    }
}

static void LightRoom(const u8 *light)
{
    u32 i;
    const struct MapLayout *layout = gMapHeader.mapLayout;
    u32 numPrimary = GetNumPalsInPrimary(layout);

    for (i = 0; i < NUM_PALS_TOTAL * 16; i++)
    {
        const struct Tileset *tileset = (i / 16 < numPrimary) ? layout->primaryTileset : layout->secondaryTileset;

        if (i == 0)
            continue;
        gPlttBufferUnfaded[i] = GetLitColor(tileset->palettes[i / 16][i % 16], light);
        gPlttBufferFaded[i] = gPlttBufferUnfaded[i];
    }
}

static struct Sprite *GetMeteorSprite(void)
{
    u32 objectId = GetObjectEventIdByLocalId(LOCALID_LAB_METEOR);

    if (objectId >= OBJECT_EVENTS_COUNT || !gObjectEvents[objectId].active)
        return NULL;
    return &gSprites[gObjectEvents[objectId].spriteId];
}

// The rock is the only thing that still shines
static void DarkenEverybody(bool32 dark)
{
    static const u8 sFaint[] = {7, 7, 12};
    u32 i, slot;
    u32 slots = 0;
    struct Sprite *meteor = GetMeteorSprite();

    for (i = 0; i < OBJECT_EVENTS_COUNT; i++)
    {
        if (gObjectEvents[i].active)
            slots |= 1 << gSprites[gObjectEvents[i].spriteId].oam.paletteNum;
    }
    if (meteor != NULL)
        slots &= ~(1 << meteor->oam.paletteNum);

    for (slot = 0; slot < 16; slot++)
    {
        if (!(slots & (1 << slot)))
            continue;
        for (i = OBJ_PLTT_ID(slot) + 1; i < OBJ_PLTT_ID(slot) + 16; i++)
            gPlttBufferFaded[i] = dark ? GetLitColor(gPlttBufferUnfaded[i], sFaint) : gPlttBufferUnfaded[i];
    }
}

#define tTimer data[0]
#define tRed   data[1] // where the light is now, in quarters
#define tDark  data[4]

static void Task_LabLight(u8 taskId)
{
    s16 *data = gTasks[taskId].data;
    u32 i, wave;
    u8 light[3];
    bool32 arrived = TRUE;
    u32 mode = VarGet(VAR_LAB_LIGHT);
    const struct LabLight *lamp;

    if (!IsInLab() || mode >= ARRAY_COUNT(sLabLights))
    {
        DestroyTask(taskId);
        return;
    }
    if (gPaletteFade.active || ++tTimer % 2)
        return;

    lamp = &sLabLights[mode];
    wave = tTimer % lamp->beat;
    wave = (wave < lamp->beat / 2) ? wave : lamp->beat - wave;
    for (i = 0; i < 3; i++)
    {
        s32 target = (lamp->low[i] + (lamp->high[i] - lamp->low[i]) * (s32)wave / (lamp->beat / 2)) * 4;
        s32 step = (mode == LAB_LIGHT_OUT) ? 24 : 6;

        if (data[1 + i] < target)
            data[1 + i] = min(target, data[1 + i] + step);
        else if (data[1 + i] > target)
            data[1 + i] = max(target, data[1 + i] - step);
        if (data[1 + i] != target)
            arrived = FALSE;
        light[i] = data[1 + i] / 4;
    }
    LightRoom(light);

    if (mode == LAB_LIGHT_OUT && !tDark)
    {
        tDark = TRUE;
        DarkenEverybody(TRUE);
    }
    else if (mode != LAB_LIGHT_OUT && tDark)
    {
        tDark = FALSE;
        DarkenEverybody(FALSE);
    }
    if (mode == LAB_LIGHT_NORMAL && arrived)
        DestroyTask(taskId);
}

// Script use: setvar VAR_0x8004, <light>; special SetLabLight. Also in OnResume, with the light it already has
void SetLabLight(void)
{
    u32 i, taskId;
    u32 before = VarGet(VAR_LAB_LIGHT);

    VarSet(VAR_LAB_LIGHT, gSpecialVar_0x8004);
    if (FuncIsActiveTask(Task_LabLight) || (before == LAB_LIGHT_NORMAL && gSpecialVar_0x8004 == LAB_LIGHT_NORMAL))
        return;

    taskId = CreateTask(Task_LabLight, 78);
    for (i = 0; i < 3; i++)
        gTasks[taskId].data[1 + i] = sLabLights[before].low[i] * 4;
}

#undef tTimer
#undef tRed
#undef tDark

#define tTimer data[0]

#define TIME_BURST  96 // the rock breaks
#define TIME_LEAVE  206 // the first light flies off
#define TIME_NEXT   40 // and then the others
#define TIME_FLIGHT 34
#define TIME_END    (TIME_LEAVE + 2 * TIME_NEXT + TIME_FLIGHT + 40)

#define TUBE_DISTANCE 64
#define TUBE_DEPTH    56

#define sTaskId data[0]
#define sColor  data[1]
#define sTrail  data[2]
#define sX      data[3]
#define sY      data[4]

static u32 GetLeaveTime(u32 color)
{
    return TIME_LEAVE + color * TIME_NEXT;
}

// Every place depends only on the time, so the small lights follow by looking a few frames back
static void GetMeteorLightPlace(u32 color, s32 time, s32 *x, s32 *y)
{
    s32 leave = GetLeaveTime(color);
    s32 t = min(time, leave) - TIME_BURST;
    s32 radius = min(28, 4 + t * 2 / 3);
    s32 angle = (color * 256 / NUM_LIGHTS + t * 5) & 0xFF;

    *x = Cos(angle, radius);
    *y = Sin(angle, radius * 3 / 4);
    if (time > leave)
    {
        s32 f = min(TIME_FLIGHT, time - leave);
        s32 goalX = ((s32)color - 1) * TUBE_DISTANCE;

        // up first, then down into the tube
        *x += (goalX - *x) * f / TIME_FLIGHT;
        *y += (TUBE_DEPTH - *y) * f / TIME_FLIGHT - Sin(f * 128 / TIME_FLIGHT, 26);
    }
}

static void SpriteCB_MeteorLight(struct Sprite *sprite)
{
    s32 x, y;
    s32 time = gTasks[sprite->sTaskId].tTimer - sprite->sTrail * 5;

    if (time < TIME_BURST)
    {
        sprite->invisible = TRUE;
        return;
    }
    GetMeteorLightPlace(sprite->sColor, time, &x, &y);
    sprite->x = sprite->sX + x;
    sprite->y = sprite->sY + y;
    sprite->invisible = sprite->sTrail && time >= (s32)GetLeaveTime(sprite->sColor) + TIME_FLIGHT;
}

static void CreateMeteorLights(u32 taskId, const struct Sprite *meteor)
{
    u32 i, j;
    static const struct CompressedSpriteSheet sheet = {sMeteorLight_Gfx, 5 * 16 * TILE_SIZE_4BPP, TAG_METEOR_LIGHT};

    LoadCompressedSpriteSheet(&sheet);
    for (i = 0; i < NUM_LIGHTS; i++)
    {
        struct SpritePalette palette = {sMeteorLightPalettes[i], TAG_METEOR_LIGHT + i};
        u32 slot = LoadSpritePalette(&palette);

        for (j = 0; j <= LIGHT_TRAIL; j++)
        {
            u32 spriteId = CreateSprite(&sSpriteTemplate_MeteorLight, meteor->x, meteor->y, j);
            struct Sprite *sprite = &gSprites[spriteId];

            if (spriteId == MAX_SPRITES)
                return;
            sprite->oam.paletteNum = slot;
            sprite->coordOffsetEnabled = TRUE;
            sprite->invisible = TRUE;
            sprite->sTaskId = taskId;
            sprite->sColor = i;
            sprite->sTrail = j;
            sprite->sX = meteor->x;
            sprite->sY = meteor->y;
            StartSpriteAnim(sprite, j);
        }
    }
}

static void Task_SplitMeteor(u8 taskId)
{
    s16 *data = gTasks[taskId].data;
    u32 i;
    struct Sprite *meteor = GetMeteorSprite();

    if (meteor == NULL)
    {
        ScriptContext_Enable();
        DestroyTask(taskId);
        return;
    }

    meteor->animPaused = FALSE;
    if (tTimer == 0)
    {
        StartSpriteAnim(meteor, LAB_METEOR_ANIM_HOT);
        CreateMeteorLights(taskId, meteor);
    }
    if (tTimer < TIME_BURST)
    {
        // It trembles, harder and harder
        s32 strength = 1 + tTimer / 32;

        if (tTimer % 24 == 0)
            PlaySE(SE_M_ROCK_THROW);
        meteor->x2 = (tTimer / 2) % 2 ? strength : -strength;
        if (tTimer == TIME_BURST - 10)
            StartSpriteAnim(meteor, LAB_METEOR_ANIM_WHITE);
    }
    else if (tTimer == TIME_BURST)
    {
        PlaySE(SE_M_EXPLOSION);
        gObjectEvents[GetObjectEventIdByLocalId(LOCALID_LAB_METEOR)].invisible = TRUE;
        meteor->x2 = 0;
    }

    if (tTimer >= TIME_BURST && tTimer < TIME_BURST + 24)
        BlendPalettes(PALETTES_MAP, (TIME_BURST + 24 - tTimer) / 2, RGB(27, 22, 31));

    for (i = 0; i < NUM_LIGHTS; i++)
    {
        s32 leave = GetLeaveTime(i);
        s32 landed = tTimer - leave - TIME_FLIGHT;

        if (tTimer == leave)
            PlaySE(SE_M_SWIFT);
        if (landed == 0)
            PlaySE(SE_M_DRAGON_RAGE);
        if (landed >= 0 && landed < 16)
            BlendPalettes(PALETTES_MAP, (16 - landed) / 2, sMeteorLightPalettes[i][3]);
    }

    if (++tTimer >= TIME_END)
    {
        // The lights stay where they are. The white flash of the warp takes them away
        ScriptContext_Enable();
        gTasks[taskId].func = TaskDummy;
    }
}

// Script use: special SplitMeteor; waitstate
void SplitMeteor(void)
{
    CreateTask(Task_SplitMeteor, 77);
}

#undef sTaskId
#undef sColor
#undef sTrail
#undef sX
#undef sY

#define FORM_TIME 96

// Three white shapes behind the broken glass, and then you can see what they are
static void Task_ShowStartersForm(u8 taskId)
{
    static const u8 sStarters[] = {LOCALID_LAB_CHESPIN, LOCALID_LAB_CHARCADET, LOCALID_LAB_PIPLUP};
    s16 *data = gTasks[taskId].data;
    u32 i;
    u32 white = (tTimer < FORM_TIME / 2) ? 16 : (FORM_TIME - tTimer) * 16 / (FORM_TIME / 2);

    if (gPaletteFade.active)
        return;

    for (i = 0; i < ARRAY_COUNT(sStarters); i++)
    {
        u32 objectId = GetObjectEventIdByLocalId(sStarters[i]);

        if (objectId < OBJECT_EVENTS_COUNT && gObjectEvents[objectId].active)
            BlendPalettes(1 << (16 + gSprites[gObjectEvents[objectId].spriteId].oam.paletteNum), white, sMeteorLightPalettes[i][4]);
    }

    if (++tTimer > FORM_TIME)
    {
        ScriptContext_Enable();
        DestroyTask(taskId);
    }
}

// Script use: special ShowStartersForm; waitstate
void ShowStartersForm(void)
{
    CreateTask(Task_ShowStartersForm, 77);
}

#undef tTimer
