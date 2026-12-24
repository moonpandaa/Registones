#include "global.h"
#include "battle.h"
#include "config/quickstart.h"
#include "quickstart.h"
#include "title_screen.h"
#include "sprite.h"
#include "gba/m4a_internal.h"
#include "clear_save_data_menu.h"
#include "decompress.h"
#include "event_data.h"
#include "intro.h"
#include "m4a.h"
#include "main.h"
#include "main_menu.h"
#include "palette.h"
#include "reset_rtc_screen.h"
#include "berry_fix_program.h"
#include "sound.h"
#include "sprite.h"
#include "task.h"
#include "scanline_effect.h"
#include "gpu_regs.h"
#include "trig.h"
#include "graphics.h"
#include "constants/rgb.h"
#include "constants/songs.h"

enum {
    TAG_VERSION = 1000,
    TAG_PRESS_START_COPYRIGHT,
    TAG_REGIMON,
    TAG_STONE_GLOW,
    TAG_STAR,
    TAG_SHOOTING_STAR,
    TAG_STONE, // One palette tag per stone, so this has to stay last
};

#define VERSION_BANNER_RIGHT_TILEOFFSET 64
#define VERSION_BANNER_LEFT_X 88
#define VERSION_BANNER_RIGHT_X 152
#define VERSION_BANNER_Y 65
#define START_BANNER_X 128
#define START_BANNER_Y 153

// Where the Pokémon logo comes to rest
#define LOGO_X 35
#define LOGO_Y 2

// The six stones circle Regimon on an ellipse, so they read as passing behind and in front of him
#define NUM_STONES 6
#define REGIMON_X 121
#define REGIMON_Y 112
#define ORBIT_X 120
#define ORBIT_Y 112
#define ORBIT_RADIUS_X 47
#define ORBIT_RADIUS_Y 24
// 0x10000 is one lap. The glow repeats within the 1024 frames (17 seconds) a lap takes,
// so the whole screen loops seamlessly every time the first stone is back at the top.
#define ORBIT_SPEED 64
#define ORBIT_START 0xC000 // The top

// When nobody presses anything, the movie starts again. The song repeats forever, so this is once through it (Thanatos has crossed twice)
#define IDLE_TIME 3640 // 61 seconds

// Every THANATOS_PERIOD frames, Thanatos crosses the screen behind the logo. The layer he is painted on is 512 pixels wide
// with him in the middle (scripts/title_thanatos.py). The period has to be a power of two, so the counter can wrap around.
#define THANATOS_PERIOD 2048 // 34 seconds
#define THANATOS_ENTERS 480 // The first time is after 8 seconds
#define THANATOS_CROSSING 840 // 14 seconds
#define THANATOS_LAYER_X 256
#define THANATOS_START_X (-96)
#define THANATOS_END_X (DISPLAY_WIDTH + 96)

#define CLEAR_SAVE_BUTTON_COMBO (B_BUTTON | SELECT_BUTTON | DPAD_UP)
#define RESET_RTC_BUTTON_COMBO (B_BUTTON | SELECT_BUTTON | DPAD_LEFT)
#define BERRY_UPDATE_BUTTON_COMBO (B_BUTTON | SELECT_BUTTON)
#define A_B_START_SELECT (A_BUTTON | B_BUTTON | START_BUTTON | SELECT_BUTTON)

static void MainCB2(void);
static void Task_TitleScreen(u8);
static void CB2_GoToMainMenu(void);
static void CB2_GoToClearSaveDataScreen(void);
static void CB2_GoToResetRtcScreen(void);
static void CB2_GoToBerryFixScreen(void);
static void CB2_GoToCopyrightScreen(void);
static void SendThanatosAcross(u32);

static void SpriteCB_PressStartCopyrightBanner(struct Sprite *sprite);
static void SpriteCB_TitleRegimon(struct Sprite *sprite);
static void SpriteCB_TitleStone(struct Sprite *sprite);
static void SpriteCB_TitleStar(struct Sprite *sprite);
static void SpriteCB_ShootingStar(struct Sprite *sprite);

// const rom data
static const u16 sUnusedUnknownPal[] = INCGFX_U16("graphics/title_screen/unused.pal", ".gbapal");

static const u32 sTitleScreenBgGfx[] = INCGFX_U32("graphics/title_screen/registones_bg.png", ".4bpp.smol");
static const u32 sTitleScreenSkyTilemap[] = INCGFX_U32("graphics/title_screen/registones_sky.bin", ".smolTM");
static const u32 sTitleScreenFacesTilemap[] = INCGFX_U32("graphics/title_screen/registones_faces.bin", ".smolTM");
static const u16 sTitleScreenBgPal[] = INCGFX_U16("graphics/title_screen/registones_bg.pal", ".gbapal");
static const u32 sTitleScreenVersionGfx[] = INCGFX_U32("graphics/title_screen/registones_version.png", ".8bpp.smol", "-mwidth 8 -mheight 4");
static const u16 sTitleScreenVersionPal[] = INCGFX_U16("graphics/title_screen/registones_version.png", ".gbapal");
static const u32 sTitleScreenRegimonGfx[] = INCGFX_U32("graphics/title_screen/registones_regimon.png", ".4bpp.smol");
static const u16 sTitleScreenRegimonPal[] = INCGFX_U16("graphics/title_screen/registones_regimon.png", ".gbapal");
static const u32 sTitleScreenStoneGfx[] = INCGFX_U32("graphics/title_screen/registones_stone.png", ".4bpp.smol");
static const u32 sTitleScreenStoneGlowGfx[] = INCGFX_U32("graphics/title_screen/registones_glow.png", ".4bpp.smol");
static const u32 sTitleScreenStarGfx[] = INCGFX_U32("graphics/title_screen/registones_star.png", ".4bpp.smol");
static const u32 sTitleScreenShootingStarGfx[] = INCGFX_U32("graphics/title_screen/registones_shooting_star.png", ".4bpp.smol");
static const u16 sTitleScreenStarPal[] = INCGFX_U16("graphics/title_screen/registones_star.png", ".gbapal");
static const u16 sTitleScreenMindPal[] = INCGFX_U16("graphics/title_screen/registones_stone_mind.pal", ".gbapal");
static const u16 sTitleScreenTimePal[] = INCGFX_U16("graphics/title_screen/registones_stone_time.pal", ".gbapal");
static const u16 sTitleScreenPowerPal[] = INCGFX_U16("graphics/title_screen/registones_stone_power.pal", ".gbapal");
static const u16 sTitleScreenSpacePal[] = INCGFX_U16("graphics/title_screen/registones_stone_space.pal", ".gbapal");
static const u16 sTitleScreenRealityPal[] = INCGFX_U16("graphics/title_screen/registones_stone_reality.pal", ".gbapal");
static const u16 sTitleScreenSoulPal[] = INCGFX_U16("graphics/title_screen/registones_stone_soul.pal", ".gbapal");



// Used to blend "Emerald Version" as it passes over over the Pokémon banner.
// Also used by the intro to blend the Game Freak name/logo in and out as they appear and disappear
const u16 gTitleScreenAlphaBlend[64] =
{
    BLDALPHA_BLEND(16, 0),
    BLDALPHA_BLEND(16, 1),
    BLDALPHA_BLEND(16, 2),
    BLDALPHA_BLEND(16, 3),
    BLDALPHA_BLEND(16, 4),
    BLDALPHA_BLEND(16, 5),
    BLDALPHA_BLEND(16, 6),
    BLDALPHA_BLEND(16, 7),
    BLDALPHA_BLEND(16, 8),
    BLDALPHA_BLEND(16, 9),
    BLDALPHA_BLEND(16, 10),
    BLDALPHA_BLEND(16, 11),
    BLDALPHA_BLEND(16, 12),
    BLDALPHA_BLEND(16, 13),
    BLDALPHA_BLEND(16, 14),
    BLDALPHA_BLEND(16, 15),
    BLDALPHA_BLEND(15, 16),
    BLDALPHA_BLEND(14, 16),
    BLDALPHA_BLEND(13, 16),
    BLDALPHA_BLEND(12, 16),
    BLDALPHA_BLEND(11, 16),
    BLDALPHA_BLEND(10, 16),
    BLDALPHA_BLEND(9, 16),
    BLDALPHA_BLEND(8, 16),
    BLDALPHA_BLEND(7, 16),
    BLDALPHA_BLEND(6, 16),
    BLDALPHA_BLEND(5, 16),
    BLDALPHA_BLEND(4, 16),
    BLDALPHA_BLEND(3, 16),
    BLDALPHA_BLEND(2, 16),
    BLDALPHA_BLEND(1, 16),
    BLDALPHA_BLEND(0, 16),
    [32 ... 63] = BLDALPHA_BLEND(0, 16)
};

static const struct OamData sVersionBannerLeftOamData =
{
    .y = DISPLAY_HEIGHT,
    .affineMode = ST_OAM_AFFINE_OFF,
    .objMode = ST_OAM_OBJ_NORMAL,
    .mosaic = FALSE,
    .bpp = ST_OAM_8BPP,
    .shape = SPRITE_SHAPE(64x32),
    .x = 0,
    .matrixNum = 0,
    .size = SPRITE_SIZE(64x32),
    .tileNum = 0,
    .priority = 0,
    .paletteNum = 0,
    .affineParam = 0,
};

static const struct OamData sVersionBannerRightOamData =
{
    .y = DISPLAY_HEIGHT,
    .affineMode = ST_OAM_AFFINE_OFF,
    .objMode = ST_OAM_OBJ_NORMAL,
    .mosaic = FALSE,
    .bpp = ST_OAM_8BPP,
    .shape = SPRITE_SHAPE(64x32),
    .x = 0,
    .matrixNum = 0,
    .size = SPRITE_SIZE(64x32),
    .tileNum = 0,
    .priority = 0,
    .paletteNum = 0,
    .affineParam = 0,
};

static const union AnimCmd sVersionBannerLeftAnimSequence[] =
{
    ANIMCMD_FRAME(0, 30),
    ANIMCMD_END,
};

static const union AnimCmd sVersionBannerRightAnimSequence[] =
{
    ANIMCMD_FRAME(VERSION_BANNER_RIGHT_TILEOFFSET, 30),
    ANIMCMD_END,
};

static const union AnimCmd *const sVersionBannerLeftAnimTable[] =
{
    sVersionBannerLeftAnimSequence,
};

static const union AnimCmd *const sVersionBannerRightAnimTable[] =
{
    sVersionBannerRightAnimSequence,
};

static const struct SpriteTemplate sVersionBannerLeftSpriteTemplate =
{
    .tileTag = TAG_VERSION,
    .paletteTag = TAG_VERSION,
    .oam = &sVersionBannerLeftOamData,
    .anims = sVersionBannerLeftAnimTable,
    .callback = SpriteCallbackDummy,
};

static const struct SpriteTemplate sVersionBannerRightSpriteTemplate =
{
    .tileTag = TAG_VERSION,
    .paletteTag = TAG_VERSION,
    .oam = &sVersionBannerRightOamData,
    .anims = sVersionBannerRightAnimTable,
    .callback = SpriteCallbackDummy,
};

static const struct CompressedSpriteSheet sSpriteSheet_Version[] =
{
    {
        .data = sTitleScreenVersionGfx,
        .size = 0x1000,
        .tag = TAG_VERSION
    },
    {},
};

static const struct OamData sOamData_CopyrightBanner =
{
    .y = DISPLAY_HEIGHT,
    .affineMode = ST_OAM_AFFINE_OFF,
    .objMode = ST_OAM_OBJ_NORMAL,
    .mosaic = FALSE,
    .bpp = ST_OAM_4BPP,
    .shape = SPRITE_SHAPE(32x8),
    .x = 0,
    .matrixNum = 0,
    .size = SPRITE_SIZE(32x8),
    .tileNum = 0,
    .priority = 0,
    .paletteNum = 0,
    .affineParam = 0,
};

static const union AnimCmd sAnim_PressStart_0[] =
{
    ANIMCMD_FRAME(1, 4),
    ANIMCMD_END,
};
static const union AnimCmd sAnim_PressStart_1[] =
{
    ANIMCMD_FRAME(5, 4),
    ANIMCMD_END,
};
static const union AnimCmd sAnim_PressStart_2[] =
{
    ANIMCMD_FRAME(9, 4),
    ANIMCMD_END,
};
static const union AnimCmd sAnim_PressStart_3[] =
{
    ANIMCMD_FRAME(13, 4),
    ANIMCMD_END,
};
static const union AnimCmd sAnim_PressStart_4[] =
{
    ANIMCMD_FRAME(17, 4),
    ANIMCMD_END,
};
static const union AnimCmd sAnim_Copyright_0[] =
{
    ANIMCMD_FRAME(21, 4),
    ANIMCMD_END,
};
static const union AnimCmd sAnim_Copyright_1[] =
{
    ANIMCMD_FRAME(25, 4),
    ANIMCMD_END,
};
static const union AnimCmd sAnim_Copyright_2[] =
{
    ANIMCMD_FRAME(29, 4),
    ANIMCMD_END,
};
static const union AnimCmd sAnim_Copyright_3[] =
{
    ANIMCMD_FRAME(33, 4),
    ANIMCMD_END,
};
static const union AnimCmd sAnim_Copyright_4[] =
{
    ANIMCMD_FRAME(37, 4),
    ANIMCMD_END,
};

// The "Press Start" and copyright graphics are each 5 32x8 segments long
#define NUM_PRESS_START_FRAMES 5
#define NUM_COPYRIGHT_FRAMES 5

static const union AnimCmd *const sStartCopyrightBannerAnimTable[NUM_PRESS_START_FRAMES + NUM_COPYRIGHT_FRAMES] =
{
    sAnim_PressStart_0,
    sAnim_PressStart_1,
    sAnim_PressStart_2,
    sAnim_PressStart_3,
    sAnim_PressStart_4,
    [NUM_PRESS_START_FRAMES] =
    sAnim_Copyright_0,
    sAnim_Copyright_1,
    sAnim_Copyright_2,
    sAnim_Copyright_3,
    sAnim_Copyright_4,
};

static const struct SpriteTemplate sStartCopyrightBannerSpriteTemplate =
{
    .tileTag = TAG_PRESS_START_COPYRIGHT,
    .paletteTag = TAG_PRESS_START_COPYRIGHT,
    .oam = &sOamData_CopyrightBanner,
    .anims = sStartCopyrightBannerAnimTable,
    .callback = SpriteCB_PressStartCopyrightBanner,
};

static const struct CompressedSpriteSheet sSpriteSheet_PressStart[] =
{
    {
        .data = gTitleScreenPressStartGfx,
        .size = 0x520,
        .tag = TAG_PRESS_START_COPYRIGHT
    },
    {},
};

static const struct SpritePalette sSpritePalette_PressStart[] =
{
    {
        .data = gTitleScreenPressStartPal,
        .tag = TAG_PRESS_START_COPYRIGHT
    },
    {},
};

static const struct OamData sOamData_TitleRegimon =
{
    .shape = SPRITE_SHAPE(64x64),
    .size = SPRITE_SIZE(64x64),
};

static const struct OamData sOamData_TitleStone =
{
    .shape = SPRITE_SHAPE(16x32),
    .size = SPRITE_SIZE(16x32),
};

static const struct OamData sOamData_TitleStoneGlow =
{
    .objMode = ST_OAM_OBJ_BLEND,
    .shape = SPRITE_SHAPE(32x32),
    .size = SPRITE_SIZE(32x32),
};

// Anim number = how close the stone is: far, middle, near
static const union AnimCmd sAnim_TitleStoneFar[] = { ANIMCMD_FRAME(0, 1), ANIMCMD_END };
static const union AnimCmd sAnim_TitleStoneMiddle[] = { ANIMCMD_FRAME(8, 1), ANIMCMD_END };
static const union AnimCmd sAnim_TitleStoneNear[] = { ANIMCMD_FRAME(16, 1), ANIMCMD_END };
static const union AnimCmd *const sAnims_TitleStone[] = { sAnim_TitleStoneFar, sAnim_TitleStoneMiddle, sAnim_TitleStoneNear };

static const union AnimCmd sAnim_TitleStoneGlowFar[] = { ANIMCMD_FRAME(0, 1), ANIMCMD_END };
static const union AnimCmd sAnim_TitleStoneGlowMiddle[] = { ANIMCMD_FRAME(16, 1), ANIMCMD_END };
static const union AnimCmd sAnim_TitleStoneGlowNear[] = { ANIMCMD_FRAME(32, 1), ANIMCMD_END };
static const union AnimCmd *const sAnims_TitleStoneGlow[] = { sAnim_TitleStoneGlowFar, sAnim_TitleStoneGlowMiddle, sAnim_TitleStoneGlowNear };

static const struct CompressedSpriteSheet sSpriteSheets_Registones[] =
{
    { sTitleScreenRegimonGfx, 0x800, TAG_REGIMON },
    { sTitleScreenStoneGfx, 0x300, TAG_STONE },
    { sTitleScreenStoneGlowGfx, 0x600, TAG_STONE_GLOW },
    { sTitleScreenStarGfx, 0x80, TAG_STAR },
    { sTitleScreenShootingStarGfx, 0x200, TAG_SHOOTING_STAR },
};

static const struct SpritePalette sSpritePalettes_Registones[] =
{
    { sTitleScreenRegimonPal, TAG_REGIMON },
    { sTitleScreenStarPal, TAG_STAR },
    { sTitleScreenMindPal, TAG_STONE + 0 },
    { sTitleScreenTimePal, TAG_STONE + 1 },
    { sTitleScreenPowerPal, TAG_STONE + 2 },
    { sTitleScreenSpacePal, TAG_STONE + 3 },
    { sTitleScreenRealityPal, TAG_STONE + 4 },
    { sTitleScreenSoulPal, TAG_STONE + 5 },
};

// Priority 3 puts the stars in front of the sky, but behind the faces and the logo
static const struct OamData sOamData_TitleStar =
{
    .shape = SPRITE_SHAPE(8x8),
    .size = SPRITE_SIZE(8x8),
    .priority = 3,
};

static const struct OamData sOamData_ShootingStar =
{
    .shape = SPRITE_SHAPE(32x32),
    .size = SPRITE_SIZE(32x32),
    .priority = 3,
};

static const union AnimCmd sAnim_TitleStarFaint[] = { ANIMCMD_FRAME(0, 1), ANIMCMD_END };
static const union AnimCmd sAnim_TitleStarSoft[] = { ANIMCMD_FRAME(1, 1), ANIMCMD_END };
static const union AnimCmd sAnim_TitleStarBright[] = { ANIMCMD_FRAME(2, 1), ANIMCMD_END };
static const union AnimCmd sAnim_TitleStarSparkle[] = { ANIMCMD_FRAME(3, 1), ANIMCMD_END };
static const union AnimCmd *const sAnims_TitleStar[] = { sAnim_TitleStarFaint, sAnim_TitleStarSoft, sAnim_TitleStarBright, sAnim_TitleStarSparkle };

static const struct SpriteTemplate sSpriteTemplate_TitleStar =
{
    .tileTag = TAG_STAR,
    .paletteTag = TAG_STAR,
    .oam = &sOamData_TitleStar,
    .anims = sAnims_TitleStar,
    .callback = SpriteCB_TitleStar,
};

static const struct SpriteTemplate sSpriteTemplate_ShootingStar =
{
    .tileTag = TAG_SHOOTING_STAR,
    .paletteTag = TAG_STAR,
    .oam = &sOamData_ShootingStar,
    .callback = SpriteCB_ShootingStar,
};

static const struct SpriteTemplate sSpriteTemplate_TitleRegimon =
{
    .tileTag = TAG_REGIMON,
    .paletteTag = TAG_REGIMON,
    .oam = &sOamData_TitleRegimon,
    .callback = SpriteCB_TitleRegimon,
};

#define tCounter data[0]

// Sprite data for SpriteCB_PressStartCopyrightBanner
#define sAnimate data[0]
#define sTimer   data[1]

static void SpriteCB_PressStartCopyrightBanner(struct Sprite *sprite)
{
    if (sprite->sAnimate == TRUE)
    {
        // Alternate between hidden and shown every 16th frame
        if (++sprite->sTimer & 16)
            sprite->invisible = FALSE;
        else
            sprite->invisible = TRUE;
    }
    else
    {
        sprite->invisible = FALSE;
    }
}

static void CreatePressStartBanner(s16 x, s16 y)
{
    u8 i;
    u8 spriteId;

    x -= 64;
    for (i = 0; i < NUM_PRESS_START_FRAMES; i++, x += 32)
    {
        spriteId = CreateSprite(&sStartCopyrightBannerSpriteTemplate, x, y, 0);
        StartSpriteAnim(&gSprites[spriteId], i);
        gSprites[spriteId].sAnimate = TRUE;
    }
}

#undef sAnimate
#undef sTimer

// Regimon floats gently in the middle of the ring
#define sTimer data[0]

static void SpriteCB_TitleRegimon(struct Sprite *sprite)
{
    sprite->sTimer++;
    sprite->y2 = Sin((sprite->sTimer * 2) & 0xFF, 2);
}

#undef sTimer

#define sAngle  data[0]
#define sIsGlow data[1]

// gSineTable has 256 steps a lap, which looks jumpy at this speed, so fill in between them
static s32 SmoothSin(u16 angle)
{
    s32 from = gSineTable[angle >> 8];
    s32 to = gSineTable[(angle >> 8) + 1];

    return from + (((to - from) * (angle & 0xFF)) >> 8);
}

static void SpriteCB_TitleStone(struct Sprite *sprite)
{
    s32 depth, side;
    u32 size;

    sprite->sAngle += ORBIT_SPEED;
    depth = SmoothSin(sprite->sAngle); // -256 is behind Regimon, 256 is in front
    side = SmoothSin((u16)sprite->sAngle + 0x4000);
    sprite->x = ORBIT_X + ((side * ORBIT_RADIUS_X + 128) >> 8);
    sprite->y = ORBIT_Y + ((depth * ORBIT_RADIUS_Y + 128) >> 8);

    if (depth < -77)
        size = 0;
    else if (depth < 77)
        size = 1;
    else
        size = 2;
    StartSpriteAnimIfDifferent(sprite, size);

    if (!sprite->sIsGlow)
    {
        sprite->x++; // The gem is drawn one pixel left of the middle of its sprite
        sprite->subpriority = (depth < 0) ? 20 : 5;
    }
}

static void CreateRegimonAndStones(void)
{
    u32 i;
    u32 spriteId;

    CreateSprite(&sSpriteTemplate_TitleRegimon, REGIMON_X, REGIMON_Y, 10);
    for (i = 0; i < NUM_STONES; i++)
    {
        struct SpriteTemplate template =
        {
            .tileTag = TAG_STONE,
            .paletteTag = TAG_STONE + i,
            .oam = &sOamData_TitleStone,
            .anims = sAnims_TitleStone,
            .callback = SpriteCB_TitleStone,
        };

        spriteId = CreateSprite(&template, ORBIT_X, ORBIT_Y, 5);
        gSprites[spriteId].sAngle = ORBIT_START + i * (0x10000 / NUM_STONES);
        SpriteCB_TitleStone(&gSprites[spriteId]);

        // The glow blends with the background only, so it always stays behind everything else
        template.tileTag = TAG_STONE_GLOW;
        template.oam = &sOamData_TitleStoneGlow;
        template.anims = sAnims_TitleStoneGlow;
        spriteId = CreateSprite(&template, ORBIT_X, ORBIT_Y, 30);
        gSprites[spriteId].sAngle = ORBIT_START + i * (0x10000 / NUM_STONES);
        gSprites[spriteId].sIsGlow = TRUE;
        SpriteCB_TitleStone(&gSprites[spriteId]);
    }
}

#undef sAngle
#undef sIsGlow

// Stars twinkle once every 256 frames, each at its own moment. Big ones flare into a sparkle.
#define sTimer data[0]
#define sIsBig data[1]

static void SpriteCB_TitleStar(struct Sprite *sprite)
{
    u32 time = ++sprite->sTimer & 0xFF;
    u32 anim;

    if (time < 6 || (time >= 18 && time < 24))
        anim = sprite->sIsBig ? 2 : 1;
    else if (time < 18)
        anim = sprite->sIsBig ? 3 : 2;
    else if (time >= 150 && time < 190)
        anim = 0;
    else
        anim = sprite->sIsBig ? 1 : (sprite->x & 1);
    StartSpriteAnimIfDifferent(sprite, anim);
}

#undef sTimer
#undef sIsBig

// One shooting star every 512 frames, taking turns between the two sides of the logo
#define SHOOTING_STAR_FRAMES 512
#define SHOOTING_STAR_SPEED 3
#define sTimer data[0]

static void SpriteCB_ShootingStar(struct Sprite *sprite)
{
    static const struct Coords16 sStarts[] = { { 262, -14 }, { 92, -22 } };
    u32 time = ++sprite->sTimer & 0x3FF;
    u32 side = time / SHOOTING_STAR_FRAMES;
    s32 moved = (s32)(time % SHOOTING_STAR_FRAMES) - 200;

    sprite->invisible = (moved < 0 || moved > 45);
    sprite->x = sStarts[side].x - moved * SHOOTING_STAR_SPEED;
    sprite->y = sStarts[side].y + moved * SHOOTING_STAR_SPEED;
}

#undef sTimer

static void CreateStars(void)
{
    static const struct {
        u8 x;
        u8 y;
        bool8 isBig;
    } sStars[] =
    {
        { 6, 8, FALSE }, { 19, 14, TRUE }, { 31, 5, FALSE }, { 37, 37, FALSE }, { 50, 7, FALSE }, { 66, 3, TRUE },
        { 88, 8, FALSE }, { 107, 4, FALSE }, { 150, 6, TRUE }, { 168, 11, FALSE }, { 186, 5, FALSE }, { 205, 10, TRUE },
        { 219, 21, FALSE }, { 233, 7, FALSE }, { 209, 36, FALSE }, { 56, 58, FALSE }, { 47, 70, TRUE }, { 183, 72, FALSE },
        { 196, 62, TRUE }, { 72, 82, FALSE }, { 160, 84, FALSE },
    };
    u32 i;

    for (i = 0; i < ARRAY_COUNT(sStars); i++)
    {
        u32 spriteId = CreateSprite(&sSpriteTemplate_TitleStar, sStars[i].x, sStars[i].y, 40);

        gSprites[spriteId].data[0] = i * 97; // Scatters the twinkles
        gSprites[spriteId].data[1] = sStars[i].isBig;
    }
    CreateSprite(&sSpriteTemplate_ShootingStar, 0, 0, 39);
}

static void VBlankCB(void)
{
    ScanlineEffect_InitHBlankDmaTransfer();
    LoadOam();
    ProcessSpriteCopyRequests();
    TransferPlttBuffer();
}

void CB2_InitTitleScreen(void)
{
    if (IS_FRLG)
    {
        CB2_InitTitleScreenFrlg();
        return;
    }
    switch (gMain.state)
    {
    default:
    case 0:
        SetVBlankCallback(NULL);
        SetGpuReg(REG_OFFSET_BLDCNT, 0);
        SetGpuReg(REG_OFFSET_BLDALPHA, 0);
        SetGpuReg(REG_OFFSET_BLDY, 0);
        *((u16 *)PLTT) = RGB_WHITE;
        SetGpuReg(REG_OFFSET_DISPCNT, 0);
        SetGpuReg(REG_OFFSET_BG2CNT, 0);
        SetGpuReg(REG_OFFSET_BG1CNT, 0);
        SetGpuReg(REG_OFFSET_BG0CNT, 0);
        SetGpuReg(REG_OFFSET_BG2HOFS, 0);
        SetGpuReg(REG_OFFSET_BG2VOFS, 0);
        SetGpuReg(REG_OFFSET_BG1HOFS, 0);
        SetGpuReg(REG_OFFSET_BG1VOFS, 0);
        SetGpuReg(REG_OFFSET_BG0HOFS, 0);
        SetGpuReg(REG_OFFSET_BG0VOFS, 0);
        DmaFill16(3, 0, (void *)VRAM, VRAM_SIZE);
        DmaFill32(3, 0, (void *)OAM, OAM_SIZE);
        DmaFill16(3, 0, (void *)(PLTT + 2), PLTT_SIZE - 2);
        ResetPaletteFade();
        gMain.state = 1;
        break;
    case 1:
        // bg2
        DecompressDataWithHeaderVram(gTitleScreenPokemonLogoGfx, (void *)(BG_CHAR_ADDR(0)));
        DecompressDataWithHeaderVram(gTitleScreenPokemonLogoTilemap, (void *)(BG_SCREEN_ADDR(9)));
        LoadPalette(gTitleScreenBgPalettes, BG_PLTT_ID(0), 14 * PLTT_SIZE_4BPP);
        // bg0 is the sky, bg1 is Thanatos
        DecompressDataWithHeaderVram(sTitleScreenBgGfx, (void *)(BG_CHAR_ADDR(2)));
        DecompressDataWithHeaderVram(sTitleScreenSkyTilemap, (void *)(BG_SCREEN_ADDR(26)));
        DecompressDataWithHeaderVram(sTitleScreenFacesTilemap, (void *)(BG_SCREEN_ADDR(27)));
        LoadPalette(sTitleScreenBgPal, BG_PLTT_ID(14), 2 * PLTT_SIZE_4BPP);
        ScanlineEffect_Stop();
        ResetTasks();
        ResetSpriteData();
        FreeAllSpritePalettes();
        gReservedSpritePaletteCount = 1; // The version banner
        LoadCompressedSpriteSheet(&sSpriteSheet_Version[0]);
        LoadCompressedSpriteSheet(&sSpriteSheet_PressStart[0]);
        for (u32 i = 0; i < ARRAY_COUNT(sSpriteSheets_Registones); i++)
            LoadCompressedSpriteSheet(&sSpriteSheets_Registones[i]);
        LoadPalette(sTitleScreenVersionPal, OBJ_PLTT_ID(0), PLTT_SIZE_4BPP);
        LoadSpritePalette(&sSpritePalette_PressStart[0]);
        for (u32 i = 0; i < ARRAY_COUNT(sSpritePalettes_Registones); i++)
            LoadSpritePalette(&sSpritePalettes_Registones[i]);
        gMain.state = 2;
        break;
    case 2:
        CreateTask(Task_TitleScreen, 0);
        CreateSprite(&sVersionBannerLeftSpriteTemplate, VERSION_BANNER_LEFT_X, VERSION_BANNER_Y, 0);
        CreateSprite(&sVersionBannerRightSpriteTemplate, VERSION_BANNER_RIGHT_X, VERSION_BANNER_Y, 0);
        CreatePressStartBanner(START_BANNER_X, START_BANNER_Y);
        CreateRegimonAndStones();
        CreateStars();
        if (QUICKSTART && QUICKSTART_HUD)
            CreateQuickstartHud();
        gMain.state = 3;
        break;
    case 3:
        BeginNormalPaletteFade(PALETTES_ALL, 1, 16, 0, RGB_WHITEALPHA);
        SetVBlankCallback(VBlankCB);
        gMain.state = 4;
        break;
    case 4:
        PanFadeAndZoomScreen(DISPLAY_WIDTH / 2, DISPLAY_HEIGHT / 2, 0x100, 0);
        SetGpuReg(REG_OFFSET_BG2X_L, -LOGO_X * 256);
        SetGpuReg(REG_OFFSET_BG2X_H, -1);
        SetGpuReg(REG_OFFSET_BG2Y_L, LOGO_Y * 256);
        SetGpuReg(REG_OFFSET_BG2Y_H, 0);
        SetGpuReg(REG_OFFSET_BG1HOFS, THANATOS_LAYER_X - THANATOS_START_X);
        SetGpuReg(REG_OFFSET_WININ, 0);
        SetGpuReg(REG_OFFSET_WINOUT, 0);
        // Only the stones' glow sprites blend
        SetGpuReg(REG_OFFSET_BLDCNT, BLDCNT_TGT2_BG0 | BLDCNT_TGT2_BG1 | BLDCNT_TGT2_BD);
        SetGpuReg(REG_OFFSET_BLDALPHA, BLDALPHA_BLEND(8, 16));
        SetGpuReg(REG_OFFSET_BLDY, 0);
        SetGpuReg(REG_OFFSET_BG0CNT, BGCNT_PRIORITY(3) | BGCNT_CHARBASE(2) | BGCNT_SCREENBASE(26) | BGCNT_16COLOR | BGCNT_TXT256x256);
        SetGpuReg(REG_OFFSET_BG1CNT, BGCNT_PRIORITY(2) | BGCNT_CHARBASE(2) | BGCNT_SCREENBASE(27) | BGCNT_16COLOR | BGCNT_TXT512x256);
        SetGpuReg(REG_OFFSET_BG2CNT, BGCNT_PRIORITY(1) | BGCNT_CHARBASE(0) | BGCNT_SCREENBASE(9) | BGCNT_256COLOR | BGCNT_AFF256x256);
        EnableInterrupts(INTR_FLAG_VBLANK);
        SetGpuReg(REG_OFFSET_DISPCNT, DISPCNT_MODE_1
                                    | DISPCNT_OBJ_1D_MAP
                                    | DISPCNT_BG0_ON
                                    | DISPCNT_BG1_ON
                                    | DISPCNT_BG2_ON
                                    | DISPCNT_OBJ_ON);
        m4aSongNumStart(MUS_RS_TITLE);
        SetMainCallback2(MainCB2);
        break;
    }
}

static void MainCB2(void)
{
    RunTasks();
    AnimateSprites();
    BuildOamBuffer();
    UpdatePaletteFade();
}

// Animate the stones and the eyes, and process main title screen input
static void Task_TitleScreen(u8 taskId)
{
    if (QUICKSTART && JOY_HELD(QUICKSTART_BUTTONS) == QUICKSTART_BUTTONS)
        Quickstart();

    // Let the fade in finish first, or the fade out below would be ignored
    if (gPaletteFade.active)
        return;

    if (JOY_NEW(A_BUTTON) || JOY_NEW(START_BUTTON))
    {
        FadeOutBGM(4);
        BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_WHITEALPHA);
        SetMainCallback2(CB2_GoToMainMenu);
    }
    else if (JOY_HELD(CLEAR_SAVE_BUTTON_COMBO) == CLEAR_SAVE_BUTTON_COMBO)
    {
        SetMainCallback2(CB2_GoToClearSaveDataScreen);
    }
    else if (JOY_HELD(RESET_RTC_BUTTON_COMBO) == RESET_RTC_BUTTON_COMBO
      && CanResetRTC() == TRUE)
    {
        FadeOutBGM(4);
        BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
        SetMainCallback2(CB2_GoToResetRtcScreen);
    }
    else if (JOY_HELD(BERRY_UPDATE_BUTTON_COMBO) == BERRY_UPDATE_BUTTON_COMBO)
    {
        FadeOutBGM(4);
        BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
        SetMainCallback2(CB2_GoToBerryFixScreen);
    }
    else
    {
        u32 glow = 8 + Sin(++gTasks[taskId].tCounter * 2 & 0xFF, 4);

        SetGpuReg(REG_OFFSET_BLDALPHA, BLDALPHA_BLEND(glow, 16));
        SendThanatosAcross((u16)gTasks[taskId].tCounter);
        if (gTasks[taskId].tCounter >= IDLE_TIME)
        {
            FadeOutBGM(4);
            BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_WHITEALPHA);
            SetMainCallback2(CB2_GoToCopyrightScreen);
        }
    }
}

static void CB2_GoToMainMenu(void)
{
    if (!UpdatePaletteFade())
        SetMainCallback2(CB2_InitMainMenu);
}

static void CB2_GoToCopyrightScreen(void)
{
    if (!UpdatePaletteFade())
        SetMainCallback2(CB2_InitCopyrightScreenAfterTitleScreen);
}

static void CB2_GoToClearSaveDataScreen(void)
{
    if (!UpdatePaletteFade())
        SetMainCallback2(CB2_InitClearSaveDataScreen);
}

static void CB2_GoToResetRtcScreen(void)
{
    if (!UpdatePaletteFade())
        SetMainCallback2(CB2_InitResetRtcScreen);
}

static void CB2_GoToBerryFixScreen(void)
{
    if (!UpdatePaletteFade())
    {
        m4aMPlayAllStop();
        SetMainCallback2(CB2_InitBerryFixProgram);
    }
}

// He is almost black. Only when he passes the stones do his eyes open.
static void SendThanatosAcross(u32 frame)
{
    static const struct {
        u8 palSlot;
        u16 lit;
        u16 unlit;
    } sEyeColors[] =
    {
        { 12, RGB(31, 30, 25), RGB(0, 0, 0) }, // Eye
        { 13, RGB(28, 12, 5),  RGB(0, 0, 0) }, // Edge of the eye
        { 4,  RGB(9, 3, 4),    RGB(2, 0, 3) }, // Light it throws on his face
    };
    s32 x = THANATOS_START_X;
    s32 glow;
    u32 i;

    frame %= THANATOS_PERIOD;
    if (frame >= THANATOS_ENTERS && frame < THANATOS_ENTERS + THANATOS_CROSSING)
        x += (s32)(frame - THANATOS_ENTERS) * (THANATOS_END_X - THANATOS_START_X) / THANATOS_CROSSING;
    SetGpuReg(REG_OFFSET_BG1HOFS, (THANATOS_LAYER_X - x) & 0x1FF);

    if (frame % 4 != 0) // Change colors every 4th frame
        return;

    glow = (88 - abs(x - DISPLAY_WIDTH / 2)) / 3;
    glow = max(0, min(glow, 16));
    for (i = 0; i < ARRAY_COUNT(sEyeColors); i++)
    {
        u16 lit = sEyeColors[i].lit;
        u16 unlit = sEyeColors[i].unlit;
        u32 r = (GET_R(lit) * glow + GET_R(unlit) * (16 - glow)) / 16;
        u32 g = (GET_G(lit) * glow + GET_G(unlit) * (16 - glow)) / 16;
        u32 b = (GET_B(lit) * glow + GET_B(unlit) * (16 - glow)) / 16;
        u16 color = RGB(r, g, b);

        LoadPalette(&color, BG_PLTT_ID(14) + sEyeColors[i].palSlot, sizeof(color));
    }
}
