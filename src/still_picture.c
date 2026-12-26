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
static const u32 sThroneDark_Gfx[] = INCGFX_U32("graphics/still_pictures/throne_dark.png", ".4bpp.smol");
static const u16 sThroneDark_Pal[] = INCGFX_U16("graphics/still_pictures/throne_dark.png", ".gbapal");
static const u32 sThroneSky_Gfx[] = INCGFX_U32("graphics/still_pictures/throne_sky.png", ".4bpp.smol");
static const u32 sKaiserFigure_Gfx[] = INCGFX_U32("graphics/still_pictures/kaiser_figure.png", ".4bpp.smol");
static const u32 sStrongholdDark_Gfx[] = INCGFX_U32("graphics/still_pictures/stronghold_dark.png", ".4bpp.smol");
static const u16 sStrongholdDark_Pal[] = INCGFX_U16("graphics/still_pictures/stronghold_dark.png", ".gbapal");
static const u32 sStrongholdLit_Gfx[] = INCGFX_U32("graphics/still_pictures/stronghold_lit.png", ".4bpp.smol");
static const u32 sSchmidtBurns_Gfx[] = INCGFX_U32("graphics/still_pictures/schmidt_burns.png", ".4bpp.smol");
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
    {sThroneDark_Gfx, sThroneDark_Pal},
    {sStrongholdDark_Gfx, sStrongholdDark_Pal},
};

static EWRAM_DATA u8 sStillWindowId = 0; // plus one, so that 0 means that no picture is up
static EWRAM_DATA u16 sBackdrop = 0;

static void EndBobScene(void);
static void EndKaiserScene(void);
static void EndSchmidtScene(void);

bool32 IsStillPictureUp(void)
{
    return sStillWindowId != 0;
}

void HideStillPicture(void)
{
    if (sStillWindowId == 0)
        return;
    EndBobScene();
    EndKaiserScene();
    EndSchmidtScene();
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

// A person of 64x64 pixels, eight pixels at a time. Color 0 is see-through, and "black" is the color that stands for it
#define FIGURE_SIZE     64
#define FIGURE_WORDS    (FIGURE_SIZE * FIGURE_SIZE / 8)

static void DrawFigure(void *pixels, const u32 *figure, u32 col, u32 top, u32 black)
{
    u32 *dest = pixels;
    u32 x, y, i;

    for (y = 0; y < FIGURE_SIZE && top + y < STILL_HEIGHT * 8; y++)
    {
        u32 row = top + y;

        for (x = 0; x < FIGURE_SIZE / 8; x++)
        {
            u32 color = figure[(y / 8 * (FIGURE_SIZE / 8) + x) * 8 + y % 8];
            u32 mask = 0;

            if (color == 0)
                continue;
            for (i = 0; i < 32; i += 4)
            {
                u32 pixel = (color >> i) & 0xF;

                if (pixel != 0)
                    mask |= 0xF << i;
                if (pixel == black)
                    color &= ~(0xF << i);
            }
            i = (row / 8 * STILL_WIDTH + col + x) * 8 + row % 8;
            dest[i] = (dest[i] & ~mask) | color;
        }
    }
}

// KAISER VICTOR before the last fight (picture 23, scripts/post/victor/kaiser_rises.py). ShowKaiserShadow right after
// ShowStillPicture darkens the hall and puts his shadow in it. KaiserRises: the six stones light up around him, spin into
// his fist, and then the hall comes apart and there is only the sky.
#define KAISER_COL      11  // in tiles
#define KAISER_TOP      36
#define KAISER_BLACK    11  // a night color that he doesn't wear
#define FIST_X          101
#define FIST_Y          42
#define RING_X          120
#define RING_Y          50
#define RING_WIDTH      66
#define RING_HEIGHT     40
#define STONE_COUNT     6
#define STONE_WIDTH     9
#define STONE_ROWS      9
#define STONE_GAP       36  // frames between two of them
#define SPIN_FRAMES     170
#define BREAK_FRAMES    200
#define DARKNESS        7   // of 16

struct KaiserScene
{
    ALIGNED(4) u8 base[STILL_BYTES]; // what is behind him and the stones right now
    ALIGNED(4) u8 hall[STILL_BYTES];
    ALIGNED(4) u8 sky[STILL_BYTES];
    ALIGNED(4) u32 figure[4 * FIGURE_WORDS];
    u8 breaks[STILL_WIDTH * STILL_HEIGHT]; // when each tile of the hall comes loose, in steps
};

enum { RISE_IDLE, RISE_WAIT, RISE_STONES, RISE_EYES, RISE_SPIN, RISE_FLASH, RISE_GLORY, RISE_BREAK, RISE_SKY, RISE_STAYS };
enum { KAISER_SHADOW, KAISER_EYES, KAISER_LIT, KAISER_POWER };

static EWRAM_DATA struct KaiserScene *sKaiser = NULL;

// POWER, SPACE, REALITY, SOUL, TIME, MIND
static const u8 sStoneColors[STONE_COUNT] = {6, 14, 12, 15, 13, 10};
static const u16 sStoneLight[STONE_COUNT] = {RGB(24, 14, 28), RGB(9, 16, 30), RGB(30, 6, 7), RGB(31, 15, 4), RGB(7, 26, 13), RGB(31, 29, 14)};
// F# minor, like the music under it
static const s16 sStoneNotes[STONE_COUNT] = {-6 * 256, -3 * 256, -1 * 256, 1 * 256, 4 * 256, 6 * 256};

// 1 its color, 2 white, 3 the dark side
static const u8 sStoneShape[STONE_ROWS][STONE_WIDTH] =
{
    {0, 0, 0, 1, 1, 1, 0, 0, 0},
    {0, 0, 1, 2, 2, 1, 1, 0, 0},
    {0, 1, 2, 2, 1, 1, 1, 1, 0},
    {1, 1, 2, 1, 1, 1, 1, 1, 3},
    {1, 1, 1, 1, 1, 1, 1, 1, 3},
    {1, 1, 1, 1, 1, 1, 1, 3, 3},
    {0, 1, 1, 1, 1, 1, 3, 3, 0},
    {0, 0, 1, 1, 1, 3, 3, 0, 0},
    {0, 0, 0, 1, 3, 3, 0, 0, 0},
};

static void Task_KaiserRises(u8 taskId);

static void EndKaiserScene(void)
{
    u32 taskId = FindTaskIdByFunc(Task_KaiserRises);

    if (taskId != TASK_NONE)
        DestroyTask(taskId);
    TRY_FREE_AND_SET_NULL(sKaiser);
}

static void DrawKaiser(void *pixels, u32 pose)
{
    DrawFigure(pixels, &sKaiser->figure[pose * FIGURE_WORDS], KAISER_COL, KAISER_TOP, KAISER_BLACK);
}

static void SetPixelInside(s32 x, s32 y, u32 color)
{
    if (x >= 0 && x < STILL_WIDTH * 8 && y >= 0 && y < STILL_HEIGHT * 8)
        SetPixel(GetStillPixels(), x, y, color);
}

static void DrawStone(u32 stone, s32 centerX, s32 centerY, s32 sparkle)
{
    s32 x, y;

    for (y = 0; y < STONE_ROWS; y++)
    {
        for (x = 0; x < STONE_WIDTH; x++)
        {
            u32 part = sStoneShape[y][x];

            if (part != 0)
                SetPixelInside(centerX + x - 4, centerY + y - 4, part == 1 ? sStoneColors[stone] : part == 2 ? 8 : 1);
        }
    }
    // four rays, long at first
    for (x = 5; x < 5 + sparkle; x++)
    {
        u32 color = x < 5 + sparkle / 2 ? 8 : sStoneColors[stone];

        SetPixelInside(centerX + x, centerY, color);
        SetPixelInside(centerX - x, centerY, color);
        SetPixelInside(centerX, centerY + x, color);
        SetPixelInside(centerX, centerY - x, color);
    }
}

// The ring starts wide around him and ends in his fist
static void DrawRing(u32 count, u32 turn, s32 done, s32 sparkle)
{
    s32 left = SPIN_FRAMES - done;
    s32 x = RING_X + (FIST_X - RING_X) * done / SPIN_FRAMES;
    s32 y = RING_Y + (FIST_Y - RING_Y) * done / SPIN_FRAMES;
    u32 i;

    CpuFastCopy(sKaiser->base, GetStillPixels(), STILL_BYTES);
    for (i = 0; i < count; i++)
    {
        u32 angle = (turn + i * 256 / STONE_COUNT + 150) & 0xFF;

        DrawStone(i, x + Cos(angle, RING_WIDTH * left / SPIN_FRAMES), y + Sin(angle, RING_HEIGHT * left / SPIN_FRAMES), i == count - 1 ? sparkle : 0);
    }
    CopyWindowToVram(sStillWindowId - 1, COPYWIN_GFX);
}

static void PlayStoneChime(s32 pitch)
{
    m4aSongNumStart(SE_RS_CHIME);
    m4aMPlayImmInit(&gMPlayInfo_SE1);
    m4aMPlayPitchControl(&gMPlayInfo_SE1, TRACKS_ALL, pitch);
}

// Everything but white and the colors of the stones
static void BlendHall(u32 amount, u32 color)
{
    u32 palette = BG_PLTT_ID(STILL_PALETTE);

    BlendPalette(palette + 1, 5, amount, color);
    BlendPalette(palette + 7, 1, amount, color);
    BlendPalette(palette + 9, 1, amount, color);
    BlendPalette(palette + 11, 1, amount, color);
}

static void BlendStill(u32 amount, u32 color)
{
    BlendPalette(BG_PLTT_ID(STILL_PALETTE), 16, amount, color);
}

// The tiles that came loose float up, faster and faster, and show the sky behind them
static void DrawBreakingHall(s32 step)
{
    u32 *dest = GetStillPixels();
    const u32 *hall = (const u32 *)sKaiser->hall;
    u32 col, row, y, i;

    CpuFastCopy(sKaiser->base, GetStillPixels(), STILL_BYTES);
    for (row = 0; row < STILL_HEIGHT; row++)
    {
        for (col = 0; col < STILL_WIDTH; col++)
        {
            u32 tile = row * STILL_WIDTH + col;
            s32 time = step - sKaiser->breaks[tile];
            s32 top;

            if (time < 0)
                continue;
            if (time == 0)
                CpuFastCopy(&sKaiser->sky[tile * TILE_SIZE_4BPP], &sKaiser->base[tile * TILE_SIZE_4BPP], TILE_SIZE_4BPP);
            top = row * 8 - time * time / 3;
            for (y = 0; y < 8; y++)
            {
                if (top + (s32)y < 0)
                    continue;
                i = ((top + y) / 8 * STILL_WIDTH + col) * 8 + (top + y) % 8;
                dest[i] = hall[tile * 8 + y];
            }
        }
    }
    DrawKaiser(dest, KAISER_POWER);
    CopyWindowToVram(sStillWindowId - 1, COPYWIN_GFX);
}

static void ShowKaiserSky(void)
{
    CopyToWindowPixelBuffer(sStillWindowId - 1, sThroneSky_Gfx, 0, 0);
    if (sKaiser != NULL)
        DrawKaiser(GetStillPixels(), KAISER_LIT);
    CopyWindowToVram(sStillWindowId - 1, COPYWIN_GFX);
}

static void LoadKaiserColors(u32 darkness)
{
    u16 *colors = &gPlttBufferUnfaded[BG_PLTT_ID(STILL_PALETTE)];

    CpuCopy16(sThroneDark_Pal, colors, PLTT_SIZE_4BPP);
    if (darkness != 0)
    {
        u16 shown[16];

        // only the unfaded colors: the screen is still black
        CpuCopy16(&gPlttBufferFaded[BG_PLTT_ID(STILL_PALETTE)], shown, PLTT_SIZE_4BPP);
        BlendHall(darkness, RGB(1, 0, 3));
        BlendPalette(BG_PLTT_ID(STILL_PALETTE) + 6, 1, 0, 0);
        BlendPalette(BG_PLTT_ID(STILL_PALETTE) + 8, 1, 0, 0);
        BlendPalette(BG_PLTT_ID(STILL_PALETTE) + 10, 1, 0, 0);
        BlendPalette(BG_PLTT_ID(STILL_PALETTE) + 12, 4, 0, 0);
        BlendPalette(BG_PLTT_ID(STILL_PALETTE), 1, 0, 0);
        CpuCopy16(&gPlttBufferFaded[BG_PLTT_ID(STILL_PALETTE)], colors, PLTT_SIZE_4BPP);
        CpuCopy16(shown, &gPlttBufferFaded[BG_PLTT_ID(STILL_PALETTE)], PLTT_SIZE_4BPP);
    }
}

#define tState data[0]
#define tTimer data[1]
#define tStep  data[2]
#define tClock data[3]
#define tTurn  data[4]

static void Task_KaiserRises(u8 taskId)
{
    s16 *data = gTasks[taskId].data;

    tTimer++;
    tClock++;
    switch (tState)
    {
    case RISE_IDLE:
        break;
    case RISE_WAIT:
        if (tTimer < 50)
            break;
        tState++, tTimer = STONE_GAP;
        break;
    case RISE_STONES:
        if (tTimer >= STONE_GAP)
        {
            tTimer = 0;
            if (tStep == STONE_COUNT)
            {
                tState++;
                break;
            }
            PlayStoneChime(sStoneNotes[tStep]);
            tStep++;
        }
        // each one throws its own light on the hall for a moment
        if (tTimer % 3 == 0)
            DrawRing(tStep, 0, 0, max(16 - tTimer, 0));
        BlendHall(max(9 - tTimer / 3, 0), sStoneLight[tStep - 1]);
        break;
    case RISE_EYES:
        if (tTimer == 40)
        {
            DrawKaiser(sKaiser->base, KAISER_EYES);
            DrawRing(STONE_COUNT, 0, 0, 0);
            PlayTowerThump(-256);
        }
        else if (tTimer >= 90)
        {
            tState++, tTimer = 0, tStep = 0, tClock = 0;
        }
        break;
    case RISE_SPIN:
        tTurn += 1 + tTimer / 14;
        if (tTimer % 2 == 0)
            DrawRing(STONE_COUNT, tTurn, tTimer * tTimer / SPIN_FRAMES, 0);
        // the same six notes, closer and closer together
        if (tClock >= max(26 - tTimer / 7, 5))
        {
            tClock = 0;
            PlayStoneChime(sStoneNotes[tStep % STONE_COUNT] + tStep / STONE_COUNT * 256);
            tStep++;
        }
        if (tTimer > SPIN_FRAMES - 60)
            BlendHall((tTimer - SPIN_FRAMES + 60) / 5, RGB(31, 29, 20));
        if (tTimer < SPIN_FRAMES)
            break;
        PlaySE(SE_M_EXPLOSION);
        CpuFastCopy(sKaiser->hall, sKaiser->base, STILL_BYTES);
        CpuFastCopy(sKaiser->hall, GetStillPixels(), STILL_BYTES);
        DrawKaiser(GetStillPixels(), KAISER_LIT);
        CopyWindowToVram(sStillWindowId - 1, COPYWIN_GFX);
        LoadKaiserColors(0);
        BlendStill(16, RGB_WHITE);
        tState++, tTimer = 0;
        break;
    case RISE_FLASH:
        BlendStill(16 - min(tTimer / 3, 16), RGB_WHITE);
        if (tTimer >= 48)
            tState++, tTimer = 0;
        break;
    case RISE_GLORY:
        if (tTimer < 50)
            break;
        PlaySE(SE_M_EARTHQUAKE);
        tState++, tTimer = 0;
        break;
    case RISE_BREAK:
        if (tTimer % 3 == 0)
            DrawBreakingHall(tTimer / 3);
        if (tTimer == 70 || tTimer == 130)
            PlaySE(SE_M_EARTHQUAKE);
        if (tTimer % 40 == 20)
            PlayTowerThump(-tTimer);
        if (tTimer < BREAK_FRAMES)
            break;
        tState++, tTimer = 0;
        break;
    case RISE_SKY:
        if (tTimer == 1)
        {
            ShowKaiserSky();
            if (sKaiser == NULL)
                LoadKaiserColors(0);
            BlendStill(0, RGB_WHITE);
        }
        if (tTimer < 70)
            break;
        tState++, tTimer = 0;
        ScriptContext_Enable();
        break;
    case RISE_STAYS:
        // the galaxy glows
        if (!gPaletteFade.active && tClock % 4 == 0)
            BlendPalette(BG_PLTT_ID(STILL_PALETTE) + 6, 1, 4 - Cos((tClock * 2) & 0xFF, 4), RGB_WHITE);
        break;
    }
}

// Right after ShowStillPicture, while the screen is still black
void ShowKaiserShadow(void)
{
    s32 col, row;
    u32 i;

    LoadKaiserColors(DARKNESS);
    sKaiser = Alloc(sizeof(*sKaiser));
    if (sKaiser == NULL)
        return;
    DecompressDataWithHeaderWram(sThroneDark_Gfx, sKaiser->hall);
    DecompressDataWithHeaderWram(sThroneSky_Gfx, sKaiser->sky);
    DecompressDataWithHeaderWram(sKaiserFigure_Gfx, sKaiser->figure);
    CpuFastCopy(sKaiser->hall, sKaiser->base, STILL_BYTES);
    DrawKaiser(sKaiser->base, KAISER_SHADOW);
    CpuFastCopy(sKaiser->base, GetStillPixels(), STILL_BYTES);
    CopyWindowToVram(sStillWindowId - 1, COPYWIN_GFX);
    // from the window behind him outwards, in bricks of two tiles, and the floor under his feet last
    for (row = 0, i = 0; row < STILL_HEIGHT; row++)
    {
        for (col = 0; col < STILL_WIDTH; col++, i++)
        {
            s32 brick = (col + row % 2) / 2 * 2 - 14;

            sKaiser->breaks[i] = 1 + abs(brick) * 2 + abs(row - 3) + (brick * brick * 7 + row * 13) % 9;
            if (row >= 10)
                sKaiser->breaks[i] += 6;
        }
    }
    CreateTask(Task_KaiserRises, 0);
}

// needs waitstate
void KaiserRises(void)
{
    u32 taskId = FindTaskIdByFunc(Task_KaiserRises);

    if (taskId == TASK_NONE) // there was no room for the scene
        taskId = CreateTask(Task_KaiserRises, 0), gTasks[taskId].tState = RISE_SKY;
    else
        gTasks[taskId].tState = RISE_WAIT;
    gTasks[taskId].tTimer = 0;
}

#undef tState
#undef tTimer
#undef tStep
#undef tClock
#undef tTurn

// SCHMIDT and his CUBE after the sixth fight (picture 24, scripts/gyms/schmidt_burns.py). ShowSchmidt right after
// ShowStillPicture. SchmidtBurns: the CUBE wakes up, his shadow on the wall is a skull, and his face comes off.
// SchmidtGoes: the CUBE takes him, and only the face stays.
#define SCHMIDT_COL     10  // in tiles
#define SCHMIDT_TOP     36
#define SCHMIDT_BLACK   15  // the green of the banners
#define SCHMIDT_POSES   12
#define SCHMIDT_SKULL   10
#define SCHMIDT_FACE    11  // nothing but the face on the floor
#define CUBE_X          96
#define CUBE_Y          48
#define BEAM_X          113
#define BEAM_BOTTOM     99
#define BEAM_WIDTH      30  // from the middle to each side
#define WALL_FIRST      2
#define WALL_COUNT      3

struct SchmidtScene
{
    ALIGNED(4) u8 dark[STILL_BYTES];
    ALIGNED(4) u8 lit[STILL_BYTES];
    ALIGNED(4) u32 figure[SCHMIDT_POSES * FIGURE_WORDS];
};

enum { BURN_IDLE, BURN_CUBE, BURN_SHADOW, BURN_FACE, BURN_SKULL, BURN_BEAM, BURN_GONE, BURN_EMPTY, BURN_DONE };

static EWRAM_DATA struct SchmidtScene *sSchmidt = NULL;

// how long the CUBE is bright, dim, bright... until it stays bright
static const u8 sCubeFrames[] = {5, 40, 5, 14, 9, 46};

// how long each pose stays: his eyes, the crack, the skin that rolls down, and the face that falls
static const u8 sFaceFrames[SCHMIDT_SKULL] = {0, 46, 40, 16, 14, 12, 12, 7, 6, 6};

static void Task_SchmidtBurns(u8 taskId);

static void EndSchmidtScene(void)
{
    u32 taskId = FindTaskIdByFunc(Task_SchmidtBurns);

    if (taskId != TASK_NONE)
        DestroyTask(taskId);
    TRY_FREE_AND_SET_NULL(sSchmidt);
}

static void DrawSchmidt(bool32 lit, u32 pose)
{
    void *pixels = GetStillPixels();

    CpuFastCopy(lit ? sSchmidt->lit : sSchmidt->dark, pixels, STILL_BYTES);
    DrawFigure(pixels, &sSchmidt->figure[pose * FIGURE_WORDS], SCHMIDT_COL, SCHMIDT_TOP, SCHMIDT_BLACK);
    if (pose == SCHMIDT_SKULL)
        DrawFigure(pixels, &sSchmidt->figure[SCHMIDT_FACE * FIGURE_WORDS], SCHMIDT_COL, SCHMIDT_TOP, SCHMIDT_BLACK);
}

static void ShowSchmidtPixels(void)
{
    CopyWindowToVram(sStillWindowId - 1, COPYWIN_GFX);
}

// White in the middle, blue at the edges, and stripes that run upwards. Column by column, because this has to be quick
static void DrawBeam(s32 middle, s32 width, s32 bottom, u32 time)
{
    u8 *pixels = GetStillPixels();
    s32 x, y;

    for (x = -width; x <= width; x++)
    {
        s32 distance = width - abs(x);
        u32 color = distance == 0 ? 8 : distance < 3 ? 9 : distance < 7 ? 10 : 11;
        u32 stripe = distance < 3 ? color : color - 1;
        u32 column = middle + x;
        u32 shift = (column % 2) * 4;
        u32 keep = 0xF0 >> shift;
        u32 phase = ((x + BEAM_WIDTH) * 37 + time * 7) % 29;
        u8 *pixel = &pixels[column / 8 * TILE_SIZE_4BPP + (column % 8) / 2];

        for (y = 0; y < bottom; y++)
        {
            *pixel = (*pixel & keep) | ((phase < 6 ? stripe : color) << shift);
            pixel += 4;
            if (y % 8 == 7)
                pixel += (STILL_WIDTH - 1) * TILE_SIZE_4BPP;
            if (++phase == 29)
                phase = 0;
        }
    }
}

#define tState data[0]
#define tTimer data[1]
#define tStep  data[2]
#define tClock data[3]

static void Task_SchmidtBurns(u8 taskId)
{
    s16 *data = gTasks[taskId].data;
    u32 palette = BG_PLTT_ID(STILL_PALETTE);

    tTimer++;
    tClock++;
    // the light of the CUBE is never quite still
    if (!gPaletteFade.active && tClock % 3 == 0 && tState < BURN_GONE)
        BlendPalette(palette + WALL_FIRST, WALL_COUNT, 3 - Cos((tClock * 5) & 0xFF, 3), RGB(12, 20, 31));

    switch (tState)
    {
    case BURN_IDLE:
        break;
    case BURN_CUBE:
        if (tStep > 0 && tTimer < sCubeFrames[tStep - 1])
            break;
        tTimer = 0;
        DrawSchmidt(tStep % 2 == 0, 0);
        ShowSchmidtPixels();
        if (tStep % 2 == 0)
        {
            m4aSongNumStart(SE_RS_SPARK);
            m4aMPlayImmInit(&gMPlayInfo_SE1);
            m4aMPlayPitchControl(&gMPlayInfo_SE1, TRACKS_ALL, -600 + tStep * 60);
        }
        if (++tStep > ARRAY_COUNT(sCubeFrames))
        {
            PlayTowerThump(-512);
            tState++;
        }
        break;
    case BURN_SHADOW:
        if (tTimer < 110) // long enough to look at the wall
            break;
        tState++, tTimer = 0, tStep = 0;
        break;
    case BURN_FACE:
        if (tStep > 0 && tTimer < sFaceFrames[tStep])
            break;
        tTimer = 0;
        if (++tStep == SCHMIDT_SKULL)
        {
            PlayTowerThump(0);
            tState++;
        }
        else if (tStep == 1)
        {
            PlayTowerThump(-256);
        }
        else if (tStep == 2)
        {
            PlaySE(SE_M_FLAME_WHEEL);
        }
        else if (tStep == 4)
        {
            PlaySE(SE_M_FLAME_WHEEL2);
        }
        DrawSchmidt(TRUE, tStep);
        ShowSchmidtPixels();
        break;
    case BURN_SKULL:
        if (tTimer < 80)
            break;
        tState = BURN_IDLE;
        ScriptContext_Enable();
        break;
    case BURN_BEAM:
        if (tTimer == 1)
            PlaySE(SE_M_HYPER_BEAM2);
        if (tTimer % 3 == 0)
        {
            s32 width = min(1 + tTimer * tTimer / 90, BEAM_WIDTH);

            DrawSchmidt(TRUE, SCHMIDT_SKULL);
            // out of the CUBE first, then over all of him
            DrawBeam(CUBE_X + (BEAM_X - CUBE_X) * width / BEAM_WIDTH, width, CUBE_Y + (BEAM_BOTTOM - CUBE_Y) * width / BEAM_WIDTH, tTimer);
            ShowSchmidtPixels();
        }
        if (tTimer < 90)
            break;
        BlendPalette(palette, 16, 16, RGB_WHITE);
        tState++, tTimer = 0;
        break;
    case BURN_GONE:
        if (tTimer % 3 == 0)
        {
            DrawSchmidt(FALSE, SCHMIDT_FACE);
            if (tTimer < BEAM_WIDTH * 2)
                DrawBeam(BEAM_X, BEAM_WIDTH - tTimer / 2, BEAM_BOTTOM, tTimer);
            ShowSchmidtPixels();
        }
        BlendPalette(palette, 16, 16 - min(tTimer / 2, 16), RGB_WHITE);
        if (tTimer < BEAM_WIDTH * 2 + 3)
            break;
        PlayTowerThump(-300);
        tState++, tTimer = 0;
        break;
    case BURN_EMPTY:
        if (tTimer < 100)
            break;
        tState = BURN_DONE;
        ScriptContext_Enable();
        break;
    }
}

// Right after ShowStillPicture, while the screen is still black
void ShowSchmidt(void)
{
    sSchmidt = Alloc(sizeof(*sSchmidt));
    if (sSchmidt == NULL)
        return;
    DecompressDataWithHeaderWram(sStrongholdDark_Gfx, sSchmidt->dark);
    DecompressDataWithHeaderWram(sStrongholdLit_Gfx, sSchmidt->lit);
    DecompressDataWithHeaderWram(sSchmidtBurns_Gfx, sSchmidt->figure);
    DrawSchmidt(FALSE, 0);
    ShowSchmidtPixels();
    CreateTask(Task_SchmidtBurns, 0);
}

static void StartSchmidtPart(u32 state)
{
    u32 taskId = FindTaskIdByFunc(Task_SchmidtBurns);

    if (taskId == TASK_NONE) // there was no room for the scene: a moment in the empty hall
        taskId = CreateTask(Task_SchmidtBurns, 0), state = BURN_EMPTY;
    gTasks[taskId].tState = state;
    gTasks[taskId].tTimer = 0;
    gTasks[taskId].tStep = 0;
}

// both need waitstate
void SchmidtBurns(void)
{
    StartSchmidtPart(BURN_CUBE);
}

void SchmidtGoes(void)
{
    StartSchmidtPart(BURN_BEAM);
}

#undef tState
#undef tTimer
#undef tStep
#undef tClock
