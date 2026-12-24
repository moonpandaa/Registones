#include "global.h"
#include "decompress.h"
#include "main.h"
#include "palette.h"
#include "random.h"
#include "richards_arms.h"
#include "sprite.h"
#include "task.h"
#include "trig.h"
#include "constants/rgb.h"

// The start of a new game: DR. RICHARDS reaches for a board that is too far away, and cars fly past his window.
// The pictures come from scripts/ending/bright_lab.py (project files)

#define TAG_ARMS 0x7E20
#define TAG_CARS 0x7E21
#define TAG_RICHARDS 0x1006 // the palette of his own sprite

#define ARM_HALF_SIZE (64 * 64 / 2)
#define ARM_SIZE (2 * ARM_HALF_SIZE)
#define NUM_ARM_SPRITES 2

static const u32 sLeftArm_Gfx[] = INCGFX_U32("graphics/birch_speech/left_arm.png", ".4bpp");
static const u32 sRichards_Gfx[] = INCGFX_U32("graphics/birch_speech/birch_arms.png", ".4bpp"); // whole, without his left hand
static const u32 sCars_Gfx[] = INCGFX_U32("graphics/birch_speech/cars.png", ".4bpp");
static const u16 sCars_Pal[] = INCGFX_U16("graphics/birch_speech/cars.png", ".gbapal");

enum
{
    ARM_RESTS,
    ARM_REACHES,
    ARM_WRITES,
    ARM_SLIDES_BACK,
};

#define NUM_REACH_PICTURES 12
#define NUM_WRITE_PICTURES 4
#define REACH_TICKS 4
#define WRITE_TICKS 12

static const struct OamData sOamData_Arm =
{
    .shape = SPRITE_SHAPE(64x64),
    .size = SPRITE_SIZE(64x64),
    .priority = 0,
};

static const struct SpriteTemplate sSpriteTemplate_Arm =
{
    .tileTag = TAG_ARMS,
    .paletteTag = TAG_RICHARDS,
    .oam = &sOamData_Arm,
    .anims = gDummySpriteAnimTable,
    .callback = SpriteCallbackDummy,
};

static const s16 sArmPositions[NUM_ARM_SPRITES] = {8 + 32, 72 + 32};
#define ARM_Y (20 + 32)

#define tMove       data[0]
#define tFrame      data[1]
#define tTicks      data[2]
#define tRichardsId data[3]
#define tArmIds(n)  data[4 + (n)]

static void ShowRichards(u32 richardsSpriteId, bool32 isWhole)
{
    RequestSpriteCopy((const u8 *)sRichards_Gfx + (isWhole ? 0 : ARM_HALF_SIZE), (u8 *)OBJ_VRAM0 + gSprites[richardsSpriteId].oam.tileNum * TILE_SIZE_4BPP, ARM_HALF_SIZE, FALSE, 0);
}

static void ShowArm(u8 taskId)
{
    s16 *data = gTasks[taskId].data;
    u32 picture = tFrame + (tMove == ARM_WRITES ? NUM_REACH_PICTURES : 0);

    RequestSpriteCopy((const u8 *)sLeftArm_Gfx + picture * ARM_SIZE, (u8 *)OBJ_VRAM0 + gSprites[tArmIds(0)].oam.tileNum * TILE_SIZE_4BPP, ARM_SIZE, FALSE, 0);
}

static void Task_RichardsArm(u8 taskId)
{
    s16 *data = gTasks[taskId].data;
    struct Sprite *richards = &gSprites[tRichardsId];
    u32 i;

    if (tMove != ARM_RESTS && ++tTicks >= (tMove == ARM_WRITES ? WRITE_TICKS : REACH_TICKS))
    {
        tTicks = 0;
        switch (tMove)
        {
        case ARM_REACHES:
            if (++tFrame == NUM_REACH_PICTURES)
            {
                tMove = ARM_WRITES;
                tFrame = 0;
            }
            break;
        case ARM_WRITES:
            tFrame = (tFrame + 1) % NUM_WRITE_PICTURES;
            break;
        case ARM_SLIDES_BACK:
            if (--tFrame < 0)
            {
                tMove = ARM_RESTS;
                ShowRichards(tRichardsId, TRUE);
            }
            break;
        }
        if (tMove != ARM_RESTS)
            ShowArm(taskId);
    }
    // It comes and goes with him
    for (i = 0; i < NUM_ARM_SPRITES; i++)
    {
        struct Sprite *arm = &gSprites[tArmIds(i)];

        arm->invisible = richards->invisible || tMove == ARM_RESTS;
        arm->oam.objMode = richards->oam.objMode;
    }
}

void CreateRichardsArm(u32 richardsSpriteId)
{
    struct SpriteSheet sheet = {sLeftArm_Gfx, NUM_ARM_SPRITES * ARM_HALF_SIZE, TAG_ARMS};
    u32 i, taskId, spriteId;

    LoadSpriteSheet(&sheet);
    if (GetSpriteTileStartByTag(TAG_ARMS) == 0xFFFF)
        return;
    taskId = CreateTask(Task_RichardsArm, 5);
    gTasks[taskId].tRichardsId = richardsSpriteId;
    for (i = 0; i < NUM_ARM_SPRITES; i++)
    {
        spriteId = CreateSprite(&sSpriteTemplate_Arm, sArmPositions[i], ARM_Y, 2); // behind him, so that it comes out of his sleeve
        gTasks[taskId].tArmIds(i) = spriteId;
        gSprites[spriteId].oam.tileNum += i * ARM_HALF_SIZE / TILE_SIZE_4BPP;
        gSprites[spriteId].invisible = TRUE;
    }
}

void ReachForBoard(void)
{
    u32 taskId = FindTaskIdByFunc(Task_RichardsArm);

    if (taskId != TASK_NONE && gTasks[taskId].tMove == ARM_RESTS)
    {
        gTasks[taskId].tMove = ARM_REACHES;
        gTasks[taskId].tFrame = 0;
        gTasks[taskId].tTicks = 0;
        ShowArm(taskId);
        ShowRichards(gTasks[taskId].tRichardsId, FALSE);
    }
}

void PullRichardsArmBack(void)
{
    u32 taskId = FindTaskIdByFunc(Task_RichardsArm);

    if (taskId != TASK_NONE && (gTasks[taskId].tMove == ARM_REACHES || gTasks[taskId].tMove == ARM_WRITES))
    {
        if (gTasks[taskId].tMove == ARM_WRITES)
            gTasks[taskId].tFrame = NUM_REACH_PICTURES - 1;
        gTasks[taskId].tMove = ARM_SLIDES_BACK;
        gTasks[taskId].tTicks = 0;
    }
}

#undef tMove
#undef tFrame
#undef tTicks
#undef tRichardsId
#undef tArmIds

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
