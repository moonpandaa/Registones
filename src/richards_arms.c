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
#include "constants/songs.h"

// The start of a new game: DR. RICHARDS works at both ends of his lab at once, and cars fly past his window.
// The pictures come from scripts/ending/bright_lab.py (project files)

#define TAG_ARMS 0x7E20
#define TAG_CARS 0x7E21
#define TAG_RICHARDS 0x1006 // the palette of his own sprite

#define ARM_HALF_SIZE (64 * 64 / 2)
#define ARM_SIZE (2 * ARM_HALF_SIZE)
#define NUM_ARM_SPRITES 4

static const u32 sLeftArm_Gfx[] = INCGFX_U32("graphics/birch_speech/left_arm.png", ".4bpp");
static const u32 sRightArm_Gfx[] = INCGFX_U32("graphics/birch_speech/right_arm.png", ".4bpp");
static const u32 sRichards_Gfx[] = INCGFX_U32("graphics/birch_speech/birch_arms.png", ".4bpp"); // whole, without his left arm, without both
static const u32 sCars_Gfx[] = INCGFX_U32("graphics/birch_speech/cars.png", ".4bpp");
static const u16 sCars_Pal[] = INCGFX_U16("graphics/birch_speech/cars.png", ".gbapal");

enum
{
    ARMS_WORK, // both of them, one at each end of the lab
    ARMS_SNAP,
    ARMS_REST,
    ARMS_REACH, // one goes up and over MAGNEZONE
    ARMS_PAT,
    ARMS_RETURN,
};

enum
{
    RICHARDS_WHOLE,
    RICHARDS_ONE_ARM,
    RICHARDS_NO_ARMS,
};

static const struct
{
    u8 first;
    u8 count;
    u8 ticks;
    u8 body;
    u8 next;
} sArmMoves[] =
{
    [ARMS_WORK]   = {0, 8, 9, RICHARDS_NO_ARMS, ARMS_WORK},
    [ARMS_SNAP]   = {8, 8, 4, RICHARDS_NO_ARMS, ARMS_REST},
    [ARMS_REST]   = {0, 1, 0, RICHARDS_WHOLE, ARMS_REST},
    [ARMS_REACH]  = {16, 6, 4, RICHARDS_ONE_ARM, ARMS_PAT},
    [ARMS_PAT]    = {22, 4, 9, RICHARDS_ONE_ARM, ARMS_PAT},
    [ARMS_RETURN] = {16, 6, 4, RICHARDS_ONE_ARM, ARMS_REST},
};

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

static const s16 sArmPositions[NUM_ARM_SPRITES] = {8 + 32, 72 + 32, 136 + 32, 200 + 32};
#define ARM_Y (20 + 32)

#define tMove       data[0]
#define tFrame      data[1]
#define tTicks      data[2]
#define tRichardsId data[3]
#define tArmIds(n)  data[4 + (n)]

static void ShowArms(u8 taskId)
{
    s16 *data = gTasks[taskId].data;
    u32 frame = sArmMoves[tMove].first + (tMove == ARMS_RETURN ? sArmMoves[tMove].count - 1 - tFrame : tFrame);
    u8 *vram = (u8 *)OBJ_VRAM0 + gSprites[tArmIds(0)].oam.tileNum * TILE_SIZE_4BPP;

    if (tFrame == 0)
        RequestSpriteCopy((const u8 *)sRichards_Gfx + sArmMoves[tMove].body * ARM_HALF_SIZE, (u8 *)OBJ_VRAM0 + gSprites[tRichardsId].oam.tileNum * TILE_SIZE_4BPP, ARM_HALF_SIZE, FALSE, 0);
    if (tMove == ARMS_REST)
        return;
    RequestSpriteCopy((const u8 *)sLeftArm_Gfx + frame * ARM_SIZE, vram, ARM_SIZE, FALSE, 0);
    if (sArmMoves[tMove].body == RICHARDS_NO_ARMS)
        RequestSpriteCopy((const u8 *)sRightArm_Gfx + frame * ARM_SIZE, vram + ARM_SIZE, ARM_SIZE, FALSE, 0);
}

static void Task_RichardsArms(u8 taskId)
{
    s16 *data = gTasks[taskId].data;
    struct Sprite *richards = &gSprites[tRichardsId];
    u32 i;

    if (sArmMoves[tMove].ticks != 0 && ++tTicks >= sArmMoves[tMove].ticks)
    {
        tTicks = 0;
        if (++tFrame >= sArmMoves[tMove].count)
        {
            tFrame = 0;
            tMove = sArmMoves[tMove].next;
        }
        ShowArms(taskId);
    }
    // They come and go with him
    for (i = 0; i < NUM_ARM_SPRITES; i++)
    {
        struct Sprite *arm = &gSprites[tArmIds(i)];

        arm->invisible = richards->invisible || tMove == ARMS_REST || (i >= 2 && sArmMoves[tMove].body != RICHARDS_NO_ARMS);
        arm->oam.objMode = richards->oam.objMode;
    }
}

static void StartArmMove(u8 taskId, u32 move)
{
    gTasks[taskId].tMove = move;
    gTasks[taskId].tFrame = 0;
    gTasks[taskId].tTicks = 0;
    ShowArms(taskId);
}

// isPatting: when he comes back later, his hand is still on MAGNEZONE's head
void CreateRichardsArms(u32 richardsSpriteId, bool32 isPatting)
{
    struct SpriteSheet sheet = {sLeftArm_Gfx, NUM_ARM_SPRITES * ARM_HALF_SIZE, TAG_ARMS};
    u32 i, taskId, spriteId;

    if (FuncIsActiveTask(Task_RichardsArms))
    {
        StartArmMove(FindTaskIdByFunc(Task_RichardsArms), isPatting ? ARMS_PAT : ARMS_WORK);
        return;
    }
    LoadSpriteSheet(&sheet);
    if (GetSpriteTileStartByTag(TAG_ARMS) == 0xFFFF)
        return;
    taskId = CreateTask(Task_RichardsArms, 5);
    gTasks[taskId].tRichardsId = richardsSpriteId;
    for (i = 0; i < NUM_ARM_SPRITES; i++)
    {
        spriteId = CreateSprite(&sSpriteTemplate_Arm, sArmPositions[i], ARM_Y, 0);
        gTasks[taskId].tArmIds(i) = spriteId;
        gSprites[spriteId].oam.tileNum += i * ARM_HALF_SIZE / TILE_SIZE_4BPP;
        gSprites[spriteId].invisible = TRUE;
    }
    // His own sprite must have loaded its picture before another one goes over it
    gSprites[richardsSpriteId].animBeginning = FALSE;
    gSprites[richardsSpriteId].animEnded = TRUE;
    StartArmMove(taskId, isPatting ? ARMS_PAT : ARMS_WORK);
}

void SnapRichardsArmsBack(void)
{
    u32 taskId = FindTaskIdByFunc(Task_RichardsArms);

    if (taskId != TASK_NONE && gTasks[taskId].tMove == ARMS_WORK)
    {
        PlaySE(SE_M_VITAL_THROW);
        StartArmMove(taskId, ARMS_SNAP);
    }
}

void ReachOverMagnezone(void)
{
    u32 taskId = FindTaskIdByFunc(Task_RichardsArms);

    if (taskId != TASK_NONE && (gTasks[taskId].tMove == ARMS_REST || gTasks[taskId].tMove == ARMS_SNAP))
    {
        PlaySE(SE_M_ACID_ARMOR);
        StartArmMove(taskId, ARMS_REACH);
    }
}

void LetGoOfMagnezone(void)
{
    u32 taskId = FindTaskIdByFunc(Task_RichardsArms);

    if (taskId != TASK_NONE && (gTasks[taskId].tMove == ARMS_PAT || gTasks[taskId].tMove == ARMS_REACH))
        StartArmMove(taskId, ARMS_RETURN);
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
