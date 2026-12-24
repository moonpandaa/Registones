#include "global.h"
#include "decompress.h"
#include "main.h"
#include "palette.h"
#include "random.h"
#include "richards_arms.h"
#include "sound.h"
#include "sprite.h"
#include "task.h"
#include "trig.h"
#include "constants/rgb.h"
#include "constants/species.h"

// The start of a new game: DR. RICHARDS raises his arm, stretches it out of the picture and pulls MAGNEZONE in,
// and cars fly past the window of his lab.
// The pictures come from scripts/ending/bright_lab.py (project files)

#define TAG_HAND 0x7E20
#define TAG_CARS 0x7E21
#define TAG_FOREARM 0x7E22
#define TAG_RICHARDS 0x1006 // the palette of his own sprite

#define BODY_SIZE (64 * 64 / 2)
#define NUM_FOREARM_SPRITES 5

static const u32 sRichards_Gfx[] = INCGFX_U32("graphics/birch_speech/birch_arms.png", ".4bpp"); // whole, two steps of raising his arm, raised
static const u32 sHand_Gfx[] = INCGFX_U32("graphics/birch_speech/hand.png", ".4bpp");
static const u32 sForearm_Gfx[] = INCGFX_U32("graphics/birch_speech/forearm.png", ".4bpp");
static const u32 sCars_Gfx[] = INCGFX_U32("graphics/birch_speech/cars.png", ".4bpp");
static const u16 sCars_Pal[] = INCGFX_U16("graphics/birch_speech/cars.png", ".gbapal");

enum
{
    ARM_RESTS,
    ARM_RAISES,
    ARM_STRETCHES,
    ARM_HOLDS,
    ARM_PULLS,
    ARM_LOWERS,
};

#define ARM_RAISED 3 // the picture of him with the sleeve up
#define RAISE_TICKS 4 // for every picture
#define STRETCH_TICKS 26
#define TUG_TICKS 12 // MAGNEZONE is heavy
#define PULL_TICKS 38

// On the screen
#define HAND_X 114 // before it stretches
#define HAND_Y 55
#define SLEEVE_X 127 // the forearm goes this far into the sleeve
#define HELD_Y 66 // MAGNEZONE hangs from his hand by the bolt on its shoulder, and sinks to MAGNEZONE_Y when he lets go
#define STRETCH_LENGTH (MAGNEZONE_X + 32) // MAGNEZONE is just out of the picture

static const struct OamData sOamData_Hand =
{
    .shape = SPRITE_SHAPE(16x16),
    .size = SPRITE_SIZE(16x16),
    .priority = 0,
};

static const struct OamData sOamData_Forearm =
{
    .shape = SPRITE_SHAPE(32x16),
    .size = SPRITE_SIZE(32x16),
    .priority = 0,
};

static const struct SpriteTemplate sSpriteTemplate_Hand =
{
    .tileTag = TAG_HAND,
    .paletteTag = TAG_RICHARDS,
    .oam = &sOamData_Hand,
    .anims = gDummySpriteAnimTable,
    .callback = SpriteCallbackDummy,
};

static const struct SpriteTemplate sSpriteTemplate_Forearm =
{
    .tileTag = TAG_FOREARM,
    .paletteTag = TAG_RICHARDS,
    .oam = &sOamData_Forearm,
    .anims = gDummySpriteAnimTable,
    .callback = SpriteCallbackDummy,
};

#define tMove         data[0]
#define tTimer        data[1]
#define tShouldPull   data[2]
#define tRichardsId   data[3]
#define tMagnezoneId  data[4]
#define tHandId       data[5]
#define tForearmId(n) data[6 + (n)]

static void ShowRichards(u32 spriteId, u32 picture)
{
    RequestSpriteCopy((const u8 *)sRichards_Gfx + picture * BODY_SIZE, (u8 *)OBJ_VRAM0 + gSprites[spriteId].oam.tileNum * TILE_SIZE_4BPP, BODY_SIZE, FALSE, 0);
}

// Slow at both ends
static s32 Ease(s32 length, s32 time, s32 duration)
{
    return length * time / duration * time / duration * (3 * duration - 2 * time) / duration;
}

static void PlaceArm(u8 taskId, s32 length)
{
    s16 *data = gTasks[taskId].data;
    const struct Sprite *richards = &gSprites[tRichardsId];
    bool32 isHidden = richards->invisible || length < 0;
    s32 wrist = HAND_X - length + 2;
    s32 right = SLEEVE_X;
    u32 i;

    gSprites[tHandId].x = HAND_X - length;
    gSprites[tHandId].invisible = isHidden;
    gSprites[tHandId].oam.objMode = richards->oam.objMode;
    for (i = 0; i < NUM_FOREARM_SPRITES; i++)
    {
        struct Sprite *forearm = &gSprites[tForearmId(i)];

        forearm->invisible = isHidden || right <= wrist || right <= 0;
        forearm->x = max(right - 32, wrist) + 16;
        forearm->oam.objMode = richards->oam.objMode;
        right -= 32;
    }
}

static void Task_RichardsArm(u8 taskId)
{
    s16 *data = gTasks[taskId].data;
    struct Sprite *magnezone = &gSprites[tMagnezoneId];
    s32 length = -1; // no hand of its own

    switch (tMove)
    {
    case ARM_RESTS:
        break;
    case ARM_RAISES:
        if (tTimer % RAISE_TICKS == 0)
            ShowRichards(tRichardsId, tTimer / RAISE_TICKS + 1);
        if (++tTimer > (ARM_RAISED - 1) * RAISE_TICKS)
        {
            tMove = ARM_STRETCHES;
            tTimer = 0;
            length = 0;
        }
        break;
    case ARM_STRETCHES:
        length = Ease(STRETCH_LENGTH, ++tTimer, STRETCH_TICKS);
        if (tTimer == STRETCH_TICKS)
            tMove = ARM_HOLDS;
        break;
    case ARM_HOLDS:
        length = STRETCH_LENGTH;
        if (tShouldPull)
        {
            tMove = ARM_PULLS;
            tTimer = 0;
            magnezone->x = MAGNEZONE_X - length;
            magnezone->y = HELD_Y;
            magnezone->invisible = FALSE;
            gSprites[tHandId].oam.tileNum = GetSpriteTileStartByTag(TAG_HAND) + 16 * 16 / 64; // closed
        }
        break;
    case ARM_PULLS:
        tTimer++;
        if (tTimer <= TUG_TICKS)
            length = STRETCH_LENGTH - 3 * gSineTable[tTimer * 128 / TUG_TICKS] / 256;
        else
            length = STRETCH_LENGTH - Ease(STRETCH_LENGTH, tTimer - TUG_TICKS, PULL_TICKS);
        if (tTimer == TUG_TICKS + PULL_TICKS / 2)
            PlayCry_Normal(SPECIES_MAGNEZONE, 0);
        if (tTimer == TUG_TICKS + PULL_TICKS)
        {
            tMove = ARM_LOWERS;
            tTimer = 0;
        }
        magnezone->x = MAGNEZONE_X - length;
        magnezone->y = HELD_Y;
        break;
    case ARM_LOWERS:
        if (tTimer % RAISE_TICKS == 0)
            ShowRichards(tRichardsId, max(ARM_RAISED - 1 - tTimer / RAISE_TICKS, 0));
        tTimer++;
        magnezone->y = min(HELD_Y + tTimer, MAGNEZONE_Y);
        if (tTimer > (ARM_RAISED - 1) * RAISE_TICKS && magnezone->y == MAGNEZONE_Y)
            tMove = ARM_RESTS;
        break;
    }
    PlaceArm(taskId, length);
}

void CreateRichardsArm(u32 richardsSpriteId, u32 magnezoneSpriteId)
{
    static const struct SpriteSheet sheets[] =
    {
        {sHand_Gfx, 2 * 16 * 16 / 2, TAG_HAND},
        {sForearm_Gfx, 32 * 16 / 2, TAG_FOREARM},
    };
    u32 i, taskId;

    // From front to back: his hand, he, his forearm, MAGNEZONE
    gSprites[magnezoneSpriteId].subpriority = 3;
    for (i = 0; i < ARRAY_COUNT(sheets); i++)
    {
        LoadSpriteSheet(&sheets[i]);
        if (GetSpriteTileStartByTag(sheets[i].tag) == 0xFFFF)
            return;
    }
    taskId = CreateTask(Task_RichardsArm, 5);
    gTasks[taskId].tRichardsId = richardsSpriteId;
    gTasks[taskId].tMagnezoneId = magnezoneSpriteId;
    gTasks[taskId].tHandId = CreateSprite(&sSpriteTemplate_Hand, HAND_X, HAND_Y, 0);
    for (i = 0; i < NUM_FOREARM_SPRITES; i++)
        gTasks[taskId].tForearmId(i) = CreateSprite(&sSpriteTemplate_Forearm, 0, HAND_Y, 2);
    PlaceArm(taskId, -1);
}

void ReachForMagnezone(void)
{
    u32 taskId = FindTaskIdByFunc(Task_RichardsArm);

    if (taskId != TASK_NONE && gTasks[taskId].tMove == ARM_RESTS && !gTasks[taskId].tShouldPull)
    {
        gTasks[taskId].tMove = ARM_RAISES;
        gTasks[taskId].tTimer = 0;
    }
}

void PullMagnezoneIn(void)
{
    u32 taskId = FindTaskIdByFunc(Task_RichardsArm);

    if (taskId != TASK_NONE)
    {
        ReachForMagnezone();
        gTasks[taskId].tShouldPull = TRUE;
    }
}

#undef tMove
#undef tTimer
#undef tShouldPull
#undef tRichardsId
#undef tMagnezoneId
#undef tHandId
#undef tForearmId

// Cars

#define NUM_CAR_COLORS 3
#define CAR_SIZE (32 * 16 / 2)

static const struct OamData sOamData_Car =
{
    .shape = SPRITE_SHAPE(32x16),
    .size = SPRITE_SIZE(32x16),
    .priority = 3, // right in front of the picture, and behind everybody
};

static const struct SpriteTemplate sSpriteTemplate_Car =
{
    .tileTag = TAG_CARS,
    .paletteTag = TAG_CARS,
    .oam = &sOamData_Car,
    .anims = gDummySpriteAnimTable,
    .callback = SpriteCallbackDummy,
};

static const struct
{
    s16 x;
    s16 y;
    s16 speed; // pixels in 16 frames
    bool8 isFar;
} sCars[] =
{
    {40, 16, 14, FALSE},
    {200, 34, -11, FALSE},
    {130, 25, 5, TRUE},
    {20, 40, 4, TRUE},
    {230, 12, -6, TRUE},
};

#define sX     data[0] // in 1/16 pixels
#define sSpeed data[1]
#define sTime  data[2]
#define sPass  data[3]

static void SpriteCB_Car(struct Sprite *sprite)
{
    sprite->sX += sprite->sSpeed;
    // The next one that comes along has another color
    if (sprite->sX < -20 * 16 || sprite->sX > (DISPLAY_WIDTH + 20) * 16)
    {
        sprite->sX = (sprite->sSpeed > 0) ? -20 * 16 : (DISPLAY_WIDTH + 20) * 16;
        sprite->sPass++;
        if (sprite->sPass % NUM_CAR_COLORS == 0)
            sprite->oam.tileNum -= (NUM_CAR_COLORS - 1) * CAR_SIZE / TILE_SIZE_4BPP;
        else
            sprite->oam.tileNum += CAR_SIZE / TILE_SIZE_4BPP;
    }
    sprite->x = sprite->sX / 16;
    sprite->sTime++;
    sprite->y2 = gSineTable[(sprite->sTime * 2) & 0xFF] / 128;
}

void CreateFlyingCars(void)
{
    static const struct SpriteSheet sheet = {sCars_Gfx, 2 * NUM_CAR_COLORS * CAR_SIZE, TAG_CARS};
    static const struct SpritePalette palette = {sCars_Pal, TAG_CARS};
    u32 i;

    LoadSpriteSheet(&sheet);
    if (GetSpriteTileStartByTag(TAG_CARS) == 0xFFFF || LoadSpritePalette(&palette) == 0xFF)
        return;
    for (i = 0; i < ARRAY_COUNT(sCars); i++)
    {
        u32 spriteId = CreateSprite(&sSpriteTemplate_Car, sCars[i].x, sCars[i].y, sCars[i].isFar ? 20 : 10);
        struct Sprite *sprite = &gSprites[spriteId];

        if (spriteId == MAX_SPRITES)
            return;
        sprite->sX = sCars[i].x * 16;
        sprite->sSpeed = sCars[i].speed;
        sprite->sTime = i * 50;
        sprite->sPass = i % NUM_CAR_COLORS;
        sprite->oam.tileNum += (sprite->sPass + (sCars[i].isFar ? NUM_CAR_COLORS : 0)) * CAR_SIZE / TILE_SIZE_4BPP;
        sprite->hFlip = sCars[i].speed < 0;
        sprite->oam.matrixNum = sprite->hFlip ? ST_OAM_HFLIP : 0;
        sprite->callback = SpriteCB_Car;
    }
}

// For a palette fade: they go dark together with the world outside
u32 GetFlyingCarsPalette(void)
{
    u32 palette = IndexOfSpritePaletteTag(TAG_CARS);

    return (palette == 0xFF) ? 0 : 0x10000 << palette;
}

void HideFlyingCars(void)
{
    u32 i;

    for (i = 0; i < MAX_SPRITES; i++)
    {
        if (gSprites[i].inUse && gSprites[i].callback == SpriteCB_Car)
            DestroySprite(&gSprites[i]);
    }
}
