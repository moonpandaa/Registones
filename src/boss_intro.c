#include "global.h"
#include "battle.h"
#include "battle_setup.h"
#include "bg.h"
#include "boss_intro.h"
#include "data.h"
#include "decompress.h"
#include "dma3.h"
#include "gpu_regs.h"
#include "main.h"
#include "malloc.h"
#include "menu.h"
#include "overworld.h"
#include "palette.h"
#include "scanline_effect.h"
#include "sound.h"
#include "sprite.h"
#include "string_util.h"
#include "task.h"
#include "text.h"
#include "trig.h"
#include "window.h"
#include "constants/rgb.h"
#include "constants/songs.h"
#include "constants/trainers.h"

// Registones: big fights get an entrance.
//
// The card: the screen goes black, a slanted panel in the boss's color cuts in, the boss slides in as a silhouette,
// and then the name slams down and the lights go on. It is a scene of its own between the field and the battle, so it can use
// all of the video memory. Pictures: scripts/entrance/card.py
//
// The move: once the boss has walked into the battle, their picture plays a few extra frames, and then keeps breathing.
// Frames and steps: scripts/entrance/moves.py makes src/data/boss_intros.h

#include "data/boss_intros.h"

static const u32 sPanel_Gfx[] = INCGFX_U32("graphics/boss_intros/panel.png", ".4bpp.smol");
static const u16 sPanel_Map[] = INCBIN_U16("graphics/boss_intros/panel.bin");
static const u32 sVs_Gfx[] = INCGFX_U32("graphics/boss_intros/vs.png", ".4bpp");
// For the letters that come off the card. Pictures: scripts/entrance/card_fx.py
static const u32 sLetterV_Gfx[] = INCGFX_U32("graphics/boss_intros/vs_v.png", ".4bpp");
static const u32 sLetterS_Gfx[] = INCGFX_U32("graphics/boss_intros/vs_s.png", ".4bpp");
static const u32 sCrack_Gfx[] = INCGFX_U32("graphics/boss_intros/crack.png", ".4bpp.smol");
static const u16 sCrack_Pal[] = INCGFX_U16("graphics/boss_intros/crack.png", ".gbapal");
static const u16 sCrack1_Map[] = INCBIN_U16("graphics/boss_intros/crack1.bin");
static const u16 sCrack2_Map[] = INCBIN_U16("graphics/boss_intros/crack2.bin");
static const u32 sHex_Gfx[] = INCGFX_U32("graphics/boss_intros/hex.png", ".4bpp.smol");
static const u16 sHex_Map[] = INCBIN_U16("graphics/boss_intros/hex.bin");
static const u8 sHex_Order[] = INCBIN_U8("graphics/boss_intros/hex_order.bin"); // when every tile gets drawn, 255 for never
static const u32 sSpace_Gfx[] = INCGFX_U32("graphics/boss_intros/space.png", ".4bpp.smol");
static const u16 sSpace_Pal[] = INCGFX_U16("graphics/boss_intros/space.png", ".gbapal");
static const u16 sSpace_Map[] = INCBIN_U16("graphics/boss_intros/space.bin");

#define PORTRAIT_SIZE       128
#define PORTRAIT_TILES      (PORTRAIT_SIZE * PORTRAIT_SIZE / 64)
#define PORTRAIT_X          104
#define PORTRAIT_Y          6
#define PIC_SIZE            64

#define BAR_TOP             12 // in tiles
#define BAR_HEIGHT          7
#define BAR_TILE            1
#define VS_TILE             (BAR_TILE + 30 * BAR_HEIGHT)
#define GHOST_TILE          (VS_TILE + 8 * 6)
#define GHOST_WIDTH         16
#define GHOST_HEIGHT        4

#define BG_BAR              0
#define BG_PANEL            1
#define BG_GHOST            2
#define MAP_BAR             24
#define MAP_PANEL           26
#define MAP_GHOST           28
#define CHAR_EXTRA          2  // the cracks or space, on BG 3
#define MAP_EXTRA           30

// The timeline of the card, in frames
#define PANEL_IN    0
#define BOSS_IN     8
#define BAR_IN      26
#define SLAM        36
#define CARD_END    128
#define STORY_REST  36 // how long the last picture of a story stays
#define SHAKE_TIME  14

enum { PAL_GHOST, PAL_PANEL, PAL_BAR, PAL_VS, PAL_EXTRA };
enum { OBJ_PAL_BOSS, OBJ_PAL_SHADOW, OBJ_PAL_VS, OBJ_PAL_BAR };

// Letters that are sprites. The V and the S come first, then the name, then the title
#define LETTER_V            0
#define LETTER_S            1
#define NAME_LETTERS        7
#define TITLE_LETTERS       30
#define MAX_LETTERS         (2 + NAME_LETTERS + TITLE_LETTERS)
#define FIRST_LETTER_OAM    8
#define TILE_V              PORTRAIT_TILES
#define TILE_S              (TILE_V + 64)
#define TILE_NAME           (TILE_S + 64)
#define TILE_TITLE          (TILE_NAME + NAME_LETTERS * 16)

// Text colors on the bar
enum { BAR_CLEAR, BAR_BLACK, BAR_COLOR, BAR_WHITE, BAR_NAME_SHADOW, BAR_TITLE, BAR_TITLE_SHADOW };

struct CardLetter
{
    s16 x;      // the middle, in sixteenths of a pixel
    s16 y;
    u16 tile;
    u16 angle;
    u16 zoom;   // 0x100 is the normal size
    u8 size;    // 64 or 32 can turn; 8 is a small letter of 8x16
    u8 palette;
};

struct BossCard
{
    const struct BossIntro *boss;
    u8 pic[(PIC_SIZE + 2) * (PIC_SIZE + 2)];
    u32 tiles[PORTRAIT_TILES * 8];
    u32 compressed[PIC_SIZE * PIC_SIZE / 8];
    u16 colors[PLTT_SIZE / 2];       // what the screen looks like without the flash and the fade
    u16 timer;
    u16 passed;                      // frames since the last time: drawing the boss takes more than one
    u32 lastFrame;
    u16 barX;
    u16 panelX;
    u16 ghostX;
    s16 portraitX;
    s16 shakeY;
    u8 step;
    s8 stepTimer;
    u16 cardEnd;
    u8 shakeTimer;
    u8 gray:1;
    u8 newTiles:1;
    u8 space:1;
    u8 lettersOut:1;
    u8 thrown:1;
    u8 flash;
    u8 hex:1;
    u16 hexTimer;
    s8 fromX, fromY, toX, toY;       // the boss moves over the card
    u8 stepLength;
    u8 letterCount;
    u16 letterTimer;
    struct CardLetter letters[MAX_LETTERS];
    struct OamData oam[FIRST_LETTER_OAM + MAX_LETTERS];
};

static EWRAM_DATA struct BossCard *sCard = NULL;

static const struct BossIntro *GetBossIntro(u32 trainerId)
{
    u32 pic = GetTrainerPicFromId(trainerId);
    const struct BossIntro *found = NULL;

    for (u32 i = 0; i < ARRAY_COUNT(sBossIntros); i++)
    {
        if (sBossIntros[i].trainerId == trainerId)
            return &sBossIntros[i];
        if (sBossIntros[i].trainerId == 0 && sBossIntros[i].trainerPic == pic)
            found = &sBossIntros[i];
    }
    return found;
}

bool32 HasBossIntro(u32 trainerId)
{
    return trainerId != TRAINER_NONE && GetBossIntro(trainerId) != NULL && GetBossIntro(trainerId)->title != NULL;
}

// Colors

static u32 MixColor(u32 color, u32 with, u32 amount) // amount out of 16
{
    s32 r = GET_R(color), g = GET_G(color), b = GET_B(color);

    r += ((s32)GET_R(with) - r) * (s32)amount / 16;
    g += ((s32)GET_G(with) - g) * (s32)amount / 16;
    b += ((s32)GET_B(with) - b) * (s32)amount / 16;
    return RGB(r, g, b);
}

static void SetCardColors(void)
{
    u32 color = sCard->boss->color;
    u16 *panel = &sCard->colors[BG_PLTT_ID(PAL_PANEL)];
    u16 *bar = &sCard->colors[BG_PLTT_ID(PAL_BAR)];
    u16 *vs = &sCard->colors[BG_PLTT_ID(PAL_VS)];

    sCard->colors[0] = RGB(1, 1, 2);
    sCard->colors[BG_PLTT_ID(PAL_GHOST) + 1] = MixColor(RGB(1, 1, 2), color, 4);

    panel[1] = RGB_WHITE;
    panel[2] = RGB(1, 1, 2);
    panel[3] = color;
    panel[4] = MixColor(color, RGB_BLACK, 4);
    panel[5] = MixColor(color, RGB_BLACK, 9);
    memcpy(vs, panel, PLTT_SIZE_4BPP);
    vs[3] = MixColor(color, RGB_WHITE, 3);
    vs[8] = MixColor(color, RGB_WHITE, 9);

    bar[BAR_BLACK] = RGB(1, 1, 2);
    bar[BAR_COLOR] = MixColor(color, RGB_WHITE, 3);
    bar[BAR_WHITE] = RGB_WHITE;
    bar[BAR_NAME_SHADOW] = MixColor(color, RGB_BLACK, 4);
    bar[BAR_TITLE] = MixColor(color, RGB_WHITE, 9);
    bar[BAR_TITLE_SHADOW] = MixColor(color, RGB_BLACK, 10);

    // A silhouette until the lights go on
    for (u32 i = 0; i < 16; i++)
    {
        sCard->colors[OBJ_PLTT_ID(OBJ_PAL_BOSS) + i] = RGB(1, 1, 2);
        sCard->colors[OBJ_PLTT_ID(OBJ_PAL_SHADOW) + i] = MixColor(color, RGB_BLACK, 10);
    }
}

static void RunSpeedLines(void)
{
    u32 color = sCard->boss->color;

    for (u32 i = 0; i < 8; i++)
        sCard->colors[BG_PLTT_ID(PAL_PANEL) + 8 + (i - sCard->timer / 2) % 8] = MixColor(color, RGB_WHITE, 10 - i * 10 / 7);
}

// The boss, twice as big. Pixels that are only stretched look coarse, so corners are rounded off (the Scale2x rule)

static const struct BossFrame *GetCardSteps(void)
{
    return sCard->boss->cardSteps != NULL ? sCard->boss->cardSteps : sCard->boss->steps;
}

#define PIC_STRIDE (PIC_SIZE + 2) // with an empty border, so that nobody has to ask where the edge is

static void DrawPortrait(u32 frame)
{
    const struct BossIntro *boss = sCard->boss;
    const u32 *src = frame == 0 ? GetTrainerFrontPicData(boss->trainerPic) : boss->frames[frame - 1];

    DecompressDataWithHeaderWram(src, sCard->compressed);
    for (u32 y = 0; y < PIC_SIZE; y++)
    {
        const u32 *row = &sCard->compressed[y / 8 * 64 + y % 8];
        u8 *dst = &sCard->pic[(y + 1) * PIC_STRIDE + 1];

        for (u32 tile = 0; tile < PIC_SIZE / 8; tile++, row += 8, dst += 8)
        {
            u32 bits = *row;
            for (u32 x = 0; x < 8; x++, bits >>= 4)
                dst[x] = bits & 0xF;
        }
    }

    for (u32 y = 0; y < PIC_SIZE; y++)
    {
        const u8 *pic = &sCard->pic[(y + 1) * PIC_STRIDE + 1];
        // the picture is four sprites of 64x64, and every tile of the source is two by two tiles here
        u32 *dst = &sCard->tiles[(y / 32) * 128 * 8 + (y % 32 / 4) * 64 + (y % 4) * 2];

        for (u32 column = 0; column < PIC_SIZE / 4; column++, dst += 8)
        {
            u32 upper = 0, lower = 0;

            if (column == PIC_SIZE / 8)
                dst += 56 * 8; // the sprite on the right
            for (u32 shift = 0; shift < 32; shift += 8, pic++)
            {
                u32 p = pic[0];
                u32 up = pic[-PIC_STRIDE], down = pic[PIC_STRIDE], left = pic[-1], right = pic[1];

                if (up != down && left != right)
                {
                    upper |= ((left == up ? left : p) | (up == right ? right : p) << 4) << shift;
                    lower |= ((left == down ? left : p) | (down == right ? right : p) << 4) << shift;
                }
                else
                {
                    p |= p << 4;
                    upper |= p << shift;
                    lower |= p << shift;
                }
            }
            dst[0] = upper;
            dst[1] = lower;
        }
    }
    sCard->newTiles = TRUE;
}

static void PlacePortrait(void)
{
    s32 moveX = sCard->toX, moveY = sCard->toY;

    if (sCard->stepTimer > 0 && sCard->stepLength != 0)
    {
        moveX += (sCard->fromX - moveX) * sCard->stepTimer / sCard->stepLength;
        moveY += (sCard->fromY - moveY) * sCard->stepTimer / sCard->stepLength;
    }
    for (u32 i = 0; i < FIRST_LETTER_OAM; i++)
    {
        struct OamData *oam = &sCard->oam[i];
        bool32 shadow = i >= 4;
        s32 x = sCard->portraitX + moveX + (i % 2) * 64 + (shadow ? 7 : 0);
        s32 y = PORTRAIT_Y + moveY + sCard->shakeY + (i % 4 / 2) * 64 + (shadow ? 3 : 0);

        *oam = gDummyOamData;
        if (x >= DISPLAY_WIDTH || x <= -64 || y >= DISPLAY_HEIGHT || y <= -64 || (shadow && sCard->space))
            continue;
        oam->x = x;
        oam->y = y;
        oam->shape = SPRITE_SHAPE(64x64);
        oam->size = SPRITE_SIZE(64x64);
        oam->tileNum = i % 4 * 64;
        oam->priority = 2;
        oam->paletteNum = shadow ? OBJ_PAL_SHADOW : OBJ_PAL_BOSS;
    }
}

static void PlaceLetters(void)
{
    for (u32 i = 0; i < MAX_LETTERS; i++)
    {
        struct OamData *oam = &sCard->oam[FIRST_LETTER_OAM + i];
        const struct CardLetter *letter = &sCard->letters[i];
        bool32 turns = letter->size != 8;
        bool32 grows = letter->zoom > 0x100; // needs twice the room, which the hardware can't draw for many letters in one line
        s32 room = turns ? letter->size << grows : 16;
        s32 x = letter->x / 16 - (turns ? room / 2 : 4);
        s32 y = letter->y / 16 - room / 2 + sCard->shakeY;

        *oam = gDummyOamData;
        if (!sCard->lettersOut || i >= sCard->letterCount || x >= DISPLAY_WIDTH || x <= -room || y >= DISPLAY_HEIGHT || y <= -room)
            continue;
        oam->x = x;
        oam->y = y;
        oam->tileNum = letter->tile;
        oam->paletteNum = letter->palette;
        oam->priority = 0;
        if (turns)
        {
            oam->shape = SPRITE_SHAPE(64x64);
            oam->size = letter->size == 64 ? SPRITE_SIZE(64x64) : SPRITE_SIZE(32x32);
            oam->affineMode = grows ? ST_OAM_AFFINE_DOUBLE : ST_OAM_AFFINE_NORMAL;
            oam->matrixNum = i;
        }
        else
        {
            oam->shape = SPRITE_SHAPE(8x16);
            oam->size = SPRITE_SIZE(8x16);
        }
    }
    // The matrices live between the sprites, so they come last
    for (u32 i = 0; i < min(sCard->letterCount, 2 + NAME_LETTERS); i++)
    {
        struct ObjAffineSrcData src = {0x10000 / sCard->letters[i].zoom, 0x10000 / sCard->letters[i].zoom, sCard->letters[i].angle};

        ObjAffineSet(&src, &sCard->oam[i * 4].affineParam, 1, 8);
    }
    // All at once: the screen must never show half of it
    DmaCopy32(3, sCard->oam, gMain.oamBuffer, sizeof(sCard->oam));
}

// The text

static const struct BgTemplate sBgTemplates[] =
{
    {.bg = BG_BAR,   .charBaseIndex = 1, .mapBaseIndex = MAP_BAR,   .screenSize = 1, .priority = 1},
    {.bg = BG_PANEL, .charBaseIndex = 0, .mapBaseIndex = MAP_PANEL, .screenSize = 1, .priority = 2},
    {.bg = BG_GHOST, .charBaseIndex = 1, .mapBaseIndex = MAP_GHOST, .screenSize = 1, .priority = 3},
};

static const struct WindowTemplate sWindowTemplates[] =
{
    {.bg = BG_BAR, .tilemapLeft = 0, .tilemapTop = BAR_TOP, .width = 30, .height = BAR_HEIGHT, .paletteNum = PAL_BAR, .baseBlock = BAR_TILE},
    {.bg = BG_BAR, .tilemapLeft = 0, .tilemapTop = 0, .width = GHOST_WIDTH, .height = GHOST_HEIGHT, .paletteNum = PAL_GHOST, .baseBlock = GHOST_TILE},
    DUMMY_WIN_TEMPLATE
};

static void PrintName(u32 windowId, u32 x, u32 y, const u8 *colors)
{
    u8 text[TRAINER_NAME_LENGTH + 8];
    const u8 *name = GetTrainerNameFromId(TRAINER_BATTLE_PARAM.opponentA);
    u32 font = GetStringWidth(FONT_NORMAL, name, 0) * 2 > GHOST_WIDTH * 8 - 4 ? FONT_NARROW : FONT_NORMAL;

    text[0] = EXT_CTRL_CODE_BEGIN;
    text[1] = EXT_CTRL_CODE_HUGE;
    text[2] = 2; // from the left
    StringCopyN(&text[3], name, TRAINER_NAME_LENGTH + 1);
    text[ARRAY_COUNT(text) - 1] = EOS;
    AddTextPrinterParameterized4(windowId, font, x, y, 0, 0, colors, 0, text);
}

static u32 BarLine(u32 x) // the bar climbs a little
{
    return 6 - x / 40;
}

static void DrawText(void)
{
    static const u8 sTitleColors[] = {BAR_BLACK, BAR_TITLE, BAR_TITLE_SHADOW};
    static const u8 sNameColors[] = {BAR_BLACK, BAR_WHITE, BAR_NAME_SHADOW};
    static const u8 sGhostColors[] = {0, 1, 0};

    FillWindowPixelBuffer(0, PIXEL_FILL(BAR_CLEAR));
    for (u32 x = 0; x < DISPLAY_WIDTH; x++)
    {
        u32 top = BarLine(x);

        FillWindowPixelRect(0, PIXEL_FILL(BAR_BLACK), x, top, 1, 48);
        FillWindowPixelRect(0, PIXEL_FILL(BAR_COLOR), x, top + 1, 1, 2);
        FillWindowPixelRect(0, PIXEL_FILL(BAR_COLOR), x, top + 45, 1, 2);
    }
    AddTextPrinterParameterized4(0, FONT_SMALL, 12, 8, 0, 0, sTitleColors, 0, sCard->boss->title);
    PrintName(0, 10, sCard->boss->title[0] == EOS ? 14 : 21, sNameColors); // in the middle when there is no title
    FillWindowPixelBuffer(1, PIXEL_FILL(0));
    PrintName(1, 2, 0, sGhostColors);
}

static void AddLetter(s32 x, s32 y, u32 size, u32 tile, u32 palette)
{
    struct CardLetter *letter = &sCard->letters[sCard->letterCount++];

    letter->x = x * 16;
    letter->y = y * 16;
    letter->size = size;
    letter->tile = tile;
    letter->palette = palette;
    letter->zoom = 0x100;
}

// Copies tiles from the first window, which is 30 tiles wide
static void CopyWindowToObj(u32 left, u32 top, u32 width, u32 height, u32 tile)
{
    for (u32 y = 0; y < height; y++)
        CpuCopy32(gWindows[0].tileData + ((top + y) * 30 + left) * TILE_SIZE_4BPP, (void *)OBJ_VRAM0 + (tile + y * width) * TILE_SIZE_4BPP, width * TILE_SIZE_4BPP);
}

// Every letter of the card once more as a sprite, right on top of where it is printed
static void LoadLetters(void)
{
    static const u8 sTitleColors[] = {0, BAR_TITLE, BAR_TITLE_SHADOW};
    static const u8 sNameColors[] = {0, BAR_WHITE, BAR_NAME_SHADOW};
    const u8 *name = GetTrainerNameFromId(TRAINER_BATTLE_PARAM.opponentA);
    const u8 *title = sCard->boss->title;
    u8 text[] = {EXT_CTRL_CODE_BEGIN, EXT_CTRL_CODE_HUGE, 2, 0, EOS};
    u32 x;

    CpuCopy32(sLetterV_Gfx, (void *)OBJ_VRAM0 + TILE_V * TILE_SIZE_4BPP, 64 * TILE_SIZE_4BPP);
    CpuCopy32(sLetterS_Gfx, (void *)OBJ_VRAM0 + TILE_S * TILE_SIZE_4BPP, 64 * TILE_SIZE_4BPP);
    AddLetter(38, 53, 64, TILE_V, OBJ_PAL_VS);
    AddLetter(63, 56, 64, TILE_S, OBJ_PAL_VS);

    FillWindowPixelBuffer(0, PIXEL_FILL(0));
    x = 10;
    for (u32 i = 0; i < NAME_LETTERS && name[i] != EOS; i++)
    {
        text[3] = name[i];
        AddTextPrinterParameterized4(0, FONT_NORMAL, i * 32, 0, 0, 0, sNameColors, 0, text);
        AddLetter(x + 16, BAR_TOP * 8 + 21 + 16, 32, TILE_NAME + i * 16, OBJ_PAL_BAR);
        x += GetStringWidth(FONT_NORMAL, &text[3], 0) * 2;
    }
    x = 12;
    for (u32 i = 0; i < TITLE_LETTERS && title[i] != EOS; i++)
    {
        text[3] = title[i];
        AddTextPrinterParameterized4(0, FONT_SMALL, i * 8, 32, 0, 0, sTitleColors, 0, &text[3]);
        if (title[i] != CHAR_SPACE)
            AddLetter(x + 4, BAR_TOP * 8 + 8 + 8, 8, TILE_TITLE + i * 2, OBJ_PAL_BAR);
        x += GetStringWidth(FONT_SMALL, &text[3], 0);
    }
    for (u32 i = 0; i < NAME_LETTERS; i++)
        CopyWindowToObj(i * 4, 0, 4, 4, TILE_NAME + i * 16);
    for (u32 i = 0; i < TITLE_LETTERS; i++)
        CopyWindowToObj(i, 4, 1, 2, TILE_TITLE + i * 2);
}

static bool32 CardHasEffect(u32 effect)
{
    const struct BossFrame *steps = sCard->boss->cardSteps;

    for (u32 i = 0; steps != NULL && steps[i].frame != BOSS_LOOP; i++)
    {
        if (steps[i].effect == effect)
            return TRUE;
    }
    return FALSE;
}

static void LoadExtraMap(u32 mapBase, const u16 *src)
{
    u16 *map = (u16 *)BG_SCREEN_ADDR(mapBase);

    for (u32 i = 0; i < 32 * 32; i++)
        map[i] = src[i] | (PAL_EXTRA << 12);
}

static void LoadStory(void)
{
    if (CardHasEffect(CARD_HEX))
    {
        u32 color = sCard->boss->color;
        u16 *pal = &sCard->colors[BG_PLTT_ID(PAL_EXTRA)];

        DecompressDataWithHeaderVram(sHex_Gfx, (void *)BG_CHAR_ADDR(CHAR_EXTRA)); // the map stays empty until the hex is drawn
        pal[7] = MixColor(color, RGB_BLACK, 12);
        pal[8] = MixColor(color, RGB_WHITE, 13);
        return;
    }
    if (CardHasEffect(CARD_THROW))
    {
        DecompressDataWithHeaderVram(sCrack_Gfx, (void *)BG_CHAR_ADDR(CHAR_EXTRA));
        LoadExtraMap(MAP_EXTRA, sCrack1_Map);
        LoadExtraMap(MAP_EXTRA + 1, sCrack2_Map);
        CpuCopy16(sCrack_Pal, &sCard->colors[BG_PLTT_ID(PAL_EXTRA)], PLTT_SIZE_4BPP);
    }
    else if (CardHasEffect(CARD_SPACE))
    {
        DecompressDataWithHeaderVram(sSpace_Gfx, (void *)BG_CHAR_ADDR(CHAR_EXTRA));
        LoadExtraMap(MAP_EXTRA, sSpace_Map);
        CpuCopy16(sSpace_Pal, &sCard->colors[BG_PLTT_ID(PAL_EXTRA)], PLTT_SIZE_4BPP);
    }
    else
    {
        return;
    }
    CpuCopy16(&sCard->colors[BG_PLTT_ID(PAL_VS)], &sCard->colors[OBJ_PLTT_ID(OBJ_PAL_VS)], PLTT_SIZE_4BPP);
    CpuCopy16(&sCard->colors[BG_PLTT_ID(PAL_BAR)], &sCard->colors[OBJ_PLTT_ID(OBJ_PAL_BAR)], PLTT_SIZE_4BPP);
}

static void LoadCard(void)
{
    u16 *map;

    ScanlineEffect_Stop();
    CleanupOverworldWindowsAndTilemaps();
    SetGpuReg(REG_OFFSET_DISPCNT, 0);
    SetGpuReg(REG_OFFSET_BLDCNT, 0);
    SetGpuReg(REG_OFFSET_MOSAIC, 0);
    DmaFill16(3, 0, VRAM, VRAM_SIZE);
    ResetSpriteData();
    FreeAllSpritePalettes();
    ResetBgsAndClearDma3BusyFlags(0);
    InitBgsFromTemplates(0, sBgTemplates, ARRAY_COUNT(sBgTemplates));
    InitWindows(sWindowTemplates);
    DeactivateAllTextPrinters();

    if (CardHasEffect(CARD_THROW) || CardHasEffect(CARD_SPACE))
        LoadLetters(); // borrows the window of the text, so it comes first
    DrawText();
    CpuCopy32(gWindows[0].tileData, (void *)BG_CHAR_ADDR(1) + BAR_TILE * TILE_SIZE_4BPP, 30 * BAR_HEIGHT * TILE_SIZE_4BPP);
    CpuCopy32(gWindows[1].tileData, (void *)BG_CHAR_ADDR(1) + GHOST_TILE * TILE_SIZE_4BPP, GHOST_WIDTH * GHOST_HEIGHT * TILE_SIZE_4BPP);
    CpuCopy32(sVs_Gfx, (void *)BG_CHAR_ADDR(1) + VS_TILE * TILE_SIZE_4BPP, 8 * 6 * TILE_SIZE_4BPP);
    DecompressDataWithHeaderVram(sPanel_Gfx, (void *)BG_CHAR_ADDR(0));

    map = (u16 *)BG_SCREEN_ADDR(MAP_BAR);
    for (u32 i = 0; i < 30 * BAR_HEIGHT; i++)
        map[(BAR_TOP + i / 30) * 32 + i % 30] = (BAR_TILE + i) | (PAL_BAR << 12);
    map = (u16 *)BG_SCREEN_ADDR(MAP_PANEL);
    for (u32 i = 0; i < 32 * 20; i++)
        map[i] = sPanel_Map[i] | (PAL_PANEL << 12);
    map = (u16 *)BG_SCREEN_ADDR(MAP_GHOST);
    for (u32 y = 0; y < 32; y++)
    {
        for (u32 x = 0; x < 64; x++)
        {
            u32 column = (x + (y / GHOST_HEIGHT % 2) * GHOST_WIDTH / 2) % GHOST_WIDTH;
            map[(x / 32) * 32 * 32 + y * 32 + x % 32] = GHOST_TILE + y % GHOST_HEIGHT * GHOST_WIDTH + column;
        }
    }
    FreeAllWindowBuffers();

    SetCardColors();
    LoadStory();

    // Whoever has a story on the card slides in the way that story starts
    DrawPortrait(sCard->boss->cardSteps != NULL ? sCard->boss->cardSteps[0].frame : 0);
    CpuCopy32(sCard->tiles, (void *)OBJ_VRAM0, sizeof(sCard->tiles));
    sCard->newTiles = FALSE;
    sCard->panelX = sCard->barX = 256; // off the screen
    sCard->portraitX = DISPLAY_WIDTH;
    PlacePortrait();
    PlaceLetters();
    ShowBg(BG_BAR);
    ShowBg(BG_PANEL);
    ShowBg(BG_GHOST);
    SetGpuReg(REG_OFFSET_DISPCNT, DISPCNT_MODE_0 | DISPCNT_OBJ_1D_MAP | DISPCNT_BG0_ON | DISPCNT_BG1_ON | DISPCNT_BG2_ON | DISPCNT_OBJ_ON);
}

static void ShowVs(void)
{
    u16 *map = (u16 *)BG_SCREEN_ADDR(MAP_BAR);

    for (u32 i = 0; i < 8 * 6; i++)
        map[(4 + i / 8) * 32 + 2 + i % 8] = (VS_TILE + i) | (PAL_VS << 12);
}

static void HideVs(void)
{
    u16 *map = (u16 *)BG_SCREEN_ADDR(MAP_BAR);

    for (u32 i = 0; i < 8 * 6; i++)
        map[(4 + i / 8) * 32 + 2 + i % 8] = 0;
}

static void ShowExtraBg(u32 mapBase, u32 priority)
{
    SetGpuReg(REG_OFFSET_BG3CNT, BGCNT_PRIORITY(priority) | BGCNT_CHARBASE(CHAR_EXTRA) | BGCNT_16COLOR | BGCNT_SCREENBASE(mapBase) | BGCNT_TXT256x256);
    SetGpuRegBits(REG_OFFSET_DISPCNT, DISPCNT_BG3_ON);
}

// The V and the S on their way to the glass

#define THROW_PULL      26 // back towards the boss
#define THROW_FLY       9
#define THROW_SECOND    22 // the S comes this much later
#define THROW_STUCK     34 // then they start to slip

static void MoveThrownLetter(u32 index, s32 before, s32 now)
{
    static const s16 sStart[][2] = {{38, 53}, {63, 56}};
    static const s16 sPulled[][2] = {{104, 40}, {110, 66}};
    static const s16 sHit[][2] = {{72, 56}, {158, 74}}; // where the cracks start, see card_fx.py
    static const s16 sTilt[] = {-0xA00, 0xC00};
    struct CardLetter *letter = &sCard->letters[index];
    s32 x, y, zoom, tilt = 0;

    if (index == LETTER_S)
    {
        before -= THROW_SECOND;
        now -= THROW_SECOND;
    }
    if (now < 0)
    {
        x = sStart[index][0] + (sCard->timer & 2 ? 1 : -1);
        y = sStart[index][1] + (sCard->timer & 4 ? 1 : -1);
        zoom = 0x100;
    }
    else if (now < THROW_PULL)
    {
        x = sStart[index][0] + (sPulled[index][0] - sStart[index][0]) * now / THROW_PULL;
        y = sStart[index][1] + (sPulled[index][1] - sStart[index][1]) * now / THROW_PULL;
        zoom = 0x100 - 0x70 * now / THROW_PULL;
        tilt = sTilt[index] * 5 * now / THROW_PULL;
    }
    else if (now < THROW_PULL + THROW_FLY)
    {
        s32 t = now - THROW_PULL;

        x = sPulled[index][0] + (sHit[index][0] - sPulled[index][0]) * t / THROW_FLY;
        y = sPulled[index][1] + (sHit[index][1] - sPulled[index][1]) * t / THROW_FLY;
        zoom = 0x90 + (0x1F0 - 0x90) * t * t / (THROW_FLY * THROW_FLY);
        tilt = sTilt[index] * 5 - sTilt[index] * 4 * t / THROW_FLY;
    }
    else
    {
        s32 slip = max(now - THROW_PULL - THROW_FLY - THROW_STUCK, 0);

        x = sHit[index][0];
        y = sHit[index][1] + min(slip * slip / 40, 200);
        zoom = 0x1F0;
        tilt = sTilt[index] + sTilt[index] * slip / 30;
        if (before < THROW_PULL + THROW_FLY)
        {
            PlaySE(SE_ICE_BREAK);
            ShowExtraBg(MAP_EXTRA + (index == LETTER_S ? 1 : 0), 0);
            sCard->shakeTimer = SHAKE_TIME + 6;
            sCard->flash = 10;
        }
    }
    letter->x = x * 16;
    letter->y = y * 16;
    letter->zoom = zoom;
    letter->angle = tilt;
}

// Nothing has any weight. Everything leaves in its own direction, slowly at first
static void FloatLetters(void)
{
    s32 speed = min(sCard->letterTimer, 48);

    for (u32 i = 0; i < sCard->letterCount; i++)
    {
        struct CardLetter *letter = &sCard->letters[i];
        s32 speedX = (s32)(i * 7 % 11) - 6 - (letter->x < 60 * 16 ? 2 : 0);
        s32 speedY = i < 2 ? (s32)i * 9 - 6 : -(s32)(2 + i * 5 % 9);

        for (u32 passed = 0; passed < sCard->passed; passed++)
        {
            // sixteenths are too coarse for something this slow, so the rest is spread over the frames
            u32 beat = (sCard->letterTimer + passed + i * 5) % 48;

            letter->x += (speedX * speed * (s32)(beat + 1)) / (48 * 48) - (speedX * speed * (s32)beat) / (48 * 48) + speedX * speed / 64;
            letter->y += speedY * speed / 64;
            letter->angle += (i % 2 ? 1 : -1) * (s32)(60 + (i * 53) % 90) * speed / 48;
        }
    }
}

// The hex is drawn tile by tile, first round the ring and then inwards. After that light runs along its lines
#define HEX_DRAWN   70
#define HEX_COLORS  6

static u32 GlowColor(u32 color) // as bright as this color can get
{
    u32 most = max(max(GET_R(color), GET_G(color)), max(GET_B(color), 1));

    return RGB(GET_R(color) * 31 / most, GET_G(color) * 31 / most, GET_B(color) * 31 / most);
}

static void RunHex(void)
{
    u16 *map = (u16 *)BG_SCREEN_ADDR(MAP_EXTRA);
    u16 *pal = &sCard->colors[BG_PLTT_ID(PAL_EXTRA)];
    u32 before = sCard->hexTimer;

    if (!sCard->hex)
        return;
    sCard->hexTimer += sCard->passed;
    if (before <= HEX_DRAWN)
    {
        for (u32 i = 0; i < 32 * 20; i++)
        {
            if (sHex_Order[i] >= before && sHex_Order[i] < sCard->hexTimer)
                map[i] = sHex_Map[i] | (PAL_EXTRA << 12);
        }
        if (sCard->hexTimer > HEX_DRAWN)
        {
            PlaySE(SE_M_HYPER_BEAM);
            sCard->flash = 12;
            sCard->shakeTimer = SHAKE_TIME;
        }
    }
    for (u32 i = 0; i < HEX_COLORS; i++)
        pal[1 + i] = MixColor(GlowColor(sCard->boss->color), RGB_WHITE, (i + HEX_COLORS * 64 - sCard->hexTimer / 4) % HEX_COLORS * 2);
}

static void StartSpace(void)
{
    sCard->space = TRUE;
    sCard->lettersOut = TRUE;
    sCard->letterTimer = 0;
    sCard->flash = 16;
    sCard->colors[0] = sSpace_Pal[1];
    ClearGpuRegBits(REG_OFFSET_DISPCNT, DISPCNT_BG0_ON | DISPCNT_BG1_ON | DISPCNT_BG2_ON);
    ShowExtraBg(MAP_EXTRA, 3);
}

static void RunLetters(void)
{
    if (!sCard->lettersOut)
        return;
    if (sCard->space)
    {
        FloatLetters();
    }
    else if (sCard->thrown)
    {
        MoveThrownLetter(LETTER_V, sCard->letterTimer, sCard->letterTimer + sCard->passed);
        MoveThrownLetter(LETTER_S, sCard->letterTimer, sCard->letterTimer + sCard->passed);
    }
    else
    {
        sCard->letters[LETTER_V].x = (38 + (sCard->timer & 2 ? 1 : -1)) * 16;
        sCard->letters[LETTER_S].y = (56 + (sCard->timer & 2 ? 1 : -1)) * 16;
    }
    sCard->letterTimer += sCard->passed;
}

static void VBlankCB_BossCard(void)
{
    if (sCard != NULL)
    {
        SetGpuReg(REG_OFFSET_BG0HOFS, sCard->barX);
        SetGpuReg(REG_OFFSET_BG0VOFS, -sCard->shakeY);
        SetGpuReg(REG_OFFSET_BG1HOFS, sCard->panelX);
        SetGpuReg(REG_OFFSET_BG1VOFS, 0);
        SetGpuReg(REG_OFFSET_BG2HOFS, sCard->ghostX);
        SetGpuReg(REG_OFFSET_BG2VOFS, sCard->ghostX / 4);
        SetGpuReg(REG_OFFSET_BG3HOFS, sCard->space ? sCard->timer / 4 : 0);
        SetGpuReg(REG_OFFSET_BG3VOFS, -sCard->shakeY);
        if (sCard->newTiles)
        {
            DmaCopy32(3, sCard->tiles, OBJ_VRAM0, sizeof(sCard->tiles));
            sCard->newTiles = FALSE;
        }
    }
    LoadOam();
    TransferPlttBuffer();
}

static void CB2_BossCard(void)
{
    RunTasks();
}

// The boss moves on the card too
static void RunCardSteps(void)
{
    const struct BossFrame *steps = GetCardSteps();

    if (steps == NULL)
        return;
    sCard->stepTimer -= sCard->passed;
    if (sCard->stepTimer > 0)
        return;
    if (steps[sCard->step].frame == BOSS_LOOP)
        sCard->step = steps[sCard->step].time;
    DrawPortrait(steps[sCard->step].frame);
    sCard->stepTimer = sCard->stepLength = max(steps[sCard->step].time, 5);
    sCard->fromX = sCard->toX;
    sCard->fromY = sCard->toY;
    sCard->toX = steps[sCard->step].x;
    sCard->toY = steps[sCard->step].y;
    sCard->gray = FALSE;
    switch (steps[sCard->step].effect)
    {
    case CARD_SHAKE:
        sCard->shakeTimer = SHAKE_TIME;
        break;
    case CARD_GRAY:
        sCard->gray = TRUE;
        break;
    case CARD_GRIP:
    case CARD_THROW:
        HideVs();
        sCard->letterCount = 2;
        sCard->lettersOut = TRUE;
        sCard->thrown = (steps[sCard->step].effect == CARD_THROW);
        sCard->letterTimer = 0;
        break;
    case CARD_SPACE:
        StartSpace();
        break;
    case CARD_HEX:
        sCard->hex = TRUE;
        ShowExtraBg(MAP_EXTRA, 0);
        break;
    }
    if (sCard->boss->cardSteps != NULL && steps[sCard->step].sound != 0)
        PlaySE(steps[sCard->step].sound);
    sCard->step++;
}

// The card stays until the boss has told their story
static u32 GetCardEnd(void)
{
    const struct BossFrame *steps = sCard->boss->cardSteps;
    u32 end = SLAM + STORY_REST;

    if (steps == NULL)
        return CARD_END;
    for (u32 i = 0; steps[i].frame != BOSS_LOOP; i++)
        end += max(steps[i].time, 5);
    return end;
}

static s32 SlideIn(u32 start, u32 length, s32 distance) // fast at first, soft at the end
{
    s32 left = (s32)(start + length) - (s32)sCard->timer;

    if (sCard->timer < start)
        return distance;
    if (left <= 0)
        return 0;
    return distance * left * left / (s32)(length * length);
}

static u32 GrayColor(u32 color)
{
    u32 light = (GET_R(color) * 5 + GET_G(color) * 9 + GET_B(color) * 2) / 16;

    return RGB(light, light, light);
}

static void ShowColors(u32 amount, u32 color)
{
    for (u32 i = 0; i < PLTT_SIZE / 2; i++)
    {
        u32 now = sCard->gray ? GrayColor(sCard->colors[i]) : sCard->colors[i];

        gPlttBufferFaded[i] = amount == 0 ? now : MixColor(now, color, amount);
    }
}


#define tState data[0]
#define tTimer data[1]

void Task_BossIntro(u8 taskId)
{
    struct Task *task = &gTasks[taskId];
    u32 before, whiteOut, blackOut;

    switch (task->tState)
    {
    case 0:
        BeginNormalPaletteFade(PALETTES_ALL, -2, 0, 16, RGB_BLACK);
        task->tState++;
        break;
    case 1:
        if (gPaletteFade.active)
            break;
        sCard = AllocZeroed(sizeof(*sCard));
        sCard->boss = GetBossIntro(TRAINER_BATTLE_PARAM.opponentA);
        SetMainCallback2(CB2_BossCard);
        SetHBlankCallback(NULL);
        // The field stops here. What still runs there, like the weather, would draw over the card
        for (u32 i = 0; i < NUM_TASKS; i++)
        {
            if (gTasks[i].isActive && i != taskId && !IsBattleTransitionTask(gTasks[i].func) && !IsBattleStartTask(gTasks[i].func))
                DestroyTask(i);
        }
        LoadCard();
        sCard->cardEnd = GetCardEnd();
        sCard->gray = (GetCardSteps() != NULL && GetCardSteps()[0].effect == CARD_GRAY);
        SetVBlankCallback(VBlankCB_BossCard);
        PlaySE(SE_M_RAZOR_WIND2);
        sCard->lastFrame = gMain.vblankCounter1;
        task->tState++;
        break;
    case 2:
        sCard->passed = min(gMain.vblankCounter1 - sCard->lastFrame, 6);
        sCard->lastFrame = gMain.vblankCounter1;
        before = sCard->timer;
        whiteOut = sCard->cardEnd + 16;
        blackOut = whiteOut + 8;
        sCard->timer += sCard->passed;
        if (before < BOSS_IN && sCard->timer >= BOSS_IN)
            PlaySE(SE_MUGSHOT);
        sCard->ghostX = sCard->timer;
        sCard->panelX = -SlideIn(PANEL_IN, 14, 240);
        sCard->portraitX = PORTRAIT_X - sCard->timer / 24 + SlideIn(BOSS_IN, 20, 150);
        sCard->barX = SlideIn(BAR_IN, SLAM - BAR_IN, 256);
        sCard->shakeY = 0;
        RunSpeedLines();
        if (before < SLAM && sCard->timer >= SLAM)
        {
            PlaySE(SE_M_EXPLOSION);
            ShowVs();
            CpuCopy16(sCard->boss->cardPalette != NULL ? sCard->boss->cardPalette : GetTrainerFrontPicPalette(sCard->boss->trainerPic),
                      &sCard->colors[OBJ_PLTT_ID(OBJ_PAL_BOSS)], PLTT_SIZE_4BPP);
        }
        if (sCard->timer > SLAM)
        {
            if (sCard->timer < SLAM + 14)
                sCard->shakeY = (sCard->timer & 2 ? 1 : -1) * (SLAM + 14 - sCard->timer) / 3;
            RunCardSteps();
            if (sCard->shakeTimer != 0)
            {
                sCard->shakeY = (sCard->timer & 2 ? 1 : -1) * (sCard->shakeTimer / 3 + 1);
                sCard->shakeTimer -= min(sCard->shakeTimer, sCard->passed);
            }
            if (JOY_NEW(A_BUTTON | B_BUTTON) && before < sCard->cardEnd)
                sCard->timer = sCard->cardEnd;
        }
        RunLetters();
        RunHex();
        PlacePortrait();
        PlaceLetters();
        if (sCard->space)
            sCard->shakeY = 0;

        if (sCard->timer < SLAM)
            ShowColors(0, RGB_BLACK);
        else if (sCard->timer < SLAM + 16)
            ShowColors(SLAM + 16 - sCard->timer, RGB_WHITE);
        else if (sCard->timer <= sCard->cardEnd)
        {
            ShowColors(sCard->flash, RGB_WHITE);
            sCard->flash -= min(sCard->flash, sCard->passed);
        }
        else if (sCard->timer <= whiteOut)
            ShowColors(sCard->timer - sCard->cardEnd, RGB_WHITE);
        else
            ShowColors(16, sCard->timer < blackOut ? MixColor(RGB_WHITE, RGB_BLACK, (sCard->timer - whiteOut) * 2) : RGB_BLACK);

        if (sCard->timer > blackOut)
        {
            CpuFill16(RGB_BLACK, gPlttBufferUnfaded, PLTT_SIZE);
            CpuFill16(RGB_BLACK, gPlttBufferFaded, PLTT_SIZE);
            task->tState++;
        }
        break;
    case 3:
        SetVBlankCallback(NULL);
        SetGpuReg(REG_OFFSET_DISPCNT, 0);
        TRY_FREE_AND_SET_NULL(sCard);
        DestroyTask(taskId);
        break;
    }
}

#undef tState
#undef tTimer

// In the battle

#define sBossIndex data[1]
#define sStep      data[2]
#define sTime      data[3]
#define sPosition  data[4]

bool32 TryStartBossMove(struct Sprite *sprite, u32 battler)
{
    u32 trainerId = GetBattlerPosition(battler) == B_POSITION_OPPONENT_RIGHT && HasAnyBattleFlags(BATTLE_TYPE_TWO_OPPONENTS)
                  ? TRAINER_BATTLE_PARAM.opponentB : TRAINER_BATTLE_PARAM.opponentA;
    const struct BossIntro *boss = GetBossIntro(trainerId);

    if (boss == NULL || boss->steps == NULL || !HasAnyBattleFlags(BATTLE_TYPE_TRAINER))
        return FALSE;
    sprite->sBossIndex = boss - sBossIntros;
    sprite->sStep = 0;
    sprite->sTime = 0;
    sprite->sPosition = GetBattlerPosition(battler);
    sprite->callback = SpriteCB_BossMove;
    return TRUE;
}

void SpriteCB_BossMove(struct Sprite *sprite)
{
    const struct BossIntro *boss = &sBossIntros[sprite->sBossIndex];
    const struct BossFrame *step;
    u8 *gfx = gMonSpritesGfxPtr->spritesGfx[sprite->sPosition];

    if (sprite->sTime != 0)
    {
        sprite->sTime--;
        return;
    }
    if (boss->steps[sprite->sStep].frame == BOSS_LOOP)
        sprite->sStep = boss->steps[sprite->sStep].time;
    step = &boss->steps[sprite->sStep++];
    sprite->sTime = step->time - 1;
    if (step->sound != 0)
        PlaySE(step->sound);
    DecompressDataWithHeaderWram(step->frame == 0 ? GetTrainerFrontPicData(boss->trainerPic) : boss->frames[step->frame - 1], gfx);
    RequestDma3Copy(gfx, (void *)OBJ_VRAM0 + sprite->oam.tileNum * TILE_SIZE_4BPP, PIC_SIZE * PIC_SIZE / 2, 1);
}
