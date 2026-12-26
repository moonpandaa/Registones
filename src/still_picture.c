#include "global.h"
#include "bg.h"
#include "decompress.h"
#include "event_data.h"
#include "field_name_box.h"
#include "gpu_regs.h"
#include "m4a.h"
#include "malloc.h"
#include "menu.h"
#include "palette.h"
#include "script.h"
#include "sound.h"
#include "task.h"
#include "trig.h"
#include "util.h"
#include "window.h"
#include "constants/rgb.h"
#include "constants/songs.h"

// Registones: a painted picture that covers everything above the message box. Painted by scripts/missions/quill/stills_art.py
// Call these two only while the screen is black.

#define STILL_WIDTH    30
#define STILL_HEIGHT   13
#define STILL_PALETTE  13
#define STILL_HIDDEN   (DISPCNT_BG1_ON | DISPCNT_BG2_ON | DISPCNT_BG3_ON | DISPCNT_OBJ_ON)

static const u32 sCocoon_Gfx[] = INCGFX_U32("graphics/still_pictures/cocoon.png", ".4bpp.smol");
static const u16 sCocoon_Pal[] = INCGFX_U16("graphics/still_pictures/cocoon.png", ".gbapal");
static const u32 sMask_Gfx[] = INCGFX_U32("graphics/still_pictures/mask.png", ".4bpp.smol");
static const u16 sMask_Pal[] = INCGFX_U16("graphics/still_pictures/mask.png", ".gbapal");
static const u32 sLights_Gfx[] = INCGFX_U32("graphics/still_pictures/lights.png", ".4bpp.smol");
static const u16 sLights_Pal[] = INCGFX_U16("graphics/still_pictures/lights.png", ".gbapal");
static const u32 sMaxLights_Gfx[] = INCGFX_U32("graphics/still_pictures/max_lights.png", ".4bpp.smol");
static const u16 sMaxLights_Pal[] = INCGFX_U16("graphics/still_pictures/max_lights.png", ".gbapal");
static const u32 sPlainLights_Gfx[] = INCGFX_U32("graphics/still_pictures/plain_lights.png", ".4bpp.smol");
static const u16 sPlainLights_Pal[] = INCGFX_U16("graphics/still_pictures/plain_lights.png", ".gbapal");
static const u32 sRedDrop_Gfx[] = INCGFX_U32("graphics/still_pictures/red_drop.png", ".4bpp.smol");
static const u16 sRedDrop_Pal[] = INCGFX_U16("graphics/still_pictures/red_drop.png", ".gbapal");
static const u32 sRail_Gfx[] = INCGFX_U32("graphics/still_pictures/rail.png", ".4bpp.smol");
static const u16 sRail_Pal[] = INCGFX_U16("graphics/still_pictures/rail.png", ".gbapal");
static const u32 sRailAlone_Gfx[] = INCGFX_U32("graphics/still_pictures/rail_alone.png", ".4bpp.smol");
static const u16 sRailAlone_Pal[] = INCGFX_U16("graphics/still_pictures/rail_alone.png", ".gbapal");

static const u32 sExpoDusk_Gfx[] = INCGFX_U32("graphics/still_pictures/expo_dusk.png", ".4bpp.smol");
static const u16 sExpoDusk_Pal[] = INCGFX_U16("graphics/still_pictures/expo_dusk.png", ".gbapal");
static const u32 sExpoDark_Gfx[] = INCGFX_U32("graphics/still_pictures/expo_dark.png", ".4bpp.smol");
static const u32 sBobFigure_Gfx[] = INCGFX_U32("graphics/still_pictures/bob_figure.png", ".4bpp.smol");
static const u32 sVoid_Gfx[] = INCGFX_U32("graphics/still_pictures/void.png", ".4bpp.smol");
static const u16 sVoid_Pal[] = INCGFX_U16("graphics/still_pictures/void.png", ".gbapal");
static const u32 sHerald_Gfx[] = INCGFX_U32("graphics/still_pictures/herald.png", ".4bpp.smol");
static const u16 sHerald_Pal[] = INCGFX_U16("graphics/still_pictures/herald.png", ".gbapal");
static const u32 sForNothing_Gfx[] = INCGFX_U32("graphics/still_pictures/for_nothing.png", ".4bpp.smol");
static const u16 sForNothing_Pal[] = INCGFX_U16("graphics/still_pictures/for_nothing.png", ".gbapal");
static const u32 sAccident_Gfx[] = INCGFX_U32("graphics/still_pictures/accident.png", ".4bpp.smol");
static const u16 sAccident_Pal[] = INCGFX_U16("graphics/still_pictures/accident.png", ".gbapal");
static const u32 sSupper_Gfx[] = INCGFX_U32("graphics/still_pictures/supper.png", ".4bpp.smol");
static const u16 sSupper_Pal[] = INCGFX_U16("graphics/still_pictures/supper.png", ".gbapal");
static const u32 sRoof_Gfx[] = INCGFX_U32("graphics/still_pictures/roof.png", ".4bpp.smol");
static const u16 sRoof_Pal[] = INCGFX_U16("graphics/still_pictures/roof.png", ".gbapal");
static const u32 sGlass_Gfx[] = INCGFX_U32("graphics/still_pictures/glass.png", ".4bpp.smol");
static const u16 sGlass_Pal[] = INCGFX_U16("graphics/still_pictures/glass.png", ".gbapal");
static const u32 sGlassDark_Gfx[] = INCGFX_U32("graphics/still_pictures/glass_dark.png", ".4bpp.smol");
static const u32 sSternShadow_Gfx[] = INCGFX_U32("graphics/still_pictures/stern_shadow.png", ".4bpp.smol");
static const u32 sSerpent1_Gfx[] = INCGFX_U32("graphics/still_pictures/serpent_1.png", ".4bpp.smol");
static const u16 sSerpent1_Pal[] = INCGFX_U16("graphics/still_pictures/serpent_1.png", ".gbapal");
static const u32 sSerpent2_Gfx[] = INCGFX_U32("graphics/still_pictures/serpent_2.png", ".4bpp.smol");
static const u16 sSerpent2_Pal[] = INCGFX_U16("graphics/still_pictures/serpent_2.png", ".gbapal");
static const u32 sSerpent3_Gfx[] = INCGFX_U32("graphics/still_pictures/serpent_3.png", ".4bpp.smol");
static const u16 sSerpent3_Pal[] = INCGFX_U16("graphics/still_pictures/serpent_3.png", ".gbapal");
static const u32 sSerpentWhole_Gfx[] = INCGFX_U32("graphics/still_pictures/serpent_whole.png", ".4bpp.smol");
static const u16 sSerpentWhole_Pal[] = INCGFX_U16("graphics/still_pictures/serpent_whole.png", ".gbapal");
static const u32 sSerpentEye_Gfx[] = INCGFX_U32("graphics/still_pictures/serpent_eye.png", ".4bpp.smol");
static const u16 sSerpentEye_Pal[] = INCGFX_U16("graphics/still_pictures/serpent_eye.png", ".gbapal");
static const u32 sSerpentBall_Gfx[] = INCGFX_U32("graphics/still_pictures/serpent_ball.png", ".4bpp.smol");
static const u16 sSerpentBall_Pal[] = INCGFX_U16("graphics/still_pictures/serpent_ball.png", ".gbapal");

static const struct
{
    const u32 *gfx;
    const u16 *palette;
} sStillPictures[] =
{
    {sCocoon_Gfx, sCocoon_Pal},
    {sMask_Gfx,   sMask_Pal},
    {sLights_Gfx, sLights_Pal},
    {sMaxLights_Gfx, sMaxLights_Pal},
    {sPlainLights_Gfx, sPlainLights_Pal},
    {sRedDrop_Gfx, sRedDrop_Pal},
    {sRail_Gfx, sRail_Pal},
    {sRailAlone_Gfx, sRailAlone_Pal},
    {sExpoDusk_Gfx, sExpoDusk_Pal},
    {sVoid_Gfx, sVoid_Pal},
    {sHerald_Gfx, sHerald_Pal},
    {sForNothing_Gfx, sForNothing_Pal},
    {sAccident_Gfx, sAccident_Pal},
    {sSupper_Gfx, sSupper_Pal},
    {sRoof_Gfx, sRoof_Pal},
    {sGlass_Gfx, sGlass_Pal},
    {sSerpent1_Gfx, sSerpent1_Pal},
    {sSerpent2_Gfx, sSerpent2_Pal},
    {sSerpent3_Gfx, sSerpent3_Pal},
    {sSerpentWhole_Gfx, sSerpentWhole_Pal},
    {sSerpentEye_Gfx, sSerpentEye_Pal},
    {sSerpentBall_Gfx, sSerpentBall_Pal},
    {sGlassDark_Gfx, sGlass_Pal},
};

static EWRAM_DATA u8 sStillWindowId = 0; // plus one, so that 0 means that no picture is up
static EWRAM_DATA u16 sBackdrop = 0;

static void EndBobScene(void);

bool32 IsStillPictureUp(void)
{
    return sStillWindowId != 0;
}

void HideStillPicture(void)
{
    if (sStillWindowId == 0)
        return;
    EndBobScene();
    SetGpuRegBits(REG_OFFSET_DISPCNT, STILL_HIDDEN);
    gPlttBufferUnfaded[0] = sBackdrop;
    ClearWindowTilemap(sStillWindowId - 1);
    CopyWindowToVram(sStillWindowId - 1, COPYWIN_MAP);
    RemoveWindow(sStillWindowId - 1);
    sStillWindowId = 0;
}

// VAR_0x8004: which picture, from 0
void ShowStillPicture(void)
{
    struct WindowTemplate template;
    u32 windowId;

    if (gSpecialVar_0x8004 >= ARRAY_COUNT(sStillPictures))
        return;
    HideStillPicture();
    template = CreateWindowTemplate(0, 0, 0, STILL_WIDTH, STILL_HEIGHT, STILL_PALETTE, 1);
    windowId = AddWindow(&template);
    if (windowId == WINDOW_NONE)
        return;
    sStillWindowId = windowId + 1;
    // only the unfaded buffer: the screen is black, and the fade brings the colors up
    CpuCopy16(sStillPictures[gSpecialVar_0x8004].palette, &gPlttBufferUnfaded[BG_PLTT_ID(STILL_PALETTE)], PLTT_SIZE_4BPP);
    CopyToWindowPixelBuffer(windowId, sStillPictures[gSpecialVar_0x8004].gfx, 0, 0);
    PutWindowTilemap(windowId);
    // everything behind the message box is off, so that the rest of the screen stays black
    ClearGpuRegBits(REG_OFFSET_DISPCNT, STILL_HIDDEN);
    sBackdrop = gPlttBufferUnfaded[0];
    gPlttBufferUnfaded[0] = RGB_BLACK;
    CopyWindowToVram(windowId, COPYWIN_FULL);
}

// DR. STERN's lab in the dark (picture 22, scripts/missions/leader/glass6.py). His shadow walks out from behind
// a tube and stops in the middle, then the lamp over him flickers on. The dark picture has to be up already.
// The three pictures share their 16 colors, so only pixels have to change.
#define STILL_BYTES     (STILL_WIDTH * STILL_HEIGHT * TILE_SIZE_4BPP)
#define SHADOW_SIZE     64
#define SHADOW_BLACK    7   // color 0 means see-through there, so black has a number of its own
#define SHADOW_STAND    0
#define SHADOW_EYES     3
#define GLOW_FIRST      1   // the greens of the tubes and the screen
#define GLOW_COUNT      6

#define STEP_FRAMES     3
#define STEPS_ASIDE     40  // straight to the left, behind the tubes
#define STEPS_FORWARD   19  // then towards the glass
#define STEPS_PER_LEG   6
#define SOUND_FRAMES    (2 * STEPS_PER_LEG * STEP_FRAMES) // from one foot on the floor to the next
#define WAIT_FRAMES     (30 + 2 * SOUND_FRAMES)            // two of them are heard before he is seen

struct SternScene
{
    ALIGNED(4) u8 dark[STILL_BYTES];
    ALIGNED(4) u8 lit[STILL_BYTES];
    ALIGNED(4) u8 shadow[SHADOW_SIZE * SHADOW_SIZE * 4 / 2];
};

enum { STERN_WAIT, STERN_WALK, STERN_STAND, STERN_EYES, STERN_LAMP, STERN_DONE };

static EWRAM_DATA struct SternScene *sStern = NULL;

// how long the lamp is on, off, on, off... until it stays on
static const u8 sLampFrames[] = {4, 34, 3, 12, 3, 42, 4, 8};

static bool32 IsBehindTube(u32 x, u32 y)
{
    return x >= 156 && x <= 192 && y >= 15 && y <= 78;
}

static void *GetStillPixels(void)
{
    return (void *)GetWindowAttribute(sStillWindowId - 1, WINDOW_TILE_DATA);
}

static u32 GetPixel(const u8 *pixels, u32 tilesWide, u32 x, u32 y)
{
    return (pixels[((y / 8) * tilesWide + x / 8) * TILE_SIZE_4BPP + (y % 8) * 4 + (x % 8) / 2] >> ((x % 2) * 4)) & 0xF;
}

static void SetPixel(u8 *pixels, u32 x, u32 y, u32 color)
{
    u8 *pixel = &pixels[((y / 8) * STILL_WIDTH + x / 8) * TILE_SIZE_4BPP + (y % 8) * 4 + (x % 8) / 2];

    if (x % 2)
        *pixel = (*pixel & 0x0F) | (color << 4);
    else
        *pixel = (*pixel & 0xF0) | color;
}

static void ShowSternPixels(const void *pixels)
{
    CpuFastCopy(pixels, GetStillPixels(), STILL_BYTES);
}

static void DrawSternShadow(u32 left, u32 top, u32 pose)
{
    u8 *dest = GetStillPixels();
    u32 x, y;

    ShowSternPixels(sStern->dark);
    for (y = 0; y < SHADOW_SIZE && top + y < STILL_HEIGHT * 8; y++)
    {
        for (x = 0; x < SHADOW_SIZE; x++)
        {
            u32 color = GetPixel(sStern->shadow, SHADOW_SIZE / 8, x, pose * SHADOW_SIZE + y);

            if (color != 0 && left + x < STILL_WIDTH * 8 && !IsBehindTube(left + x, top + y))
                SetPixel(dest, left + x, top + y, color == SHADOW_BLACK ? 0 : color);
        }
    }
    CopyWindowToVram(sStillWindowId - 1, COPYWIN_GFX);
}

// Louder the closer he is, and no two steps are quite the same
static void PlaySternFootstep(u32 volume)
{
    static const s16 sPitches[] = {0, -70, 40, -110, 20};
    static EWRAM_DATA u8 sFoot = 0;

    m4aSongNumStart(SE_RS_STEP);
    m4aMPlayImmInit(&gMPlayInfo_SE2);
    m4aMPlayVolumeControl(&gMPlayInfo_SE2, TRACKS_ALL, volume);
    m4aMPlayPitchControl(&gMPlayInfo_SE2, TRACKS_ALL, sPitches[sFoot++ % ARRAY_COUNT(sPitches)]);
}

#define tState data[0]
#define tTimer data[1]
#define tStep  data[2]
#define tClock data[3]

static void Task_SternWalksIn(u8 taskId)
{
    s16 *data = gTasks[taskId].data;
    u32 forward;

    // the tubes and the screen breathe light
    if (++tClock % 4 == 0)
        BlendPalette(BG_PLTT_ID(STILL_PALETTE) + GLOW_FIRST, GLOW_COUNT, tState >= STERN_LAMP ? 0 : 2 - Cos((tClock * 2) & 0xFF, 2), RGB(24, 31, 22));

    tTimer++;
    switch (tState)
    {
    case STERN_WAIT:
        // the music steps back until the lamp is on, so that his shoes are all you hear
        if (tTimer == 1)
            m4aMPlayVolumeControl(&gMPlayInfo_BGM, TRACKS_ALL, 90);
        else if (tTimer == WAIT_FRAMES - 2 * SOUND_FRAMES)
            PlaySternFootstep(110);
        else if (tTimer == WAIT_FRAMES - SOUND_FRAMES)
            PlaySternFootstep(150);
        else if (tTimer >= WAIT_FRAMES)
            tState++, tTimer = 0;
        break;
    case STERN_WALK:
        if (tTimer < STEP_FRAMES)
            break;
        tTimer = 0;
        if (tStep % (2 * STEPS_PER_LEG) == 0)
            PlaySternFootstep(190 + tStep);
        tStep++;
        forward = tStep > STEPS_ASIDE ? tStep - STEPS_ASIDE : 0;
        if (forward < STEPS_FORWARD)
        {
            DrawSternShadow(137 - min(tStep, STEPS_ASIDE) - forward * 10 / STEPS_FORWARD, 15 + forward, 1 + (tStep / STEPS_PER_LEG) % 2);
            break;
        }
        DrawSternShadow(87, 34, SHADOW_STAND);
        PlaySternFootstep(256);
        tState++;
        break;
    case STERN_STAND:
        if (tTimer < 60)
            break;
        DrawSternShadow(87, 34, SHADOW_EYES);
        tState++, tTimer = 0;
        break;
    case STERN_EYES:
        if (tTimer < 50)
            break;
        tState++, tStep = 0;
        break;
    case STERN_LAMP:
        if (tStep > 0 && tTimer < sLampFrames[tStep - 1])
            break;
        tTimer = 0;
        if (tStep % 2 == 0)
        {
            ShowSternPixels(sStern->lit);
            CopyWindowToVram(sStillWindowId - 1, COPYWIN_GFX);
            // it tries a few times, and then it catches
            if (tStep == ARRAY_COUNT(sLampFrames))
            {
                PlaySE(SE_RS_LAMP);
            }
            else
            {
                m4aSongNumStart(SE_RS_SPARK);
                m4aMPlayImmInit(&gMPlayInfo_SE1);
                m4aMPlayPitchControl(&gMPlayInfo_SE1, TRACKS_ALL, (tStep % 3) * 180 - 180);
            }
        }
        else
        {
            DrawSternShadow(87, 34, SHADOW_EYES);
        }
        if (++tStep > ARRAY_COUNT(sLampFrames))
        {
            m4aMPlayVolumeControl(&gMPlayInfo_BGM, TRACKS_ALL, 256);
            tState++;
        }
        break;
    case STERN_DONE:
        if (tTimer < 50)
            break;
        BlendPalette(BG_PLTT_ID(STILL_PALETTE) + GLOW_FIRST, GLOW_COUNT, 0, RGB_BLACK);
        TRY_FREE_AND_SET_NULL(sStern);
        DestroyTask(taskId);
        ScriptContext_Enable();
        break;
    }
}

#undef tTimer
#undef tStep
#undef tClock

// needs waitstate. Only while the dark picture is up
void SternWalksIn(void)
{
    sStern = Alloc(sizeof(*sStern));
    if (sStern == NULL) // no room: he is simply there
    {
        CopyToWindowPixelBuffer(sStillWindowId - 1, sGlass_Gfx, 0, 0);
        CopyWindowToVram(sStillWindowId - 1, COPYWIN_GFX);
        gTasks[CreateTask(Task_SternWalksIn, 0)].tState = STERN_DONE;
        return;
    }
    DecompressDataWithHeaderWram(sGlassDark_Gfx, sStern->dark);
    DecompressDataWithHeaderWram(sGlass_Gfx, sStern->lit);
    DecompressDataWithHeaderWram(sSternShadow_Gfx, sStern->shadow);
    CreateTask(Task_SternWalksIn, 0);
}

#undef tState

// BOB over EXPO CITY (picture 8, scripts/post/void/bob_dark.py). ShowBobGlowing makes him float in his own light for as
// long as the picture is up. BobGoesDark lets the light run out of him: the sun behind him closes, the city goes out one
// tower at a time, two eyes open, and the picture of the VOID (9) takes over.
#define BOB_LEFT        88
#define BOB_TOP         12
#define BOB_SIZE        64
#define BOB_BLACK       13  // like SHADOW_BLACK, a sky color that nobody wears
#define SUN_X           120
#define SUN_Y           46
#define SUN_RADIUS      156 // reaches every corner of the sky
#define SUN_STEP        6
#define GOLD_FIRST      3
#define GOLD_COUNT      2
#define BLUE_FIRST      8   // the towers and his cape
#define BLUE_COUNT      3
#define SKY_FIRST       12
#define SKY_COUNT       3
#define NIGHT_COLOR     RGB(2, 1, 4)
#define VOID_PICTURE    9

struct BobScene
{
    ALIGNED(4) u8 base[STILL_BYTES]; // the picture behind him as it is right now
    ALIGNED(4) u8 dark[STILL_BYTES];
    ALIGNED(4) u8 figure[BOB_SIZE * BOB_SIZE * 3 / 2];
    u8 windowTop[STILL_WIDTH * 8]; // the row where each column's windows begin
};

enum { BOB_FLOATS, BOB_DRAINS, BOB_TOWERS, BOB_NIGHT, BOB_EYES, BOB_FLASH, BOB_DONE };
enum { POSE_GOLD, POSE_VOID, POSE_VOID_EYES };

static EWRAM_DATA struct BobScene *sBob = NULL;

// The towers in the order in which they go out: from the edges to the one below him
static const struct { u8 left, right, top; } sTowers[] =
{
    {0, 19, 62},
    {216, 239, 48},
    {20, 39, 50},
    {191, 214, 68},
    {41, 66, 70},
    {170, 189, 54},
    {68, 85, 58},
    {141, 168, 78},
    {87, 116, 76},
    {118, 139, 66},
};

static const u8 sFloat[] = {0, 0, 1, 1, 2, 2, 2, 1, 1, 0};

static void Task_BobAndTheVoid(u8 taskId);

static void EndBobScene(void)
{
    u32 taskId = FindTaskIdByFunc(Task_BobAndTheVoid);

    if (taskId != TASK_NONE)
        DestroyTask(taskId);
    TRY_FREE_AND_SET_NULL(sBob);
}

// Everything below the row "drained" has already turned
static void DrawBob(u32 top, u32 drained, u32 voidPose)
{
    u8 *dest = GetStillPixels();
    u32 x, y;

    CpuFastCopy(sBob->base, GetStillPixels(), STILL_BYTES);
    for (y = 0; y < BOB_SIZE; y++)
    {
        u32 pose = y >= drained ? voidPose : POSE_GOLD;

        for (x = 0; x < BOB_SIZE; x++)
        {
            u32 color = GetPixel(sBob->figure, BOB_SIZE / 8, x, pose * BOB_SIZE + y);

            if (color == 0)
                continue;
            if (color == BOB_BLACK)
                color = 0;
            if (y == drained) // the edge burns white
                color = 2;
            SetPixel(dest, BOB_LEFT + x, top + y, color);
        }
    }
    CopyWindowToVram(sStillWindowId - 1, COPYWIN_GFX);
}

static void CloseSun(s32 from, s32 to)
{
    s32 x, y;

    for (y = 0; y < STILL_HEIGHT * 8; y++)
    {
        for (x = 0; x < STILL_WIDTH * 8; x++)
        {
            s32 distance = (x - SUN_X) * (x - SUN_X) + (y - SUN_Y) * (y - SUN_Y);

            if (distance >= to * to && distance < from * from && y < sBob->windowTop[x])
                SetPixel(sBob->base, x, y, GetPixel(sBob->dark, STILL_WIDTH, x, y));
        }
    }
}

static void PutOutTower(u32 tower)
{
    u32 x, y;

    for (y = sTowers[tower].top; y < STILL_HEIGHT * 8; y++)
    {
        for (x = sTowers[tower].left; x <= sTowers[tower].right; x++)
            SetPixel(sBob->base, x, y, GetPixel(sBob->dark, STILL_WIDTH, x, y));
    }
}

static void PlayTowerThump(s32 pitch)
{
    m4aSongNumStart(SE_RS_STEP);
    m4aMPlayImmInit(&gMPlayInfo_SE2);
    m4aMPlayPitchControl(&gMPlayInfo_SE2, TRACKS_ALL, pitch);
}

#define tState data[0]
#define tTimer data[1]
#define tStep  data[2]
#define tClock data[3]

static void Task_BobAndTheVoid(u8 taskId)
{
    s16 *data = gTasks[taskId].data;
    u32 palette = BG_PLTT_ID(STILL_PALETTE);
    u32 night;

    tTimer++;
    tClock++;
    switch (tState)
    {
    case BOB_FLOATS:
        if (tClock % 8 == 0)
            DrawBob(BOB_TOP + sFloat[(tClock / 8) % ARRAY_COUNT(sFloat)], BOB_SIZE, POSE_VOID);
        if (!gPaletteFade.active && tClock % 4 == 0)
            BlendPalette(palette + GOLD_FIRST, GOLD_COUNT, 3 - Cos((tClock * 3) & 0xFF, 3), RGB_WHITE);
        break;
    case BOB_DRAINS:
        if (tTimer < SUN_STEP)
            break;
        tTimer = 0;
        tStep++;
        CloseSun(SUN_RADIUS - (tStep - 1) * SUN_STEP, max(SUN_RADIUS - tStep * SUN_STEP, 0));
        DrawBob(BOB_TOP, max(BOB_SIZE - tStep * 5 / 2, 0), POSE_VOID);
        night = min(tStep / 2, 12);
        BlendPalette(palette + SKY_FIRST, SKY_COUNT, night, NIGHT_COLOR);
        BlendPalette(palette + BLUE_FIRST, BLUE_COUNT, min(night, 10), NIGHT_COLOR);
        if (tStep * SUN_STEP >= SUN_RADIUS)
            tState++, tStep = 0, tTimer = -30;
        break;
    case BOB_TOWERS:
        // slower and slower towards the last one, which is right below him
        if (tTimer < 12 + tStep * tStep / 2)
            break;
        tTimer = 0;
        PutOutTower(tStep);
        PlayTowerThump(-tStep * 60);
        DrawBob(BOB_TOP, 0, POSE_VOID);
        if (++tStep >= ARRAY_COUNT(sTowers))
            tState++;
        break;
    case BOB_NIGHT:
        if (tTimer < 100)
            break;
        DrawBob(BOB_TOP, 0, POSE_VOID_EYES);
        tState++, tTimer = 0;
        break;
    case BOB_EYES:
        if (tTimer < 70)
            break;
        PlaySE(SE_M_NIGHTMARE);
        CopyToWindowPixelBuffer(sStillWindowId - 1, sStillPictures[VOID_PICTURE].gfx, 0, 0);
        CopyWindowToVram(sStillWindowId - 1, COPYWIN_GFX);
        CpuCopy16(sStillPictures[VOID_PICTURE].palette, &gPlttBufferUnfaded[palette], PLTT_SIZE_4BPP);
        BlendPalette(palette, 16, 16, RGB_WHITE);
        tState++, tTimer = 0;
        break;
    case BOB_FLASH:
        BlendPalette(palette, 16, 16 - min(tTimer / 3, 16), RGB_WHITE);
        if (tTimer >= 48)
            tState++, tTimer = 0;
        break;
    case BOB_DONE:
        if (tTimer < 50)
            break;
        EndBobScene();
        ScriptContext_Enable();
        break;
    }
}

// Right after ShowStillPicture, while the screen is still black
void ShowBobGlowing(void)
{
    u32 i, x;

    sBob = Alloc(sizeof(*sBob));
    if (sBob == NULL)
        return;
    CpuFastCopy(GetStillPixels(), sBob->base, STILL_BYTES);
    DecompressDataWithHeaderWram(sExpoDark_Gfx, sBob->dark);
    DecompressDataWithHeaderWram(sBobFigure_Gfx, sBob->figure);
    memset(sBob->windowTop, 0xFF, sizeof(sBob->windowTop));
    for (i = 0; i < ARRAY_COUNT(sTowers); i++)
    {
        for (x = sTowers[i].left; x <= sTowers[i].right; x++)
            sBob->windowTop[x] = sTowers[i].top;
    }
    CreateTask(Task_BobAndTheVoid, 0);
    DrawBob(BOB_TOP, BOB_SIZE, POSE_VOID);
}

// needs waitstate
void BobGoesDark(void)
{
    u32 taskId = FindTaskIdByFunc(Task_BobAndTheVoid);

    if (taskId == TASK_NONE) // there was no room for the scene
        taskId = CreateTask(Task_BobAndTheVoid, 0), gTasks[taskId].tState = BOB_EYES;
    else
        gTasks[taskId].tState = BOB_DRAINS;
    gTasks[taskId].tTimer = 0;
    gTasks[taskId].tStep = 0;
    BlendPalette(BG_PLTT_ID(STILL_PALETTE) + GOLD_FIRST, GOLD_COUNT, 0, RGB_WHITE);
    PlaySE(SE_M_ABSORB);
}

#undef tState
#undef tTimer
#undef tStep
#undef tClock
