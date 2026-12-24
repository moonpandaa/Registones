#include "global.h"
#include "decompress.h"
#include "gpu_regs.h"
#include "intro.h"
#include "m4a.h"
#include "main.h"
#include "malloc.h"
#include "palette.h"
#include "registones_movie.h"
#include "scanline_effect.h"
#include "sound.h"
#include "sprite.h"
#include "task.h"
#include "title_screen.h"
#include "trig.h"
#include "constants/rgb.h"
#include "constants/songs.h"

// Registones: the movie that plays before the title screen, and again when nobody presses START there.
// Everything is timed to MUS_RS_MOVIE, where one beat is exactly 32 frames. The pictures are painted by scripts/movie/art.py.

#define BEAT        32
#define BAR         (4 * BEAT)
#define FLASH_MAX   16
#define NO_SHOT     0xFF

#define BAR_TOP     20 // Black bars above and below the picture
#define BAR_BOTTOM  (DISPLAY_HEIGHT - BAR_TOP)

#define TAG_GEM     0x2100
#define TAG_LIGHT   0x2101

#define PAL_BACK    0
#define PAL_MIDDLE  1
#define PAL_FRONT   2
#define PAL_WORDS   3
#define PAL_BG_ALL  0x0000FFFF

#define CHAR_VRAM(block)   (BG_VRAM + (block) * BG_CHAR_SIZE)
#define SCREEN_VRAM(block) ((u16 *)(BG_VRAM + (block) * BG_SCREEN_SIZE))

enum
{
    GEM_POWER,
    GEM_MIND,
    GEM_REALITY,
    GEM_SPACE,
    GEM_TIME,
    GEM_SOUL,
    GEM_COUNT,
};

struct Picture
{
    const u32 *gfx;
    const u16 *map;
    const u16 *pal;
    u16 mapSize;
};

struct Shot
{
    u16 start;
    void (*load)(void);
    void (*run)(u32 time);
};

struct Movie
{
    u32 startTime;
    s16 flash;              // Out of 16
    u16 flashColor;
    u8 shot;
    u8 step;                // How far the current shot is, for things that happen only once
    u8 gemSprite;
    u8 lightSprites[GEM_COUNT];
};

EWRAM_DATA static struct Movie sMovie = {0};

static const u32 sWords_Gfx[] = INCGFX_U32("graphics/registones_movie/words.png", ".4bpp.smol");
static const u16 sWords_Map[] = INCBIN_U16("graphics/registones_movie/words.bin");
static const u16 sWords_Pal[] = INCGFX_U16("graphics/registones_movie/words.png", ".gbapal");
static const u32 sSky_Gfx[] = INCGFX_U32("graphics/registones_movie/sky.png", ".4bpp.smol");
static const u16 sSky_Map[] = INCBIN_U16("graphics/registones_movie/sky.bin");
static const u16 sSky_Pal[] = INCGFX_U16("graphics/registones_movie/sky.png", ".gbapal");
static const u32 sCity_Gfx[] = INCGFX_U32("graphics/registones_movie/city.png", ".4bpp.smol");
static const u16 sCity_Map[] = INCBIN_U16("graphics/registones_movie/city.bin");
static const u16 sCity_Pal[] = INCGFX_U16("graphics/registones_movie/city.png", ".gbapal");
static const u32 sRoof_Gfx[] = INCGFX_U32("graphics/registones_movie/roof.png", ".4bpp.smol");
static const u16 sRoof_Map[] = INCBIN_U16("graphics/registones_movie/roof.bin");
static const u16 sRoof_Pal[] = INCGFX_U16("graphics/registones_movie/roof.png", ".gbapal");
static const u32 sLines_Gfx[] = INCGFX_U32("graphics/registones_movie/lines.png", ".4bpp.smol");
static const u16 sLines_Map[] = INCBIN_U16("graphics/registones_movie/lines.bin");
static const u16 sLines_Pal[] = INCGFX_U16("graphics/registones_movie/lines.png", ".gbapal");
static const u32 sVillainPower_Gfx[] = INCGFX_U32("graphics/registones_movie/villain_power.png", ".4bpp.smol");
static const u16 sVillainPower_Map[] = INCBIN_U16("graphics/registones_movie/villain_power.bin");
static const u16 sVillainPower_Pal[] = INCGFX_U16("graphics/registones_movie/villain_power.png", ".gbapal");
static const u32 sVillainMind_Gfx[] = INCGFX_U32("graphics/registones_movie/villain_mind.png", ".4bpp.smol");
static const u16 sVillainMind_Map[] = INCBIN_U16("graphics/registones_movie/villain_mind.bin");
static const u16 sVillainMind_Pal[] = INCGFX_U16("graphics/registones_movie/villain_mind.png", ".gbapal");
static const u32 sVillainReality_Gfx[] = INCGFX_U32("graphics/registones_movie/villain_reality.png", ".4bpp.smol");
static const u16 sVillainReality_Map[] = INCBIN_U16("graphics/registones_movie/villain_reality.bin");
static const u16 sVillainReality_Pal[] = INCGFX_U16("graphics/registones_movie/villain_reality.png", ".gbapal");
static const u32 sVillainSpace_Gfx[] = INCGFX_U32("graphics/registones_movie/villain_space.png", ".4bpp.smol");
static const u16 sVillainSpace_Map[] = INCBIN_U16("graphics/registones_movie/villain_space.bin");
static const u16 sVillainSpace_Pal[] = INCGFX_U16("graphics/registones_movie/villain_space.png", ".gbapal");
static const u32 sVillainTime_Gfx[] = INCGFX_U32("graphics/registones_movie/villain_time.png", ".4bpp.smol");
static const u16 sVillainTime_Map[] = INCBIN_U16("graphics/registones_movie/villain_time.bin");
static const u16 sVillainTime_Pal[] = INCGFX_U16("graphics/registones_movie/villain_time.png", ".gbapal");
static const u32 sVillainSoul_Gfx[] = INCGFX_U32("graphics/registones_movie/villain_soul.png", ".4bpp.smol");
static const u16 sVillainSoul_Map[] = INCBIN_U16("graphics/registones_movie/villain_soul.bin");
static const u16 sVillainSoul_Pal[] = INCGFX_U16("graphics/registones_movie/villain_soul.png", ".gbapal");
static const u32 sCave_Gfx[] = INCGFX_U32("graphics/registones_movie/cave.png", ".4bpp.smol");
static const u16 sCave_Map[] = INCBIN_U16("graphics/registones_movie/cave.bin");
static const u16 sCave_Pal[] = INCGFX_U16("graphics/registones_movie/cave.png", ".gbapal");
static const u32 sRegimon_Gfx[] = INCGFX_U32("graphics/registones_movie/regimon.png", ".4bpp.smol");
static const u16 sRegimon_Map[] = INCBIN_U16("graphics/registones_movie/regimon.bin");
static const u16 sRegimon_Pal[] = INCGFX_U16("graphics/registones_movie/regimon.png", ".gbapal");
static const u32 sEclipse_Gfx[] = INCGFX_U32("graphics/registones_movie/eclipse.png", ".4bpp.smol");
static const u16 sEclipse_Map[] = INCBIN_U16("graphics/registones_movie/eclipse.bin");
static const u16 sEclipse_Pal[] = INCGFX_U16("graphics/registones_movie/eclipse.png", ".gbapal");
static const u32 sFace_Gfx[] = INCGFX_U32("graphics/registones_movie/face.png", ".4bpp.smol");
static const u16 sFace_Map[] = INCBIN_U16("graphics/registones_movie/face.bin");
static const u16 sFace_Pal[] = INCGFX_U16("graphics/registones_movie/face.png", ".gbapal");
static const u32 sGauntlet_Gfx[] = INCGFX_U32("graphics/registones_movie/gauntlet.png", ".4bpp.smol");
static const u16 sGauntlet_Map[] = INCBIN_U16("graphics/registones_movie/gauntlet.bin");
static const u16 sGauntlet_Pal[] = INCGFX_U16("graphics/registones_movie/gauntlet.png", ".gbapal");
static const u32 sFist_Gfx[] = INCGFX_U32("graphics/registones_movie/fist.png", ".4bpp.smol");
static const u16 sFist_Map[] = INCBIN_U16("graphics/registones_movie/fist.bin");
static const u16 sFist_Pal[] = INCGFX_U16("graphics/registones_movie/fist.png", ".gbapal");
static const u32 sGem_Gfx[] = INCGFX_U32("graphics/registones_movie/gem.png", ".4bpp.smol");
static const u32 sLights_Gfx[] = INCGFX_U32("graphics/registones_movie/lights.png", ".4bpp.smol");
static const u16 sGemPals[GEM_COUNT][16] =
{
    [GEM_POWER] = INCGFX_U16("graphics/registones_movie/gem_power.pal", ".gbapal"),
    [GEM_MIND] = INCGFX_U16("graphics/registones_movie/gem_mind.pal", ".gbapal"),
    [GEM_REALITY] = INCGFX_U16("graphics/registones_movie/gem_reality.pal", ".gbapal"),
    [GEM_SPACE] = INCGFX_U16("graphics/registones_movie/gem_space.pal", ".gbapal"),
    [GEM_TIME] = INCGFX_U16("graphics/registones_movie/gem_time.pal", ".gbapal"),
    [GEM_SOUL] = INCGFX_U16("graphics/registones_movie/gem_soul.pal", ".gbapal"),
};

#define PICTURE(name) { name##_Gfx, name##_Map, name##_Pal, sizeof(name##_Map) }

static const struct Picture sWords = PICTURE(sWords);
static const struct Picture sSky = PICTURE(sSky);
static const struct Picture sCity = PICTURE(sCity);
static const struct Picture sRoof = PICTURE(sRoof);
static const struct Picture sLines = PICTURE(sLines);
static const struct Picture sCave = PICTURE(sCave);
static const struct Picture sRegimon = PICTURE(sRegimon);
static const struct Picture sEclipse = PICTURE(sEclipse);
static const struct Picture sFace = PICTURE(sFace);
static const struct Picture sGauntlet = PICTURE(sGauntlet);
static const struct Picture sFist = PICTURE(sFist);

static const struct Picture sVillains[GEM_COUNT] =
{
    [GEM_POWER]   = PICTURE(sVillainPower),
    [GEM_MIND]    = PICTURE(sVillainMind),
    [GEM_REALITY] = PICTURE(sVillainReality),
    [GEM_SPACE]   = PICTURE(sVillainSpace),
    [GEM_TIME]    = PICTURE(sVillainTime),
    [GEM_SOUL]    = PICTURE(sVillainSoul),
};

static const struct OamData sOamData_Gem =
{
    .shape = SPRITE_SHAPE(64x64),
    .size = SPRITE_SIZE(64x64),
};

static const struct OamData sOamData_Light =
{
    .shape = SPRITE_SHAPE(32x32),
    .size = SPRITE_SIZE(32x32),
};

static const union AnimCmd sAnim_Falling[] =
{
    ANIMCMD_FRAME(0, 1),
    ANIMCMD_END,
};

static const union AnimCmd sAnim_Round[] =
{
    ANIMCMD_FRAME(16, 1),
    ANIMCMD_END,
};

enum
{
    LIGHT_FALLING,
    LIGHT_ROUND,
};

static const union AnimCmd *const sAnims_Light[] =
{
    [LIGHT_FALLING] = sAnim_Falling,
    [LIGHT_ROUND] = sAnim_Round,
};

static const struct SpriteTemplate sSpriteTemplate_Gem =
{
    .tileTag = TAG_GEM,
    .paletteTag = TAG_NONE,
    .oam = &sOamData_Gem,
    .callback = SpriteCallbackDummy,
};

static const struct SpriteTemplate sSpriteTemplate_Light =
{
    .tileTag = TAG_LIGHT,
    .paletteTag = TAG_NONE,
    .oam = &sOamData_Light,
    .anims = sAnims_Light,
    .callback = SpriteCallbackDummy,
};

static const struct CompressedSpriteSheet sSpriteSheets[] =
{
    { sGem_Gfx,    64 * 64 / 2,     TAG_GEM },
    { sLights_Gfx, 2 * 32 * 32 / 2, TAG_LIGHT },
    {},
};

// The gauntlet's six holes, from the little finger to the back of the hand: where they are in the picture and which gem goes in.
// Hole i is painted with colors 4 + 2 * i and 5 + 2 * i.
static const struct { u8 x, y, gem; } sHoles[GEM_COUNT] =
{
    {  76, 175, GEM_POWER },
    { 100, 169, GEM_TIME },
    { 127, 161, GEM_SPACE },
    { 157, 154, GEM_MIND },
    { 196, 154, GEM_REALITY },
    { 130, 209, GEM_SOUL },
};

// REGIMON's face has six pits, each with its own color number, and the star in the chest has another
static const u8 sPitColors[GEM_COUNT] = {9, 10, 11, 13, 14, 15};
#define CHEST_COLOR 12

static void LoadStars(void);
static void LoadVillains(void);
static void LoadCave(void);
static void LoadThanatos(void);
static void LoadGauntlet(void);
static void RunWords(u32);
static void RunLights(u32);
static void RunCity(u32);
static void RunVillains(u32);
static void RunRegimon(u32);
static void RunThanatos(u32);
static void RunGauntlet(u32);
static void RunEnd(u32);

static const struct Shot sShots[] =
{
    {  0 * BAR, LoadStars,    RunWords },
    {  2 * BAR, NULL,         RunLights },
    {  4 * BAR, NULL,         RunCity },
    {  8 * BAR, LoadVillains, RunVillains },
    { 14 * BAR, LoadCave,     RunRegimon },
    { 17 * BAR, LoadThanatos, RunThanatos },
    { 19 * BAR, LoadGauntlet, RunGauntlet },
    { 21 * BAR, NULL,         RunEnd },
};

static void VBlankCB_Movie(void)
{
    LoadOam();
    ProcessSpriteCopyRequests();
    TransferPlttBuffer();
}

static void LoadPicture(const struct Picture *picture, u32 bg, u32 priority, u32 charBlock, u32 firstTile, u32 screenBlock, u32 palSlot)
{
    static const u8 sBgRegs[] = {REG_OFFSET_BG0CNT, REG_OFFSET_BG1CNT, REG_OFFSET_BG2CNT, REG_OFFSET_BG3CNT};
    u16 *map = SCREEN_VRAM(screenBlock);

    DecompressDataWithHeaderVram(picture->gfx, (void *)(CHAR_VRAM(charBlock) + firstTile * TILE_SIZE_4BPP));
    for (u32 i = 0; i < picture->mapSize / sizeof(u16); i++)
        map[i] = (picture->map[i] + firstTile) | (palSlot << 12);
    CpuCopy16(picture->pal, &gPlttBufferUnfaded[BG_PLTT_ID(palSlot)], PLTT_SIZE_4BPP);
    SetGpuReg(sBgRegs[bg], BGCNT_PRIORITY(priority)
                         | BGCNT_CHARBASE(charBlock)
                         | BGCNT_SCREENBASE(screenBlock)
                         | BGCNT_16COLOR
                         | (picture->mapSize > BG_SCREEN_SIZE ? BGCNT_TXT256x512 : BGCNT_TXT256x256));
    SetGpuReg(REG_OFFSET_BG0HOFS + bg * 4, 0);
    SetGpuReg(REG_OFFSET_BG0VOFS + bg * 4, 0);
}

static void ShowLayers(u32 layers)
{
    SetGpuReg(REG_OFFSET_DISPCNT, DISPCNT_MODE_0 | DISPCNT_OBJ_1D_MAP | DISPCNT_OBJ_ON | DISPCNT_WIN0_ON | layers);
}

static void Flash(u32 strength, u16 color)
{
    sMovie.flash = strength;
    sMovie.flashColor = color;
}

// Copies some colors of a picture into the screen's palette, mixed with one color. amount is out of 16, 0 shows only that color.
static void ShowColors(const u16 *pal, u32 palSlot, u32 first, u32 count, s32 amount, u16 mixColor)
{
    amount = min(16, max(0, amount));
    for (u32 i = first; i < first + count; i++)
    {
        u32 r = (GET_R(pal[i]) * amount + GET_R(mixColor) * (16 - amount)) / 16;
        u32 g = (GET_G(pal[i]) * amount + GET_G(mixColor) * (16 - amount)) / 16;
        u32 b = (GET_B(pal[i]) * amount + GET_B(mixColor) * (16 - amount)) / 16;
        gPlttBufferUnfaded[BG_PLTT_ID(palSlot) + i] = RGB(r, g, b);
    }
}

static void PlaceSprite(u32 spriteId, s32 x, s32 y, u32 scale, u32 rotation)
{
    struct Sprite *sprite = &gSprites[spriteId];

    // scale is out of 256
    if (scale < 8 || x < -64 || x > DISPLAY_WIDTH + 64 || y < -64 || y > DISPLAY_HEIGHT + 64)
    {
        sprite->invisible = TRUE;
        return;
    }
    sprite->invisible = FALSE;
    sprite->x = x;
    sprite->y = y;
    SetOamMatrixRotationScaling(sprite->oam.matrixNum, scale, scale, rotation);
}

static u32 CreateMovieSprite(const struct SpriteTemplate *template, u32 matrixNum, u32 palSlot)
{
    u32 spriteId = CreateSprite(template, 0, 0, matrixNum);
    struct Sprite *sprite = &gSprites[spriteId];

    sprite->oam.affineMode = ST_OAM_AFFINE_DOUBLE;
    sprite->oam.matrixNum = matrixNum;
    sprite->oam.paletteNum = palSlot;
    sprite->affineAnimBeginning = FALSE;
    sprite->affineAnimPaused = TRUE;
    sprite->invisible = TRUE;
    CalcCenterToCornerVec(sprite, sprite->oam.shape, sprite->oam.size, ST_OAM_AFFINE_DOUBLE);
    return spriteId;
}

static void SetLights(u32 anim, u32 priority)
{
    for (u32 i = 0; i < GEM_COUNT; i++)
    {
        StartSpriteAnim(&gSprites[sMovie.lightSprites[i]], anim);
        gSprites[sMovie.lightSprites[i]].oam.priority = priority;
        gSprites[sMovie.lightSprites[i]].invisible = TRUE;
    }
    gSprites[sMovie.gemSprite].invisible = TRUE;
}

// ---- Bars 1 and 2: the letters light up one by one, then the stars behind them
static void LoadStars(void)
{
    LoadPicture(&sSky, 3, 3, 0, 0, 28, PAL_BACK);
    LoadPicture(&sCity, 2, 1, 2, 0, 30, PAL_MIDDLE);
    LoadPicture(&sRoof, 1, 0, 2, 256, 26, PAL_FRONT);
    LoadPicture(&sWords, 0, 0, 2, 320, 24, PAL_WORDS);
    ShowColors(sWords_Pal, PAL_WORDS, 1, 15, 0, RGB_BLACK);
    ShowColors(sSky_Pal, PAL_BACK, 0, 16, 0, RGB_BLACK);
    ShowLayers(DISPCNT_BG0_ON | DISPCNT_BG3_ON);
    SetLights(LIGHT_ROUND, 0);
}

static void RunWords(u32 time)
{
    // Ten letters, half a beat apart from the first beat on, like the notes. Color 11 is the small word under them
    for (u32 i = 0; i < 11; i++)
    {
        s32 age = (s32)time - BEAT - (s32)i * (BEAT / 2);
        u16 glow = sGemPals[i % GEM_COUNT][6];

        if (age <= 0)
            continue;
        ShowColors(sWords_Pal, PAL_WORDS, 1 + i, 1, age / 2, age < 4 ? RGB_WHITE : glow);
    }
    ShowColors(sSky_Pal, PAL_BACK, 0, 16, ((s32)time - 5 * BEAT) / 5, RGB_BLACK);
}

// ---- Bars 3 and 4: six lights circle each other, closer and closer, until they fly apart
static void RunLights(u32 time)
{
    s32 radius;

    if (sMovie.step == 0)
    {
        ShowColors(sSky_Pal, PAL_BACK, 0, 16, 16, RGB_BLACK);
        sMovie.step++;
    }
    ShowColors(sWords_Pal, PAL_WORDS, 1, 11, 16 - ((s32)time - BEAT) / 2, RGB_BLACK);
    ShowLayers(time < 2 * BEAT ? DISPCNT_BG0_ON | DISPCNT_BG3_ON : DISPCNT_BG3_ON);
    if (time < 6 * BEAT)
        radius = 88 - (s32)time * 76 / (6 * BEAT);
    else
        radius = 12 + (s32)(time - 6 * BEAT) * (s32)(time - 6 * BEAT) / 14;
    if (time >= 6 * BEAT && sMovie.step == 1)
    {
        Flash(12, RGB_WHITE);
        sMovie.step++;
    }

    for (u32 i = 0; i < GEM_COUNT; i++)
    {
        s32 age = (s32)time - (s32)i * (BEAT / 2);
        u32 angle = (i * 256 / GEM_COUNT + time * time / 160 + time / 2) & 0xFF;
        s32 scale = min(200, age * 5) + gSineTable[(time * 6 + i * 40) & 0xFF] / 8;

        if (time >= 6 * BEAT)
        {
            angle = (i * 256 / GEM_COUNT + 6 * BEAT * 6 * BEAT / 160 + 3 * BEAT) & 0xFF;
            scale = 200 + (time - 6 * BEAT) * 8;
        }
        if (age <= 0)
            scale = 0;
        PlaceSprite(sMovie.lightSprites[i], DISPLAY_WIDTH / 2 + Cos(angle, radius), DISPLAY_HEIGHT / 2 + Sin(angle, radius) * 3 / 4, scale, 0);
    }
}

// ---- Bars 5 to 8: the camera sinks down to the city, and the lights fall behind it
static void RunCity(u32 time)
{
    static const u8 sLandingX[GEM_COUNT] = {232, 150, 84, 202, 50, 118};
    const s32 panTime = 9 * BEAT;
    s32 pan = min((s32)time, panTime);
    s32 left; // Out of 256, how much of the way is left

    left = 256 - pan * 256 / panTime;
    left = left * left / 256;

    if (sMovie.step == 0)
    {
        SetLights(LIGHT_FALLING, 2);
        ShowLayers(DISPCNT_BG1_ON | DISPCNT_BG2_ON | DISPCNT_BG3_ON);
        sMovie.step++;
    }
    SetGpuReg(REG_OFFSET_BG3VOFS, 380 - 380 * left / 256);
    SetGpuReg(REG_OFFSET_BG2VOFS, 356 - 230 * left / 256);
    SetGpuReg(REG_OFFSET_BG1VOFS, 346 - 256 * left / 256);

    for (u32 i = 0; i < GEM_COUNT; i++)
    {
        const s32 fallTime = 56;
        s32 fall = (s32)time - 5 * BEAT - (s32)i * BEAT;
        s32 x = sLandingX[i] + fallTime * 3 / 2;

        if (fall < 0)
        {
            gSprites[sMovie.lightSprites[i]].invisible = TRUE;
            continue;
        }
        if (fall < fallTime)
        {
            PlaceSprite(sMovie.lightSprites[i], x - fall * 3 / 2, fall * 2, 256, 0);
            continue;
        }
        if (sMovie.step == 1 + i)
        {
            Flash(7, sGemPals[i][5]);
            StartSpriteAnim(&gSprites[sMovie.lightSprites[i]], LIGHT_ROUND);
            sMovie.step++;
        }
        // Where it came down, something keeps glowing behind the houses, a bit stronger on every beat
        PlaceSprite(sMovie.lightSprites[i], sLandingX[i], 68, 300 + time / 4 - (time % BEAT) * 5, 0);
    }
    if (time >= 15 * BEAT + BEAT / 2)
        Flash(min(16, (time - 15 * BEAT - BEAT / 2)), RGB_WHITE);
}

// ---- Bars 9 to 14: one bar for each gem and somebody who wanted it. The next one is always loaded behind the current one
static void LoadVillain(u32 i)
{
    if (i % 2 == 0)
        LoadPicture(&sVillains[i], 2, 1, 2, 0, 30, PAL_MIDDLE);
    else
        LoadPicture(&sVillains[i], 1, 1, 3, 0, 31, PAL_FRONT);
}

static void LoadVillains(void)
{
    LoadPicture(&sLines, 3, 3, 0, 0, 28, PAL_BACK);
    LoadVillain(0);
    SetLights(LIGHT_ROUND, 1);
}

static void RunVillains(u32 time)
{
    u32 i = time / BAR;
    u32 card = time % BAR;
    u32 palSlot = (i % 2 == 0) ? PAL_MIDDLE : PAL_FRONT;
    u32 bg = (i % 2 == 0) ? 2 : 1;
    s32 shown, slide, shake = 0;
    u16 dark = sGemPals[i][1];
    u32 scale;

    if (sMovie.step == i * 2)
    {
        for (u32 j = 0; j < GEM_COUNT; j++)
            gSprites[sMovie.lightSprites[j]].invisible = TRUE;
        gSprites[sMovie.gemSprite].oam.paletteNum = i;
        CpuCopy16(sGemPals[i], &gPlttBufferUnfaded[BG_PLTT_ID(PAL_BACK)], PLTT_SIZE_4BPP);
        ShowLayers(DISPCNT_BG3_ON | (bg == 2 ? DISPCNT_BG2_ON : DISPCNT_BG1_ON));
        Flash(16, RGB_WHITE);
        sMovie.step++;
    }
    else if (sMovie.step == i * 2 + 1 && card >= 3 * BEAT)
    {
        if (i + 1 < GEM_COUNT)
            LoadVillain(i + 1);
        sMovie.step++;
    }

    // Only a shape at first. The last two stay in the dark
    shown = 1 + max(0, (s32)card - BEAT) / 2;
    shown = min(shown, (i == GEM_TIME || i == GEM_SOUL) ? 5 : 16);
    ShowColors(sVillains[i].pal, palSlot, 1, 15, shown, dark);

    if (card < 12)
        shake = (card % 4 < 2 ? 1 : -1) * (12 - (s32)card) / 3;
    slide = (card < 16) ? (16 - (s32)card) * (16 - (s32)card) / 12 : -(s32)(card - 16) / 12;
    SetGpuReg(REG_OFFSET_BG0HOFS + bg * 4, -slide & 0x1FF);
    SetGpuReg(REG_OFFSET_BG0VOFS + bg * 4, -shake & 0x1FF);
    SetGpuReg(REG_OFFSET_BG3HOFS, (time * 9) & 0x1FF);
    SetGpuReg(REG_OFFSET_BG3VOFS, shake & 0x1FF);

    scale = (card < 10) ? 256 + (10 - card) * 34 : 256 + gSineTable[(card * 4) & 0xFF] / 24;
    PlaceSprite(sMovie.gemSprite, 62 + (s32)card / 16, DISPLAY_HEIGHT / 2 + shake, scale, 0);
    scale = 420 + gSineTable[(card * 8) & 0xFF] / 4;
    PlaceSprite(sMovie.lightSprites[i], 62 + (s32)card / 16, DISPLAY_HEIGHT / 2 + shake, scale, 0);
    gSprites[sMovie.lightSprites[i]].oam.priority = 2;
}

// ---- Bars 15 to 17: something wakes up under the ground
static void LoadCave(void)
{
    LoadPicture(&sCave, 3, 3, 0, 0, 28, PAL_BACK);
    LoadPicture(&sRegimon, 2, 1, 2, 0, 30, PAL_MIDDLE);
    ShowColors(sCave_Pal, PAL_BACK, 0, 16, 0, RGB_BLACK);
    ShowColors(sRegimon_Pal, PAL_MIDDLE, 0, 16, 0, RGB_BLACK);
    ShowLayers(DISPCNT_BG2_ON | DISPCNT_BG3_ON);
    SetLights(LIGHT_ROUND, 0);
}

static void RunRegimon(u32 time)
{
    const u32 awake = 2 * BAR; // Bar 17, with the horns
    s32 light, shake = 0;

    if (time < awake)
        light = 1 + time / 40;
    else
        light = 16;
    if (time >= awake && sMovie.step == 0)
    {
        Flash(16, RGB_WHITE);
        PlayCryInternal(SPECIES_REGIMON, 0, 110, CRY_PRIORITY_NORMAL, CRY_MODE_NORMAL);
        sMovie.step++;
    }
    if (time >= awake && time < awake + 40)
        shake = (time % 4 < 2 ? 1 : -1) * (40 - (s32)(time - awake)) / 10;
    if (time >= awake + 3 * BEAT + BEAT / 2)
        light = 16 - (s32)(time - awake - 3 * BEAT - BEAT / 2);

    ShowColors(sCave_Pal, PAL_BACK, 0, 16, min(light * 2, 16), RGB_BLACK);
    ShowColors(sRegimon_Pal, PAL_MIDDLE, 1, 15, light, RGB_BLACK);

    // The pits light up one after the other
    for (u32 i = 0; i < GEM_COUNT; i++)
    {
        s32 age = (s32)time - BEAT - (s32)i * (BEAT / 2);
        s32 glow = (time < awake + 3 * BEAT + BEAT / 2) ? min(age, 16) : light;

        gPlttBufferUnfaded[BG_PLTT_ID(PAL_MIDDLE) + sPitColors[i]] = (age > 0 && glow > 0) ? sGemPals[i][glow < 6 ? 3 : 5 + (glow > 12)] : RGB(1, 1, 1);
    }

    // Then six lights come in from the dark and go into the chest
    for (u32 i = 0; i < GEM_COUNT; i++)
    {
        s32 distance = (s32)awake - (s32)time;
        u32 angle = (i * 256 / GEM_COUNT + time * 3 / 2) & 0xFF;

        if (distance <= 0 || time < BAR)
            gSprites[sMovie.lightSprites[i]].invisible = TRUE;
        else
            PlaceSprite(sMovie.lightSprites[i], 115 + Cos(angle, distance), 84 + Sin(angle, distance * 3 / 4), 160, 0);
    }
    if (time >= awake)
    {
        u32 gem = (time / 6) % GEM_COUNT;
        gPlttBufferUnfaded[BG_PLTT_ID(PAL_MIDDLE) + CHEST_COLOR] = (light > 8) ? sGemPals[gem][6] : RGB_BLACK;
        PlaceSprite(sMovie.lightSprites[gem], 115, 84 + shake, (light == 16) ? 300 + gSineTable[(time * 6) & 0xFF] / 4 : 0, 0);
    }
    SetGpuReg(REG_OFFSET_BG2VOFS, -shake & 0x1FF);
    SetGpuReg(REG_OFFSET_BG3VOFS, shake & 0x1FF);
}

// ---- Bars 18 and 19: THANATOS in front of the eclipse. He opens his eyes on the bell
static void LoadThanatos(void)
{
    LoadPicture(&sEclipse, 3, 3, 0, 0, 28, PAL_BACK);
    LoadPicture(&sFace, 2, 1, 2, 0, 30, PAL_MIDDLE);
    ShowColors(sEclipse_Pal, PAL_BACK, 0, 16, 0, RGB_BLACK);
    ShowColors(sFace_Pal, PAL_MIDDLE, 0, 16, 0, RGB_BLACK);
    ShowLayers(DISPCNT_BG2_ON | DISPCNT_BG3_ON);
    SetLights(LIGHT_ROUND, 0);
}

static void RunThanatos(u32 time)
{
    s32 eyes = ((s32)time - BAR) * 2;

    ShowColors(sEclipse_Pal, PAL_BACK, 0, 16, time / 6, RGB_BLACK);
    ShowColors(sFace_Pal, PAL_MIDDLE, 1, 11, time / 10, RGB_BLACK);
    if (eyes > 0)
        ShowColors(sFace_Pal, PAL_MIDDLE, 4, 1, eyes, sFace_Pal[2]);
    ShowColors(sFace_Pal, PAL_MIDDLE, 12, 2, eyes, RGB_BLACK);
    if (time >= BAR && sMovie.step == 0)
    {
        Flash(5, sFace_Pal[13]);
        sMovie.step++;
    }
    SetGpuReg(REG_OFFSET_BG2HOFS, 8);
    SetGpuReg(REG_OFFSET_BG2VOFS, (-24 + (s32)time / 11) & 0x1FF);
    SetGpuReg(REG_OFFSET_BG3VOFS, (8 - (s32)time / 32) & 0x1FF);
}

// ---- Bars 20 and 21: one gem on each beat. Then he closes his hand
static void LoadGauntlet(void)
{
    LoadPicture(&sEclipse, 3, 3, 0, 0, 28, PAL_BACK);
    LoadPicture(&sGauntlet, 2, 1, 2, 0, 30, PAL_MIDDLE);
    LoadPicture(&sFist, 1, 1, 1, 0, 24, PAL_MIDDLE);
    ShowLayers(DISPCNT_BG2_ON | DISPCNT_BG3_ON);
    SetLights(LIGHT_ROUND, 0);
}

static void RunGauntlet(u32 time)
{
    s32 scroll = 104 - max(0, 48 - (s32)time);
    s32 shake = 0;

    if (time >= 6 * BEAT)
        shake = (time % 4 < 2) ? 1 : -1;
    ShowColors(sEclipse_Pal, PAL_BACK, 0, 16, 8 + (s32)time / 32, RGB_BLACK);
    SetGpuReg(REG_OFFSET_BG2VOFS, scroll + shake);
    SetGpuReg(REG_OFFSET_BG1VOFS, scroll + shake);

    for (u32 i = 0; i < GEM_COUNT; i++)
    {
        s32 age = (s32)time - (s32)i * BEAT;
        const u16 *gem = sGemPals[sHoles[i].gem];
        u32 spriteId = sMovie.lightSprites[sHoles[i].gem];

        if (age < 0)
        {
            gSprites[spriteId].invisible = TRUE;
            continue;
        }
        if (sMovie.step == i)
        {
            gPlttBufferUnfaded[BG_PLTT_ID(PAL_MIDDLE) + 4 + 2 * i] = gem[6];
            gPlttBufferUnfaded[BG_PLTT_ID(PAL_MIDDLE) + 5 + 2 * i] = gem[5];
            Flash(9, gem[5]);
            sMovie.step++;
        }
        PlaceSprite(spriteId, sHoles[i].x, sHoles[i].y - scroll - shake, (age < 16) ? 480 - age * 20 : 160 + gSineTable[(time * 6 + i * 40) & 0xFF] / 8, 0);
    }
    if (time >= 6 * BEAT && sMovie.step == GEM_COUNT)
    {
        ShowLayers(DISPCNT_BG1_ON | DISPCNT_BG3_ON);
        sMovie.step++;
    }
    if (time >= 7 * BEAT)
    {
        // The black bars go too: the title screen fades in from white
        u32 open = min(BAR_TOP, time - 7 * BEAT);
        SetGpuReg(REG_OFFSET_WIN0V, WIN_RANGE(BAR_TOP - open, BAR_BOTTOM + open));
        Flash(min(16, (time - 7 * BEAT) * 2 / 3), RGB_WHITE);
    }
}

static void RunEnd(u32 time)
{
    Flash(16, RGB_WHITE);
    if (time >= BEAT / 2)
        SetMainCallback2(CB2_InitTitleScreen);
}

static void Task_RunMovie(u8 taskId)
{
    u32 time = gMain.vblankCounter1 - sMovie.startTime;
    u32 next = (sMovie.shot == NO_SHOT) ? 0 : sMovie.shot + 1;

    if (next < ARRAY_COUNT(sShots) && time >= sShots[next].start)
    {
        sMovie.shot = next;
        sMovie.step = 0;
        if (sShots[next].load != NULL)
        {
            // Nothing but the last frame's color is on the screen while the next pictures are unpacked
            ShowLayers(0);
            sShots[next].load();
        }
        if (next == 0)
        {
            m4aSongNumStart(MUS_RS_MOVIE);
            sMovie.startTime = gMain.vblankCounter1;
        }
        time = gMain.vblankCounter1 - sMovie.startTime;
    }

    if (sMovie.flash > 0)
        sMovie.flash--;
    sShots[sMovie.shot].run(time - sShots[sMovie.shot].start);

    CpuFastCopy(gPlttBufferUnfaded, gPlttBufferFaded, PLTT_SIZE);
    if (sMovie.flash > 0)
        BlendPalettes(PALETTES_ALL, sMovie.flash, sMovie.flashColor);
    if (time < 20 * BAR + 3 * BEAT)
        gPlttBufferFaded[0] = RGB_BLACK; // The bars
}

void Task_StartRegistonesMovie(u8 taskId)
{
    SetVBlankCallback(NULL);
    SetGpuReg(REG_OFFSET_DISPCNT, 0);
    SetGpuReg(REG_OFFSET_BLDCNT, 0);
    SetGpuReg(REG_OFFSET_MOSAIC, 0);
    ScanlineEffect_Stop();
    ResetSpriteData();
    FreeAllSpritePalettes();
    ResetPaletteFade();
    CpuFill16(RGB_BLACK, gPlttBufferUnfaded, PLTT_SIZE);
    CpuFill16(RGB_BLACK, gPlttBufferFaded, PLTT_SIZE);

    SetGpuReg(REG_OFFSET_WIN0H, WIN_RANGE(0, DISPLAY_WIDTH));
    SetGpuReg(REG_OFFSET_WIN0V, WIN_RANGE(BAR_TOP, BAR_BOTTOM));
    SetGpuReg(REG_OFFSET_WININ, WININ_WIN0_BG_ALL | WININ_WIN0_OBJ | WININ_WIN0_CLR);
    SetGpuReg(REG_OFFSET_WINOUT, 0);

    memset(&sMovie, 0, sizeof(sMovie));
    sMovie.shot = NO_SHOT;
    sMovie.startTime = gMain.vblankCounter1;
    LoadCompressedSpriteSheet(&sSpriteSheets[0]);
    LoadCompressedSpriteSheet(&sSpriteSheets[1]);
    for (u32 i = 0; i < GEM_COUNT; i++)
    {
        CpuCopy16(sGemPals[i], &gPlttBufferUnfaded[OBJ_PLTT_ID(i)], PLTT_SIZE_4BPP);
        sMovie.lightSprites[i] = CreateMovieSprite(&sSpriteTemplate_Light, 1 + i, i);
    }
    sMovie.gemSprite = CreateMovieSprite(&sSpriteTemplate_Gem, 0, 0);

    SetVBlankCallback(VBlankCB_Movie);
    EnableInterrupts(INTR_FLAG_VBLANK);
    gTasks[taskId].func = Task_RunMovie;
}
