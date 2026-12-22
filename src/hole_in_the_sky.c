#include "global.h"
#include "bg.h"
#include "decompress.h"
#include "event_data.h"
#include "gpu_regs.h"
#include "main.h"
#include "menu.h"
#include "menu_helpers.h"
#include "overworld.h"
#include "palette.h"
#include "random.h"
#include "scanline_effect.h"
#include "sound.h"
#include "sprite.h"
#include "task.h"
#include "trig.h"
#include "constants/rgb.h"
#include "constants/songs.h"

// Registones: the REALITY STONE breaks a hole in the sky over EISEN CITY, and HIS ships come through it.
// Script use: setvar VAR_0x8004, FALSE for the hole opening or TRUE for it closing; fadescreen FADE_TO_BLACK; special Script_DoHoleInTheSkyScene; waitstate

#define TAG_SHIP 0x7E20

#define SKY_TIME_BROKEN 32 // how many steps the colours take from day to broken

#define HOLE_X 120
#define HOLE_Y 52
#define HOLE_SIZE_FULL 340 // 256 = the size it was drawn in

#define NUM_CITY_COLORS 80 // the city and the sky behind it
#define HOLE_PALETTE BG_PLTT_ID(6)

enum
{
    SHIP_FAR,
    SHIP_NEAR,
    SHIP_CLOSE,
};

static const u32 sCity_Gfx[] = INCGFX_U32("graphics/hole_in_the_sky/city.png", ".8bpp.smol");
static const u32 sCity_Tilemap[] = INCGFX_U32("graphics/hole_in_the_sky/city.bin", ".smolTM");
static const u32 sSky_Gfx[] = INCGFX_U32("graphics/hole_in_the_sky/sky.png", ".4bpp.smol");
static const u32 sSky_Tilemap[] = INCGFX_U32("graphics/hole_in_the_sky/sky.bin", ".smolTM");
static const u32 sHole_Gfx[] = INCGFX_U32("graphics/hole_in_the_sky/hole.png", ".8bpp.smol");
static const u32 sShip_Gfx[] = INCGFX_U32("graphics/hole_in_the_sky/ship.png", ".4bpp.smol");
static const u16 sDay_Pal[] = INCGFX_U16("graphics/hole_in_the_sky/day.pal", ".gbapal");
static const u16 sBroken_Pal[] = INCGFX_U16("graphics/hole_in_the_sky/broken.pal", ".gbapal");
static const u16 sHole_Pal[] = INCGFX_U16("graphics/hole_in_the_sky/hole.pal", ".gbapal");
static const u16 sShip_Pal[] = INCGFX_U16("graphics/hole_in_the_sky/ship.png", ".gbapal");

static const struct BgTemplate sBgTemplates[] =
{
    {
        .bg = 0,
        .charBaseIndex = 0,
        .mapBaseIndex = 31,
        .screenSize = 0,
        .paletteMode = 1,
        .priority = 0,
        .baseTile = 0,
    },
    {
        .bg = 1,
        .charBaseIndex = 3,
        .mapBaseIndex = 30,
        .screenSize = 0,
        .paletteMode = 0,
        .priority = 3,
        .baseTile = 0,
    },
    {
        .bg = 2,
        .charBaseIndex = 2,
        .mapBaseIndex = 29,
        .screenSize = 0,
        .paletteMode = 1,
        .priority = 2,
        .baseTile = 0,
    },
};

static const struct OamData sOamData_Ship =
{
    .shape = SPRITE_SHAPE(32x32),
    .size = SPRITE_SIZE(32x32),
    .priority = 1, // in front of the hole, behind the houses
};

static const union AnimCmd sAnim_ShipFar[]   = {ANIMCMD_FRAME(0, 1), ANIMCMD_END};
static const union AnimCmd sAnim_ShipNear[]  = {ANIMCMD_FRAME(16, 1), ANIMCMD_END};
static const union AnimCmd sAnim_ShipClose[] = {ANIMCMD_FRAME(32, 1), ANIMCMD_END};

static const union AnimCmd *const sAnims_Ship[] =
{
    [SHIP_FAR]   = sAnim_ShipFar,
    [SHIP_NEAR]  = sAnim_ShipNear,
    [SHIP_CLOSE] = sAnim_ShipClose,
};

static void SpriteCB_ShipComesOut(struct Sprite *sprite);
static void SpriteCB_ShipIsPulledIn(struct Sprite *sprite);

static const struct SpriteTemplate sSpriteTemplate_Ship =
{
    .tileTag = TAG_SHIP,
    .paletteTag = TAG_SHIP,
    .oam = &sOamData_Ship,
    .anims = sAnims_Ship,
    .callback = SpriteCB_ShipComesOut,
};

static const struct CompressedSpriteSheet sSpriteSheet_Ship = {sShip_Gfx, 3 * 16 * TILE_SIZE_4BPP, TAG_SHIP};
static const struct SpritePalette sSpritePalette_Ship = {sShip_Pal, TAG_SHIP};

static void CB2_InitHoleScene(void);
static void Task_HoleOpens(u8 taskId);
static void Task_HoleCloses(u8 taskId);

void Script_DoHoleInTheSkyScene(void)
{
    SetMainCallback2(CB2_InitHoleScene);
}

static void VBlankCB_HoleScene(void)
{
    LoadOam();
    ProcessSpriteCopyRequests();
    TransferPlttBuffer();
}

static void CB2_HoleScene(void)
{
    RunTasks();
    AnimateSprites();
    BuildOamBuffer();
    UpdatePaletteFade();
}

// 0 = an ordinary day, SKY_TIME_BROKEN = the sky is broken
static void SetSkyColors(s32 time)
{
    u32 i;

    for (i = 1; i < NUM_CITY_COLORS; i++)
    {
        s32 r = GET_R(sDay_Pal[i]), g = GET_G(sDay_Pal[i]), b = GET_B(sDay_Pal[i]);

        r += (GET_R(sBroken_Pal[i]) - r) * time / SKY_TIME_BROKEN;
        g += (GET_G(sBroken_Pal[i]) - g) * time / SKY_TIME_BROKEN;
        b += (GET_B(sBroken_Pal[i]) - b) * time / SKY_TIME_BROKEN;
        gPlttBufferUnfaded[i] = RGB2(r, g, b);
        if (!gPaletteFade.active)
            gPlttBufferFaded[i] = gPlttBufferUnfaded[i];
    }
}

// size: 256 = as it was drawn, 0 = there is no hole
static void SetHole(s32 size, u32 angle, s32 shakeX, s32 shakeY)
{
    if (size < 4)
    {
        HideBg(2);
        return;
    }
    SetBgAffine(2, 64 << 8, 64 << 8, HOLE_X + shakeX, HOLE_Y + shakeY, 0x10000 / size, 0x10000 / size, angle);
    ShowBg(2);
}

static void ShakeCity(s32 x, s32 y)
{
    SetGpuReg(REG_OFFSET_BG0HOFS, 8 + x);
    SetGpuReg(REG_OFFSET_BG0VOFS, (y < 0) ? 0 : y);
    SetGpuReg(REG_OFFSET_BG1HOFS, 8 + x / 2);
    SetGpuReg(REG_OFFSET_BG1VOFS, 0);
}

static void CB2_InitHoleScene(void)
{
    u32 i;
    u16 *map = (u16 *)BG_SCREEN_ADDR(29);

    SetVBlankHBlankCallbacksToNull();
    ScanlineEffect_Stop();
    SetGpuReg(REG_OFFSET_DISPCNT, 0);
    SetGpuReg(REG_OFFSET_BLDCNT, 0);
    SetGpuReg(REG_OFFSET_BLDALPHA, 0);
    SetGpuReg(REG_OFFSET_BLDY, 0);
    SetGpuReg(REG_OFFSET_MOSAIC, 0);
    ResetPaletteFade();
    ResetSpriteData();
    FreeAllSpritePalettes();
    ResetTasks();
    ClearScheduledBgCopiesToVram();
    ResetBgsAndClearDma3BusyFlags(0);
    DmaFill16(3, 0, (void *)VRAM, VRAM_SIZE);
    InitBgsFromTemplates(1, sBgTemplates, ARRAY_COUNT(sBgTemplates));

    DecompressDataWithHeaderVram(sCity_Gfx, (void *)BG_CHAR_ADDR(0));
    DecompressDataWithHeaderVram(sCity_Tilemap, (void *)BG_SCREEN_ADDR(31));
    DecompressDataWithHeaderVram(sSky_Gfx, (void *)BG_CHAR_ADDR(3));
    DecompressDataWithHeaderVram(sSky_Tilemap, (void *)BG_SCREEN_ADDR(30));
    DecompressDataWithHeaderVram(sHole_Gfx, (void *)BG_CHAR_ADDR(2));
    for (i = 0; i < 16 * 16; i += 2)
        map[i / 2] = i | ((i + 1) << 8);

    LoadCompressedSpriteSheet(&sSpriteSheet_Ship);
    LoadSpritePalette(&sSpritePalette_Ship);
    LoadPalette(sHole_Pal, HOLE_PALETTE, PLTT_SIZE_4BPP);
    gPlttBufferUnfaded[0] = gPlttBufferFaded[0] = RGB_BLACK;

    SetGpuReg(REG_OFFSET_DISPCNT, DISPCNT_MODE_1 | DISPCNT_OBJ_1D_MAP | DISPCNT_OBJ_ON);
    ShowBg(0);
    ShowBg(1);
    HideBg(2);
    ShakeCity(0, 0);
    SetSkyColors(gSpecialVar_0x8004 ? SKY_TIME_BROKEN : 0);
    BeginNormalPaletteFade(PALETTES_ALL, 1, 16, 0, RGB_BLACK);
    CreateTask(gSpecialVar_0x8004 ? Task_HoleCloses : Task_HoleOpens, 0);
    SetVBlankCallback(VBlankCB_HoleScene);
    SetMainCallback2(CB2_HoleScene);
}

static void EndHoleScene(u8 taskId)
{
    SetVBlankCallback(NULL);
    ResetSpriteData();
    FreeAllSpritePalettes();
    SetGpuReg(REG_OFFSET_DISPCNT, 0);
    DestroyTask(taskId);
    SetMainCallback2(CB2_ReturnToFieldContinueScriptPlayMapMusic);
}

#define sPosX   data[0] // in 1/16 of a pixel
#define sPosY   data[1]
#define sSpeedX data[2]
#define sSpeedY data[3]
#define sTimer  data[4]

static void MoveShip(struct Sprite *sprite)
{
    sprite->sPosX += sprite->sSpeedX;
    sprite->sPosY += sprite->sSpeedY;
    sprite->x = sprite->sPosX >> 4;
    sprite->y = sprite->sPosY >> 4;
    sprite->sTimer++;
}

// Ships get faster and bigger the closer they come
static void SpriteCB_ShipComesOut(struct Sprite *sprite)
{
    MoveShip(sprite);
    if (sprite->sTimer % 6 == 0)
    {
        sprite->sSpeedX += sprite->sSpeedX / 5;
        sprite->sSpeedY += 3;
    }
    if (sprite->sTimer == 18)
    {
        StartSpriteAnim(sprite, SHIP_NEAR);
    }
    else if (sprite->sTimer == 40)
    {
        StartSpriteAnim(sprite, SHIP_CLOSE);
        sprite->oam.priority = 0; // this one flies right over the roofs
    }

    if (sprite->x < -16 || sprite->x > DISPLAY_WIDTH + 16 || sprite->y > DISPLAY_HEIGHT + 16)
        DestroySprite(sprite);
}

static void CreateShip(u32 angle)
{
    u32 spriteId = CreateSprite(&sSpriteTemplate_Ship, HOLE_X, HOLE_Y, 0);

    if (spriteId == MAX_SPRITES)
        return;
    gSprites[spriteId].sPosX = (HOLE_X << 4) + Cos(angle, 20 << 4);
    gSprites[spriteId].sPosY = (HOLE_Y << 4) + Sin(angle, 14 << 4);
    gSprites[spriteId].sSpeedX = Cos(angle, 22);
    gSprites[spriteId].sSpeedY = Sin(angle, 10);
}

// The other way: whatever hangs in the sky falls back into the hole
static void SpriteCB_ShipIsPulledIn(struct Sprite *sprite)
{
    sprite->sSpeedX += (HOLE_X - sprite->x) / 12;
    sprite->sSpeedY += (HOLE_Y - sprite->y) / 12;
    MoveShip(sprite);
    if (sprite->sTimer == 16)
        StartSpriteAnim(sprite, SHIP_NEAR);
    else if (sprite->sTimer == 30)
        StartSpriteAnim(sprite, SHIP_FAR);

    if (sprite->sTimer > 20 && abs(sprite->x - HOLE_X) < 14 && abs(sprite->y - HOLE_Y) < 14)
        DestroySprite(sprite);
}

static void CreateHangingShip(s32 x, s32 y)
{
    u32 spriteId = CreateSprite(&sSpriteTemplate_Ship, x, y, 0);

    if (spriteId == MAX_SPRITES)
        return;
    gSprites[spriteId].sPosX = x << 4;
    gSprites[spriteId].sPosY = y << 4;
    gSprites[spriteId].callback = SpriteCallbackDummy;
    StartSpriteAnim(&gSprites[spriteId], (y > 60) ? SHIP_CLOSE : SHIP_NEAR);
}

#undef sPosX
#undef sPosY
#undef sSpeedX
#undef sSpeedY
#undef sTimer

#define tTimer data[0]

#define OPEN_CRACK   70  // a dot in the sky
#define OPEN_TEAR    130 // it tears wide open
#define OPEN_SHIPS   190
#define OPEN_END     430

static void Task_HoleOpens(u8 taskId)
{
    s16 *data = gTasks[taskId].data;
    s32 size = 0, shake = 0;
    s32 t = tTimer++;

    if (t >= OPEN_CRACK && t < OPEN_TEAR)
    {
        // a small star that shivers
        size = 26 + (t - OPEN_CRACK) / 3 + ((t / 4) % 2) * 8;
        if (t == OPEN_CRACK)
            PlaySE(SE_M_ICY_WIND);
        if (t % 20 == 10)
            PlaySE(SE_ICE_CRACK);
        shake = (t / 2) % 2;
    }
    else if (t >= OPEN_TEAR)
    {
        s32 grown = min(t - OPEN_TEAR, 40);

        // it jumps open, goes a little too far, and then breathes
        size = 54 + (HOLE_SIZE_FULL - 54) * grown / 40 + Sin(min(grown * 4, 128) & 0xFF, 40);
        if (grown == 40)
            size += Sin((t * 2) & 0xFF, 8);
        SetSkyColors(min(t - OPEN_TEAR, SKY_TIME_BROKEN));
        if (t == OPEN_TEAR)
        {
            PlaySE(SE_M_EXPLOSION);
            BeginNormalPaletteFade(PALETTES_BG, 1, 14, 0, RGB_WHITE);
        }
        if (t < OPEN_TEAR + 60)
            shake = (t % 4 < 2) ? 3 : -3;
        else
            shake = (t % 64 < 12) ? (t % 4 < 2) - (t % 4 >= 2) : 0;
    }

    if (t >= OPEN_SHIPS && t < OPEN_END && t % 9 == 0)
    {
        static const u8 sShipAngles[] = {20, 108, 60, 8, 120, 84, 40, 100, 28, 70, 116, 50};

        CreateShip(sShipAngles[(t / 9) % ARRAY_COUNT(sShipAngles)]);
        if (t % 36 == 0)
            PlaySE(SE_M_GUST);
    }

    SetHole(size, Sin((t / 2) & 0xFF, 3 << 8), shake, shake / 2);
    ShakeCity(shake, shake);

    if (t == OPEN_END)
        BeginNormalPaletteFade(PALETTES_ALL, 2, 0, 16, RGB_BLACK);
    else if (t > OPEN_END && !gPaletteFade.active)
        EndHoleScene(taskId);
}

#define CLOSE_PULL 60
#define CLOSE_SHUT 210
#define CLOSE_CALM 250
#define CLOSE_END  360

static void Task_HoleCloses(u8 taskId)
{
    s16 *data = gTasks[taskId].data;
    s32 size, shake = 0;
    u32 i;
    s32 t = tTimer++;

    if (t == 0)
    {
        CreateHangingShip(40, 40);
        CreateHangingShip(202, 36);
        CreateHangingShip(72, 74);
        CreateHangingShip(176, 82);
        CreateHangingShip(24, 84);
        CreateHangingShip(222, 78);
    }

    if (t < CLOSE_PULL)
    {
        size = HOLE_SIZE_FULL + Sin((t * 2) & 0xFF, 8);
    }
    else if (t < CLOSE_SHUT)
    {
        s32 left = CLOSE_SHUT - t;

        size = HOLE_SIZE_FULL * left / (CLOSE_SHUT - CLOSE_PULL);
        shake = (t % 4 < 2) ? 2 : -2;
        if (t == CLOSE_PULL)
        {
            PlaySE(SE_M_GUST2);
            for (i = 0; i < MAX_SPRITES; i++)
            {
                if (gSprites[i].inUse && gSprites[i].template == &sSpriteTemplate_Ship)
                    gSprites[i].callback = SpriteCB_ShipIsPulledIn;
            }
        }
        if (t % 50 == 0)
            PlaySE(SE_M_EARTHQUAKE);
    }
    else
    {
        size = 0;
        if (t == CLOSE_SHUT)
        {
            PlaySE(SE_M_THUNDERBOLT2);
            BeginNormalPaletteFade(PALETTES_BG, 2, 16, 0, RGB_WHITE);
        }
        SetSkyColors(max(0, SKY_TIME_BROKEN - (t - CLOSE_SHUT)));
    }

    // it turns faster and faster while it shrinks
    SetHole(size, (t < CLOSE_PULL) ? 0 : ((t - CLOSE_PULL) * (t - CLOSE_PULL) * 3) & 0xFFFF, shake, shake / 2);
    ShakeCity(shake, shake);

    if (t == CLOSE_END)
        BeginNormalPaletteFade(PALETTES_ALL, 2, 0, 16, RGB_BLACK);
    else if (t > CLOSE_END && !gPaletteFade.active)
        EndHoleScene(taskId);
}

#undef tTimer
