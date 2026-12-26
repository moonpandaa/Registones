#include "global.h"
#include "bg.h"
#include "decompress.h"
#include "event_data.h"
#include "field_name_box.h"
#include "gpu_regs.h"
#include "m4a.h"
#include "main.h"
#include "malloc.h"
#include "menu.h"
#include "palette.h"
#include "random.h"
#include "script.h"
#include "sound.h"
#include "task.h"
#include "trig.h"
#include "util.h"
#include "window.h"
#include "constants/rgb.h"
#include "constants/songs.h"
#include "constants/sound.h"
#include "constants/species.h"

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
static const u32 sHollow_Gfx[] = INCGFX_U32("graphics/still_pictures/hollow.png", ".4bpp.smol");
static const u16 sHollow_Pal[] = INCGFX_U16("graphics/still_pictures/hollow.png", ".gbapal");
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
static const u32 sHeraldLit_Gfx[] = INCGFX_U32("graphics/still_pictures/herald_lit.png", ".4bpp.smol");
static const u32 sJamesPeople_Gfx[] = INCGFX_U32("graphics/still_pictures/james_people.png", ".4bpp.smol");
static const u32 sRoundGlow_Gfx[] = INCGFX_U32("graphics/still_pictures/round_glow.png", ".4bpp");
static const u32 sHerald_Gfx[] = INCGFX_U32("graphics/still_pictures/herald.png", ".4bpp.smol");
static const u16 sHerald_Pal[] = INCGFX_U16("graphics/still_pictures/herald.png", ".gbapal");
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
static const u32 sHollowPeople_Gfx[] = INCGFX_U32("graphics/still_pictures/hollow_people.png", ".4bpp.smol");
static const u32 sCubeGlow_Gfx[] = INCGFX_U32("graphics/still_pictures/cube_glow.png", ".4bpp");
static const u16 sCubeGlow_Pal[] = INCGFX_U16("graphics/still_pictures/cube_glow.png", ".gbapal");
static const u32 sHeraldPeople_Gfx[] = INCGFX_U32("graphics/still_pictures/herald_people.png", ".4bpp.smol");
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
    {sHollow_Gfx, sHollow_Pal},
    {sRail_Gfx, sRail_Pal},
    {sRailAlone_Gfx, sRailAlone_Pal},
    {sExpoDusk_Gfx, sExpoDusk_Pal},
    {sVoid_Gfx, sVoid_Pal},
    {sHerald_Gfx, sHerald_Pal},
    {sHeraldLit_Gfx, sHerald_Pal},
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
static void EndHollowScene(void);
static void EndHeraldScene(void);
static void EndForNothingScene(void);
static void EndGlow(void);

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
    EndHollowScene();
    EndHeraldScene();
    EndForNothingScene();
    EndGlow();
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

// A real see-through light: a sprite that is added to the picture behind it. The people of the map stay hidden,
// because nothing but this one sprite gets drawn (gOamLimit)
#define GLOW_SIZE       32
#define TAG_GLOW        0x5C0B

struct Glow
{
    u16 blendControl; // what the map had
    u16 blendAlpha;
    u16 tile;
    u8 palette;
    u8 oamLimit;
    bool8 isOn;
};

static EWRAM_DATA struct Glow sGlow = {0};

// Right after ShowStillPicture, while the screen is still black
static void StartGlow(const u32 *gfx, const u16 *colors)
{
    struct SpriteSheet sheet = {gfx, GLOW_SIZE * GLOW_SIZE / 2, TAG_GLOW};
    u32 palette = LoadSpritePaletteWithTag(colors, TAG_GLOW);

    if (palette == 0xFF)
        return;
    LoadSpriteSheet(&sheet);
    if (GetSpriteTileStartByTag(TAG_GLOW) == 0xFFFF)
    {
        FreeSpritePaletteByTag(TAG_GLOW);
        return;
    }
    CpuFill16(RGB_BLACK, &gPlttBufferFaded[OBJ_PLTT_ID(palette)], PLTT_SIZE_4BPP);
    sGlow.tile = GetSpriteTileStartByTag(TAG_GLOW);
    sGlow.palette = palette;
    sGlow.blendControl = GetGpuReg(REG_OFFSET_BLDCNT);
    sGlow.blendAlpha = GetGpuReg(REG_OFFSET_BLDALPHA);
    sGlow.oamLimit = gOamLimit;
    sGlow.isOn = TRUE;
    gOamLimit = 0;
}

static void EndGlow(void)
{
    if (!sGlow.isOn)
        return;
    sGlow.isOn = FALSE;
    gOamLimit = sGlow.oamLimit;
    gMain.oamBuffer[0] = gDummyOamData;
    FreeSpriteTilesByTag(TAG_GLOW);
    FreeSpritePaletteByTag(TAG_GLOW);
    SetGpuReg(REG_OFFSET_BLDCNT, sGlow.blendControl);
    SetGpuReg(REG_OFFSET_BLDALPHA, sGlow.blendAlpha);
}

// Every frame. "light" is 0 to 16
static void ShowGlow(s32 x, s32 y, u32 light)
{
    struct OamData glow = gDummyOamData;

    if (!sGlow.isOn)
        return;
    glow.x = x;
    glow.y = y;
    glow.affineMode = ST_OAM_AFFINE_OFF;
    glow.objMode = ST_OAM_OBJ_BLEND;
    glow.shape = SPRITE_SHAPE(32x32);
    glow.size = SPRITE_SIZE(32x32);
    glow.tileNum = sGlow.tile;
    glow.paletteNum = sGlow.palette;
    glow.priority = 0;
    gMain.oamBuffer[0] = glow;
    SetGpuReg(REG_OFFSET_BLDCNT, BLDCNT_TGT2_BG0 | BLDCNT_TGT2_BD);
    SetGpuReg(REG_OFFSET_BLDALPHA, BLDALPHA_BLEND(light, 16));
    SetGpuRegBits(REG_OFFSET_DISPCNT, DISPCNT_OBJ_ON);
}

// SCHMIDT and his CUBE after the sixth fight (picture 24, scripts/gyms/schmidt_burns.py). ShowSchmidt right after
// ShowStillPicture. SchmidtBurns: the CUBE wakes up, his shadow on the wall is a skull, and his face comes off.
// SchmidtGoes: the CUBE drops into his open hand, he turns blue and goes out like an old television. The CUBE and
// the face stay.
#define SCHMIDT_COL     10  // in tiles
#define SCHMIDT_TOP     36
#define SCHMIDT_BLACK   15  // the green of the banners
#define SCHMIDT_POSES   13
#define SCHMIDT_SKULL   10
#define SCHMIDT_FACE    11  // nothing but the face on the floor
#define SCHMIDT_OPEN    12  // his open hand, without the CUBE
#define SCHMIDT_LEFT    (SCHMIDT_COL * 8)
#define SCHMIDT_MIDDLE  114
#define SCHMIDT_HEART   68
#define SCHMIDT_FEET    57  // his shadow starts here
#define CUBE_LEFT       9   // the CUBE in the figure with the skull
#define CUBE_TOP        5
#define CUBE_WIDTH      15
#define CUBE_HEIGHT     14
#define PALM_X          (-2) // from where it floats
#define PALM_Y          9
#define CARPET_X        14
#define CARPET_Y        43
#define LINE_WIDTH      58  // from the middle to each side
#define WALL_FIRST      2
#define WALL_COUNT      3

struct SchmidtScene
{
    ALIGNED(4) u8 dark[STILL_BYTES];
    ALIGNED(4) u8 lit[STILL_BYTES];
    ALIGNED(4) u32 figure[SCHMIDT_POSES * FIGURE_WORDS];
    s16 cubeX; // from where it floats
    s16 cubeY;
};

enum { BURN_IDLE, BURN_CUBE, BURN_SHADOW, BURN_FACE, BURN_SKULL, BURN_OPEN, BURN_ZAP, BURN_SHUT, BURN_FALL, BURN_EMPTY, BURN_DONE };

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
    {
        DestroyTask(taskId);
        ChangeBgX(0, 0, BG_COORD_SET);
    }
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

// Glass on the floor
static void PlayClink(s32 pitch, u32 volume)
{
    m4aSongNumStart(SE_RS_CLINK);
    m4aMPlayImmInit(&gMPlayInfo_SE1);
    m4aMPlayVolumeControl(&gMPlayInfo_SE1, TRACKS_ALL, volume);
    m4aMPlayPitchControl(&gMPlayInfo_SE1, TRACKS_ALL, pitch);
}

static void DrawCube(s32 x, s32 y)
{
    const u8 *figure = (const u8 *)&sSchmidt->figure[SCHMIDT_SKULL * FIGURE_WORDS];
    s32 i, j;

    sSchmidt->cubeX = x;
    sSchmidt->cubeY = y;
    for (j = 0; j < CUBE_HEIGHT; j++)
    {
        for (i = 0; i < CUBE_WIDTH; i++)
        {
            u32 color = GetPixel(figure, FIGURE_SIZE / 8, CUBE_LEFT + i, CUBE_TOP + j);

            if (color != 0)
                SetPixelInside(SCHMIDT_LEFT + CUBE_LEFT + x + i, SCHMIDT_TOP + CUBE_TOP + y + j, color);
        }
    }
}

// A crooked line of light
static void DrawSpark(s32 x, s32 y, s32 toX, s32 toY)
{
    s32 step, away = 0;

    for (step = 0; step < 24; step++)
    {
        s32 atX = x + (toX - x) * step / 24;
        s32 atY = y + (toY - y) * step / 24;

        away += (s32)(Random() % 3) - 1;
        SetPixelInside(atX, atY + away, 11);
        SetPixelInside(atX + 1, atY + away, 10);
    }
}

// His body in the blue of the CUBE, as far as "radius" from his hand
static void DrawBlueSchmidt(s32 radius)
{
    static const u8 sBlue[16] = {0, 8, 8, 9, 9, 8, 9, 10, 9, 10, 11, 11, 10, 9, 11, 0};
    const u8 *figure = (const u8 *)&sSchmidt->figure[SCHMIDT_OPEN * FIGURE_WORDS];
    u8 *pixels = GetStillPixels();
    s32 x, y;

    for (y = 0; y < SCHMIDT_FEET; y++)
    {
        for (x = 0; x < FIGURE_SIZE; x++)
        {
            u32 color = GetPixel(figure, FIGURE_SIZE / 8, x, y);

            if (color != 0 && (x - 14) * (x - 14) + (y - 24) * (y - 24) < radius * radius)
                SetPixel(pixels, SCHMIDT_LEFT + x, SCHMIDT_TOP + y, sBlue[color]);
        }
    }
}

// The same body squeezed together from above and below, nothing but light
static void DrawSqueezedSchmidt(s32 height, s32 width)
{
    const u8 *figure = (const u8 *)&sSchmidt->figure[SCHMIDT_OPEN * FIGURE_WORDS];
    u8 *pixels = GetStillPixels();
    s32 x, y;

    for (y = 0; y < height; y++)
    {
        for (x = 0; x < width; x++)
        {
            u32 color = GetPixel(figure, FIGURE_SIZE / 8, x * FIGURE_SIZE / width, y * SCHMIDT_FEET / height);

            if (color != 0)
                SetPixel(pixels, SCHMIDT_MIDDLE - width / 2 + x, SCHMIDT_HEART - height / 2 + y, color == SCHMIDT_BLACK ? 10 : 11);
        }
    }
}

static void DrawShine(s32 width, s32 height)
{
    s32 i, j;

    for (i = -width; i <= width; i++)
    {
        s32 thick = abs(i) * 3 < width ? 1 : 0;

        for (j = -thick; j <= thick; j++)
            SetPixelInside(SCHMIDT_MIDDLE + i, SCHMIDT_HEART + j, abs(i) * 3 < width * 2 ? 11 : 10);
    }
    for (i = -height; i <= height; i++)
    {
        s32 thick = abs(i) * 3 < height ? 1 : 0;

        for (j = -thick; j <= thick; j++)
            SetPixelInside(SCHMIDT_MIDDLE + j, SCHMIDT_HEART + i, abs(i) * 3 < height * 2 ? 11 : 10);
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
    if (sSchmidt != NULL)
        ShowGlow(SCHMIDT_LEFT + 1 + sSchmidt->cubeX, SCHMIDT_TOP - 4 + sSchmidt->cubeY, 11 + Sin((tClock * 3) & 0xFF, 3));
    // the light of the CUBE is never quite still
    if (!gPaletteFade.active && tClock % 3 == 0 && tState < BURN_FALL)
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
    case BURN_OPEN: // he opens his fingers, and it drops
        if (tTimer == 1)
        {
            DrawSchmidt(TRUE, SCHMIDT_OPEN);
            DrawFigure(GetStillPixels(), &sSchmidt->figure[SCHMIDT_FACE * FIGURE_WORDS], SCHMIDT_COL, SCHMIDT_TOP, SCHMIDT_BLACK);
            CpuFastCopy(GetStillPixels(), sSchmidt->lit, STILL_BYTES); // from here on he stands there like this
        }
        if (tTimer % 2 == 1)
        {
            s32 fall = max(tTimer - 70, 0);

            fall = min(fall * fall / 10, PALM_Y);
            CpuFastCopy(sSchmidt->lit, GetStillPixels(), STILL_BYTES);
            DrawCube(PALM_X * fall / PALM_Y, tTimer < 70 ? -(Sin(tTimer * 4 & 0xFF, 2)) : fall);
            ShowSchmidtPixels();
            if (fall == PALM_Y && tStep == 0)
            {
                tStep = 1;
                PlayClink(-300, 90);
            }
        }
        if (tTimer < 110)
            break;
        tState++, tTimer = 0;
        break;
    case BURN_ZAP:
        if (tTimer == 1)
            PlaySE(SE_M_THUNDERBOLT);
        if (tTimer == 60)
            PlaySE(SE_M_THUNDERBOLT2);
        if (tTimer % 4 == 0)
        {
            u32 i;

            CpuFastCopy(sSchmidt->lit, GetStillPixels(), STILL_BYTES);
            DrawBlueSchmidt(tTimer);
            DrawCube(PALM_X, PALM_Y);
            for (i = 0; i < 3; i++)
                DrawSpark(SCHMIDT_LEFT + 14, SCHMIDT_TOP + 22, SCHMIDT_LEFT + 18 + Random() % 36, SCHMIDT_TOP + 2 + Random() % 52);
            ShowSchmidtPixels();
        }
        ChangeBgX(0, (tTimer % 4 < 2 ? 1 : -1) * 256, BG_COORD_SET);
        if (tTimer < 100)
            break;
        ChangeBgX(0, 0, BG_COORD_SET);
        // the hall without him
        DecompressDataWithHeaderWram(sStrongholdLit_Gfx, sSchmidt->lit);
        PlaySE(SE_M_TELEPORT);
        tState++, tTimer = 0, tStep = 0;
        break;
    case BURN_SHUT: // the picture falls together to a line, the line to a star, and the star goes out
        if (tTimer < 2)
            break;
        tTimer = 0;
        tStep++;
        CpuFastCopy(tStep <= 8 ? sSchmidt->lit : sSchmidt->dark, GetStillPixels(), STILL_BYTES);
        DrawFigure(GetStillPixels(), &sSchmidt->figure[SCHMIDT_FACE * FIGURE_WORDS], SCHMIDT_COL, SCHMIDT_TOP, SCHMIDT_BLACK);
        if (tStep <= 8)
            DrawSqueezedSchmidt(SCHMIDT_FEET - tStep * 6 - tStep / 2, FIGURE_SIZE + tStep * 4);
        else if (tStep <= 18)
            DrawShine(LINE_WIDTH - (tStep - 9) * 6, 1);
        else if (tStep <= 23)
            DrawShine(4 + (tStep - 18) * 3, 4 + (tStep - 18) * 5);
        else if (tStep <= 32)
            DrawShine((33 - tStep) * 2, (33 - tStep) * 3);
        DrawCube(PALM_X, PALM_Y);
        ShowSchmidtPixels();
        if (tStep == 19)
            PlaySE(SE_M_DETECT);
        if (tStep < 46)
            break;
        tState++, tTimer = 0, tStep = 0;
        break;
    case BURN_FALL:
        if (tTimer % 2 == 0)
        {
            static const u8 sBounces[] = {0, 5, 8, 9, 8, 5, 0, 2, 3, 2, 0}; // it lands at 0, 6 and 10
            s32 time = tTimer / 2;
            s32 down = PALM_Y + time * time / 2;

            if (down >= CARPET_Y)
            {
                if (tStep == 0 || tStep == 6 || tStep == 10)
                    PlayClink(tStep * 60, 256 - tStep * 18);
                down = CARPET_Y - sBounces[tStep];
                if (tStep < ARRAY_COUNT(sBounces) - 1)
                    tStep++;
            }
            CpuFastCopy(sSchmidt->dark, GetStillPixels(), STILL_BYTES);
            DrawFigure(GetStillPixels(), &sSchmidt->figure[SCHMIDT_FACE * FIGURE_WORDS], SCHMIDT_COL, SCHMIDT_TOP, SCHMIDT_BLACK);
            DrawCube(PALM_X + (CARPET_X - PALM_X) * (down - PALM_Y) / (CARPET_Y - PALM_Y), down);
            ShowSchmidtPixels();
        }
        if (tTimer < 60)
            break;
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
    sSchmidt->cubeX = 0;
    sSchmidt->cubeY = 0;
    StartGlow(sCubeGlow_Gfx, sCubeGlow_Pal);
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
    StartSchmidtPart(BURN_OPEN);
}

#undef tState
#undef tTimer
#undef tStep
#undef tClock

// ULKA HOLLOW (picture 5, scripts/missions/last/hollow.py). ShowHollow right after ShowStillPicture, with VAR_0x8005:
// 0 = the last drop of VILE on its own, and DropIsFound lets somebody walk up to it. 1 = CLYDE and the drop,
// and ClydeChanges turns him into HEMORAGE.
#define HOLLOW_COL      11  // in tiles
#define HOLLOW_LEFT     (HOLLOW_COL * 8)
#define HOLLOW_TOP      36
#define HOLLOW_BLACK    7   // the blue of the lake
#define DROP_SIZE       32
#define DROP_TOP        68
#define DROP_LEFT       56
#define DROP_AT_BOOTS   100
#define CHEST_X         32
#define CHEST_Y         28
#define FIGURE_FAR      56  // from his chest to the end of the claw
#define FOUND_FROM      8   // tiles to the right, in the dark

struct HollowScene
{
    ALIGNED(4) u8 cave[STILL_BYTES];
    ALIGNED(4) u32 figure[6 * FIGURE_WORDS];
};

enum
{
    HOLLOW_CRAWL, HOLLOW_FOUND, HOLLOW_FOUND_STAND, HOLLOW_FOUND_STAYS,
    HOLLOW_WAIT, HOLLOW_LEAP, HOLLOW_CLIMB, HOLLOW_HEARTBEAT, HOLLOW_BURST, HOLLOW_RED, HOLLOW_ROAR, HOLLOW_STAYS
};
enum { CLYDE_HIMSELF, CLYDE_COVERED, HEMORAGE_BLACK, HEMORAGE_RED, HEMORAGE_CLAW, THE_DROP };
enum { DROP_ROUND, DROP_FLAT, DROP_TALL, DROP_LEAPS };

static EWRAM_DATA struct HollowScene *sHollow = NULL;

static const u8 sDropCrawl[] = {DROP_ROUND, DROP_FLAT, DROP_ROUND, DROP_TALL};
static const u8 sGooEdge[] = {0, 2, 5, 3, 1, 4, 7, 4, 2, 0, 3, 6, 2, 1, 5, 2};

static void Task_Hollow(u8 taskId);

static void EndHollowScene(void)
{
    u32 taskId = FindTaskIdByFunc(Task_Hollow);

    if (taskId != TASK_NONE)
    {
        DestroyTask(taskId);
        ChangeBgX(0, 0, BG_COORD_SET);
    }
    TRY_FREE_AND_SET_NULL(sHollow);
}

static void DrawCave(void)
{
    CpuFastCopy(sHollow->cave, GetStillPixels(), STILL_BYTES);
}

static void ShowCave(void)
{
    CopyWindowToVram(sStillWindowId - 1, COPYWIN_GFX);
}

static void DrawHollowFigure(u32 col, u32 pose)
{
    DrawFigure(GetStillPixels(), &sHollow->figure[pose * FIGURE_WORDS], col, HOLLOW_TOP, HOLLOW_BLACK);
}

static void DrawDrop(s32 left, s32 top, u32 look)
{
    const u8 *drop = (const u8 *)&sHollow->figure[THE_DROP * FIGURE_WORDS];
    u32 x, y;

    for (y = 0; y < DROP_SIZE; y++)
    {
        for (x = 0; x < DROP_SIZE; x++)
        {
            u32 color = GetPixel(drop, FIGURE_SIZE / 8, x + look % 2 * DROP_SIZE, y + look / 2 * DROP_SIZE);

            if (color != 0)
                SetPixelInside(left + x, top + y, color == HOLLOW_BLACK ? 0 : color);
        }
    }
}

// Somebody of whom you only see the outline
static void DrawStranger(u32 col)
{
    const u8 *figure = (const u8 *)sHollow->figure;
    u8 *pixels = GetStillPixels();
    u32 x, y;

    for (y = 0; y < FIGURE_SIZE; y++)
    {
        for (x = 0; x < FIGURE_SIZE; x++)
        {
            if (GetPixel(figure, FIGURE_SIZE / 8, x, y) != 0)
                SetPixel(pixels, col * 8 + x, HOLLOW_TOP + y, 0);
        }
    }
}

// The new pose has come up from the boots as far as "height"
static void DrawClimbing(s32 height)
{
    const u8 *figure = (const u8 *)sHollow->figure;
    u8 *pixels = GetStillPixels();
    s32 x, y;

    for (y = 0; y < FIGURE_SIZE; y++)
    {
        for (x = 0; x < FIGURE_SIZE; x++)
        {
            u32 pose = FIGURE_SIZE - y < height + sGooEdge[x / 2 % ARRAY_COUNT(sGooEdge)] ? CLYDE_COVERED : CLYDE_HIMSELF;
            u32 color = GetPixel(figure, FIGURE_SIZE / 8, x, pose * FIGURE_SIZE + y);

            if (color != 0)
                SetPixel(pixels, HOLLOW_LEFT + x, HOLLOW_TOP + y, color == HOLLOW_BLACK ? 0 : color);
        }
    }
}

// The new pose spreads from his chest
static void DrawSpreading(u32 from, u32 to, s32 radius)
{
    const u8 *figure = (const u8 *)sHollow->figure;
    u8 *pixels = GetStillPixels();
    s32 x, y;

    for (y = 0; y < FIGURE_SIZE; y++)
    {
        for (x = 0; x < FIGURE_SIZE; x++)
        {
            s32 reach = radius + sGooEdge[(x + y) / 2 % ARRAY_COUNT(sGooEdge)];
            u32 pose = (x - CHEST_X) * (x - CHEST_X) + (y - CHEST_Y) * (y - CHEST_Y) < reach * reach ? to : from;
            u32 color = GetPixel(figure, FIGURE_SIZE / 8, x, pose * FIGURE_SIZE + y);

            if (color != 0)
                SetPixel(pixels, HOLLOW_LEFT + x, HOLLOW_TOP + y, color == HOLLOW_BLACK ? 0 : color);
        }
    }
}

// Only the cave and the lake, not the moon and not him
static void ReddenCave(u32 amount)
{
    u32 palette = BG_PLTT_ID(STILL_PALETTE);

    BlendPalette(palette + 1, 5, amount, RGB(20, 1, 4));
    BlendPalette(palette + HOLLOW_BLACK, 1, amount, RGB(20, 1, 4));
    BlendPalette(palette + 15, 1, amount, RGB(20, 1, 4));
}

static void ShakeStill(u32 time, s32 strength)
{
    ChangeBgX(0, (time % 4 < 2 ? strength : -strength) * 256, BG_COORD_SET);
}

#define tState data[0]
#define tTimer data[1]
#define tStep  data[2]
#define tClock data[3]

static void Task_Hollow(u8 taskId)
{
    s16 *data = gTasks[taskId].data;

    tTimer++;
    tClock++;
    switch (tState)
    {
    case HOLLOW_CRAWL: // to the right, a little at a time, until somebody finds it
        if (tTimer < 14)
            break;
        tTimer = 0;
        tStep++;
        DrawCave();
        DrawDrop(min(tStep, DROP_LEFT), DROP_TOP, sDropCrawl[tStep % ARRAY_COUNT(sDropCrawl)]);
        ShowCave();
        break;
    case HOLLOW_FOUND:
        if (tTimer < 24)
            break;
        tTimer = 0;
        DrawCave();
        DrawDrop(DROP_LEFT, DROP_TOP, DROP_ROUND);
        DrawStranger(HOLLOW_COL + FOUND_FROM - tStep);
        ShowCave();
        PlaySternFootstep(150 + tStep * 12);
        if (++tStep > FOUND_FROM)
            tState++;
        break;
    case HOLLOW_FOUND_STAND:
        if (tTimer == 40)
        {
            // it looks up
            DrawCave();
            DrawDrop(DROP_LEFT, DROP_TOP, DROP_TALL);
            DrawStranger(HOLLOW_COL);
            ShowCave();
        }
        if (tTimer < 80)
            break;
        tState++;
        ScriptContext_Enable();
        break;
    case HOLLOW_WAIT:
        if (tTimer < 50)
            break;
        tState++, tTimer = 0, tStep = 0;
        break;
    case HOLLOW_LEAP:
        if (tTimer < 5)
            break;
        tTimer = 0;
        tStep++;
        DrawCave();
        DrawHollowFigure(HOLLOW_COL, CLYDE_HIMSELF);
        if (tStep <= 6)
            DrawDrop(DROP_LEFT + tStep, DROP_TOP, tStep < 4 ? DROP_FLAT : DROP_TALL);
        else if (tStep <= 16)
            DrawDrop(DROP_LEFT + 6 + (tStep - 6) * (DROP_AT_BOOTS - DROP_LEFT - 6) / 10, DROP_TOP - Sin((tStep - 6) * 128 / 10, 26), DROP_LEAPS);
        ShowCave();
        if (tStep == 7)
            PlaySE(SE_M_BUBBLE3);
        if (tStep < 17)
            break;
        PlaySE(SE_M_ACID_ARMOR);
        tState++, tTimer = 0, tStep = 0;
        break;
    case HOLLOW_CLIMB:
        if (tTimer < 5)
            break;
        tTimer = 0;
        tStep += 2;
        DrawCave();
        DrawClimbing(tStep);
        ShowCave();
        if (tStep % 16 == 8)
            PlaySE(SE_M_BUBBLE);
        if (tStep < FIGURE_SIZE)
            break;
        tState++, tTimer = 0, tStep = 0;
        break;
    case HOLLOW_HEARTBEAT: // quicker and quicker, and every beat is a little redder
        ReddenCave(max(4 + tStep - tTimer / 3, 0));
        if (tTimer < 60 - tStep * 7)
            break;
        tTimer = 0;
        PlayTowerThump(-600 + tStep * 40);
        if (++tStep < 8)
            break;
        PlaySE(SE_M_EXPLOSION);
        tState++, tTimer = 0, tStep = 0;
        break;
    case HOLLOW_BURST:
        ShakeStill(tTimer, 2);
        ReddenCave(max(11 - tTimer / 3, 0));
        if (tTimer % 4 != 0)
            break;
        tStep += 6;
        DrawCave();
        DrawSpreading(CLYDE_COVERED, HEMORAGE_BLACK, tStep);
        ShowCave();
        if (tStep < FIGURE_FAR)
            break;
        ChangeBgX(0, 0, BG_COORD_SET);
        tState++, tTimer = -50, tStep = 0;
        break;
    case HOLLOW_RED:
        if (tTimer < 4)
            break;
        tTimer = 0;
        tStep += 2;
        DrawCave();
        DrawSpreading(HEMORAGE_BLACK, HEMORAGE_RED, tStep);
        ShowCave();
        ReddenCave(min(tStep / 5, 9));
        if (tStep < FIGURE_FAR)
            break;
        tState++, tTimer = -20;
        break;
    case HOLLOW_ROAR:
        if (tTimer == 1)
            PlayCry_ByMode(SPECIES_EXPLOUD, 0, CRY_MODE_ROAR_1);
        if (tTimer > 0 && tTimer % 8 == 0 && tTimer <= 80)
        {
            DrawCave();
            DrawHollowFigure(HOLLOW_COL, tTimer % 16 == 0 ? HEMORAGE_RED : HEMORAGE_CLAW);
            ShowCave();
        }
        if (tTimer > 0 && tTimer < 70)
            ShakeStill(tTimer, 70 / 10 - tTimer / 10);
        if (tTimer < 110)
            break;
        ChangeBgX(0, 0, BG_COORD_SET);
        tState++, tTimer = 0;
        ScriptContext_Enable();
        break;
    }
}

// Right after ShowStillPicture, while the screen is still black
void ShowHollow(void)
{
    u32 taskId;

    sHollow = Alloc(sizeof(*sHollow));
    if (sHollow == NULL)
        return;
    CpuFastCopy(GetStillPixels(), sHollow->cave, STILL_BYTES);
    DecompressDataWithHeaderWram(sHollowPeople_Gfx, sHollow->figure);
    taskId = CreateTask(Task_Hollow, 0);
    if (gSpecialVar_0x8005 == 0)
    {
        DrawDrop(0, DROP_TOP, DROP_ROUND);
    }
    else
    {
        DrawHollowFigure(HOLLOW_COL, CLYDE_HIMSELF);
        DrawDrop(DROP_LEFT, DROP_TOP, DROP_ROUND);
        gTasks[taskId].tState = HOLLOW_STAYS;
    }
    ShowCave();
}

static void StartHollowPart(u32 state)
{
    u32 taskId = FindTaskIdByFunc(Task_Hollow);

    if (taskId == TASK_NONE) // there was no room for the scene: a moment in the empty cave
        taskId = CreateTask(Task_Hollow, 0), state = HOLLOW_ROAR;
    gTasks[taskId].tState = state;
    gTasks[taskId].tTimer = 0;
    gTasks[taskId].tStep = 0;
    if (sHollow == NULL)
        gTasks[taskId].tTimer = 100;
}

// both need waitstate
void DropIsFound(void)
{
    StartHollowPart(HOLLOW_FOUND);
}

void ClydeChanges(void)
{
    StartHollowPart(HOLLOW_WAIT);
}

#undef tState
#undef tTimer
#undef tStep
#undef tClock

// RICHARDS in VICTOR's hall (picture 10, scripts/post/victor/herald2.py). ShowHerald right after ShowStillPicture.
// HeraldTurns: he turns round, and it isn't his smile. HeraldGives: his arm goes all the way across the hall with the
// last glove, and VICTOR puts it on.
#define VICTOR_COL      3
#define HERALD_COL      17
#define HERALD_TOP      36
#define HERALD_BLACK    15  // gold
#define HERALD_POSES    7
#define GLOVE_WIDTH     16
#define GLOVE_HEIGHT    20
#define SHOULDER_X      162
#define SHOULDER_Y      64
#define ARM_FIRST       152
#define ARM_LAST        88
#define ARM_END_Y       60

struct HeraldScene
{
    ALIGNED(4) u8 dark[STILL_BYTES];
    ALIGNED(4) u8 lit[STILL_BYTES];
    ALIGNED(4) u32 figure[HERALD_POSES * FIGURE_WORDS];
};

enum { HERALD_IDLE, HERALD_WAIT, HERALD_EYES, HERALD_FIRES, HERALD_SMILES, HERALD_REACHES, HERALD_HOLDS, HERALD_PUTS_ON, HERALD_DONE };
enum { RICHARDS_BACK, RICHARDS_SHADOW, RICHARDS_EYES, RICHARDS_SMILES, VICTOR_SHADOW, VICTOR_GLOVE, THE_GLOVE };

static EWRAM_DATA struct HeraldScene *sHerald = NULL;

// how many tiles from each side are lit
static const u8 sFireReach[] = {5, 9, STILL_WIDTH / 2};

static void Task_Herald(u8 taskId);

static void EndHeraldScene(void)
{
    u32 taskId = FindTaskIdByFunc(Task_Herald);

    if (taskId != TASK_NONE)
    {
        DestroyTask(taskId);
        ChangeBgX(0, 0, BG_COORD_SET);
    }
    TRY_FREE_AND_SET_NULL(sHerald);
}

static void DrawHerald(u32 reach, u32 richards, u32 victor)
{
    u8 *pixels = GetStillPixels();
    u32 row, side = reach * TILE_SIZE_4BPP;

    CpuFastCopy(sHerald->dark, pixels, STILL_BYTES);
    for (row = 0; row < STILL_HEIGHT && reach != 0; row++)
    {
        u32 left = row * STILL_WIDTH * TILE_SIZE_4BPP;
        u32 right = left + (STILL_WIDTH - reach) * TILE_SIZE_4BPP;

        CpuFastCopy(&sHerald->lit[left], &pixels[left], side);
        CpuFastCopy(&sHerald->lit[right], &pixels[right], side);
    }
    DrawFigure(pixels, &sHerald->figure[victor * FIGURE_WORDS], VICTOR_COL, HERALD_TOP, HERALD_BLACK);
    DrawFigure(pixels, &sHerald->figure[richards * FIGURE_WORDS], HERALD_COL, HERALD_TOP, HERALD_BLACK);
}

static void ShowHeraldPixels(void)
{
    CopyWindowToVram(sStillWindowId - 1, COPYWIN_GFX);
}

// From his shoulder to "end", hanging down a little in the middle, with the glove (or only his hand on the way back)
static void DrawLongArm(s32 end, bool32 withGlove)
{
    static const u8 sSleeve[] = {0, 14, 14, 13, 13, 2, 0}; // from the light side to the dark one
    const u8 *glove = (const u8 *)&sHerald->figure[THE_GLOVE * FIGURE_WORDS];
    s32 length = SHOULDER_X - end;
    s32 endY = SHOULDER_Y + (ARM_END_Y - SHOULDER_Y) * length / (SHOULDER_X - ARM_LAST);
    s32 x, y;

    for (x = end; x <= SHOULDER_X; x++)
    {
        s32 way = x - end;
        s32 middle = endY + (SHOULDER_Y - endY) * way / length + way * (length - way) * 9 / (length * length / 4 + 1);

        for (y = 0; y < (s32)ARRAY_COUNT(sSleeve); y++)
            SetPixelInside(x, middle - 3 + y, sSleeve[y]);
    }
    for (y = withGlove ? 0 : 12; y < GLOVE_HEIGHT; y++)
    {
        for (x = withGlove ? 0 : 5; x < GLOVE_WIDTH; x++)
        {
            u32 color = GetPixel(glove, FIGURE_SIZE / 8, x, y + 1);

            if (color != 0)
                SetPixelInside(end - 11 + x, endY - 16 + y, color == HERALD_BLACK ? 0 : color);
        }
    }
}

#define tState data[0]
#define tTimer data[1]
#define tStep  data[2]

static void Task_Herald(u8 taskId)
{
    s16 *data = gTasks[taskId].data;
    u32 palette = BG_PLTT_ID(STILL_PALETTE);

    tTimer++;
    switch (tState)
    {
    case HERALD_IDLE:
        break;
    case HERALD_WAIT: // his back, for a long moment. Then he turns
        if (tTimer < 80)
            break;
        PlayTowerThump(-200);
        DrawHerald(0, RICHARDS_SHADOW, VICTOR_SHADOW);
        ShowHeraldPixels();
        tState++, tTimer = 0;
        break;
    case HERALD_EYES:
        if (tTimer < 70)
            break;
        if (tTimer == 70 || tTimer == 84)
        {
            DrawHerald(0, RICHARDS_EYES, VICTOR_SHADOW);
            ShowHeraldPixels();
        }
        else if (tTimer == 80)
        {
            // he blinks once
            DrawHerald(0, RICHARDS_SHADOW, VICTOR_SHADOW);
            ShowHeraldPixels();
        }
        if (tTimer == 70)
            PlayStoneChime(-900);
        if (tTimer < 140)
            break;
        tState++, tTimer = 0, tStep = 0;
        break;
    case HERALD_FIRES: // the fires light themselves, from the sides to him
        if (tTimer < 26)
            break;
        tTimer = 0;
        PlaySE(SE_M_FLAME_WHEEL);
        DrawHerald(sFireReach[tStep], tStep == ARRAY_COUNT(sFireReach) - 1 ? RICHARDS_SMILES : RICHARDS_EYES, VICTOR_SHADOW);
        ShowHeraldPixels();
        if (++tStep < ARRAY_COUNT(sFireReach))
            break;
        PlayTowerThump(-512);
        tState++;
        break;
    case HERALD_SMILES:
        BlendPalette(palette, 16, max(8 - tTimer / 3, 0), RGB(12, 31, 14));
        if (tTimer < 80)
            break;
        tState = HERALD_IDLE;
        ScriptContext_Enable();
        break;
    case HERALD_REACHES:
        if (tTimer < 3)
            break;
        tTimer = 0;
        tStep++;
        // slowly at first, like somebody who holds out a hand. And then it doesn't stop
        DrawHerald(STILL_WIDTH / 2, RICHARDS_SMILES, VICTOR_SHADOW);
        DrawLongArm(max(ARM_FIRST - tStep * tStep / 12, ARM_LAST), TRUE);
        ShowHeraldPixels();
        if (tStep == 6)
            PlaySE(SE_M_STRING_SHOT);
        if (ARM_FIRST - tStep * tStep / 12 > ARM_LAST)
            break;
        tState++, tTimer = 0;
        break;
    case HERALD_HOLDS:
        if (tTimer < 40)
            break;
        PlayTowerThump(-400);
        PlaySE(SE_M_HARDEN);
        tState++, tTimer = 0, tStep = 0;
        break;
    case HERALD_PUTS_ON:
        BlendPalette(palette, 16, max(14 - tTimer / 2, 0), RGB(14, 31, 16));
        ChangeBgX(0, tTimer < 28 ? (tTimer % 4 < 2 ? 2 : -2) * 256 : 0, BG_COORD_SET);
        if (tTimer % 3 == 1 && tStep <= 16)
        {
            // the arm goes home, and it's quick
            DrawHerald(STILL_WIDTH / 2, RICHARDS_SMILES, VICTOR_GLOVE);
            if (tStep < 16)
                DrawLongArm(ARM_LAST + 8 + tStep * 4, FALSE);
            ShowHeraldPixels();
            tStep++;
        }
        if (tTimer < 110)
            break;
        tState = HERALD_IDLE;
        ScriptContext_Enable();
        break;
    case HERALD_DONE:
        if (tTimer < 40)
            break;
        tState = HERALD_IDLE;
        ScriptContext_Enable();
        break;
    }
}

// Right after ShowStillPicture, while the screen is still black
void ShowHerald(void)
{
    sHerald = Alloc(sizeof(*sHerald));
    if (sHerald == NULL)
        return;
    CpuFastCopy(GetStillPixels(), sHerald->dark, STILL_BYTES);
    DecompressDataWithHeaderWram(sHeraldLit_Gfx, sHerald->lit);
    DecompressDataWithHeaderWram(sHeraldPeople_Gfx, sHerald->figure);
    DrawHerald(0, RICHARDS_BACK, VICTOR_SHADOW);
    ShowHeraldPixels();
    CreateTask(Task_Herald, 0);
}

static void StartHeraldPart(u32 state)
{
    u32 taskId = FindTaskIdByFunc(Task_Herald);

    if (taskId == TASK_NONE) // there was no room for the scene: a moment in the empty hall
        taskId = CreateTask(Task_Herald, 0), state = HERALD_DONE;
    gTasks[taskId].tState = state;
    gTasks[taskId].tTimer = 0;
    gTasks[taskId].tStep = 0;
}

// both need waitstate
void HeraldTurns(void)
{
    StartHeraldPart(HERALD_WAIT);
}

void HeraldGives(void)
{
    StartHeraldPart(HERALD_REACHES);
}

#undef tState
#undef tTimer
#undef tStep

// JAMES does it for nothing (picture 11 is VICTOR's hall again, scripts/post/victor/for_nothing2.py). ShowForNothing
// right after ShowStillPicture. StonesWakeUp: six lights in the glove. JamesLooks: he turns to you. JamesGoes: he
// comes apart into light, from his feet up, and only a mark is left.
#define JAMES_COL       14
#define GLOVE_LIGHT_X   64
#define GLOVE_LIGHT_Y   37
#define STONE_TIME      34
#define STONE_COUNT     6
#define GLOW_COLORS     9
#define SPARK_LIFE      20
#define GOING_TIME      215

enum { NOTHING_IDLE, NOTHING_STONES, NOTHING_LOOKS, NOTHING_LOOKED, NOTHING_GOES, NOTHING_GONE };
enum { JAMES_BACK, JAMES_FRONT, JAMES_MARK };

struct ForNothingScene
{
    ALIGNED(4) u8 hall[STILL_BYTES];
    ALIGNED(4) u32 figure[HERALD_POSES * FIGURE_WORDS]; // the ones of RICHARDS' scene. JAMES takes the first three
};

static EWRAM_DATA struct ForNothingScene *sForNothing = NULL;

static const u8 sStoneLights[STONE_COUNT + 1][3] = // the order they were found in, and all of them together
{
    {24, 6, 31}, {6, 31, 10}, {4, 14, 31}, {31, 28, 6}, {31, 4, 4}, {31, 16, 3}, {31, 31, 31},
};

static void Task_ForNothing(u8 taskId);

static void EndForNothingScene(void)
{
    u32 taskId = FindTaskIdByFunc(Task_ForNothing);

    if (taskId != TASK_NONE)
        DestroyTask(taskId);
    TRY_FREE_AND_SET_NULL(sForNothing);
}

static void SetGlowColor(u32 stone)
{
    const u8 *light = sStoneLights[stone];
    u32 i;

    if (!sGlow.isOn)
        return;
    for (i = 1; i <= GLOW_COLORS; i++)
    {
        u16 color = RGB(light[0] * i / GLOW_COLORS, light[1] * i / GLOW_COLORS, light[2] * i / GLOW_COLORS);

        gPlttBufferUnfaded[OBJ_PLTT_ID(sGlow.palette) + i] = color;
        if (sForNothing != NULL && FuncIsActiveTask(Task_ForNothing)) // else the screen is still black
            gPlttBufferFaded[OBJ_PLTT_ID(sGlow.palette) + i] = color;
    }
}

static void DrawForNothing(u32 james)
{
    void *pixels = GetStillPixels();

    CpuFastCopy(sForNothing->hall, pixels, STILL_BYTES);
    DrawFigure(pixels, &sForNothing->figure[VICTOR_GLOVE * FIGURE_WORDS], VICTOR_COL, HERALD_TOP, HERALD_BLACK);
    DrawFigure(pixels, &sForNothing->figure[james * FIGURE_WORDS], JAMES_COL, HERALD_TOP, HERALD_BLACK);
}

// Every bit of him has its own moment. After that it's a spark that floats up
static void DrawJamesGoing(s32 time)
{
    const u8 *figure = (const u8 *)&sForNothing->figure[JAMES_FRONT * FIGURE_WORDS];
    s32 x, y;

    for (y = 0; y < FIGURE_SIZE; y++)
    {
        for (x = 0; x < FIGURE_SIZE; x++)
        {
            u32 color = GetPixel(figure, FIGURE_SIZE / 8, x, y);
            u32 chance = (x * 37 + y * 91 + x * y * 7) % 32;
            s32 age = time - (FIGURE_SIZE - y) * 5 / 2 - chance;

            if (color == 0)
                continue;
            if (age < 0)
                SetPixelInside(JAMES_COL * 8 + x, HERALD_TOP + y, age > -5 ? 7 : color == HERALD_BLACK ? 0 : color);
            else if (age < SPARK_LIFE && chance % 3 == 0)
                SetPixelInside(JAMES_COL * 8 + x + Sin((age * 8 + chance * 8) & 0xFF, 3), HERALD_TOP + y - age * 3 / 2, age < SPARK_LIFE / 2 ? 7 : 6);
        }
    }
}

#define tState data[0]
#define tTimer data[1]
#define tStep  data[2]
#define tLight data[3]

static void Task_ForNothing(u8 taskId)
{
    s16 *data = gTasks[taskId].data;

    tTimer++;
    if (sForNothing != NULL)
        ShowGlow(GLOVE_LIGHT_X, GLOVE_LIGHT_Y, tLight);
    switch (tState)
    {
    case NOTHING_IDLE:
        break;
    case NOTHING_STONES:
        if (tTimer == 1)
        {
            SetGlowColor(tStep);
            PlayStoneChime(-1100 + tStep * 170);
        }
        tLight = tTimer < 8 ? tTimer * 2 : max(16 - (tTimer - 8) * 2 / 3, 3);
        if (tTimer < STONE_TIME)
            break;
        tTimer = 0;
        if (++tStep < STONE_COUNT)
            break;
        SetGlowColor(STONE_COUNT);
        PlayTowerThump(-400);
        tLight = 9;
        tState = NOTHING_IDLE;
        ScriptContext_Enable();
        break;
    case NOTHING_LOOKS:
        if (tTimer < 30)
            break;
        DrawForNothing(JAMES_FRONT);
        CopyWindowToVram(sStillWindowId - 1, COPYWIN_GFX);
        tState++, tTimer = 0;
        break;
    case NOTHING_LOOKED:
        if (tTimer < 60)
            break;
        tState = NOTHING_IDLE;
        ScriptContext_Enable();
        break;
    case NOTHING_GOES:
        tLight = min(9 + tTimer / 6, 16);
        if (tTimer == 1)
            PlaySE(SE_M_MOONLIGHT);
        if (tTimer % 3 == 0)
        {
            DrawForNothing(JAMES_MARK);
            DrawJamesGoing(tTimer);
            CopyWindowToVram(sStillWindowId - 1, COPYWIN_GFX);
        }
        if (tTimer < GOING_TIME)
            break;
        tState++, tTimer = 0;
        break;
    case NOTHING_GONE: // the light goes out, and nobody says anything
        tLight = max(16 - tTimer / 4, 0);
        if (tTimer < 150)
            break;
        tState = NOTHING_IDLE;
        ScriptContext_Enable();
        break;
    }
}

void ShowForNothing(void)
{
    sForNothing = Alloc(sizeof(*sForNothing));
    if (sForNothing == NULL)
        return;
    CpuFastCopy(GetStillPixels(), sForNothing->hall, STILL_BYTES);
    DecompressDataWithHeaderWram(sHeraldPeople_Gfx, sForNothing->figure);
    DecompressDataWithHeaderWram(sJamesPeople_Gfx, sForNothing->figure);
    StartGlow(sRoundGlow_Gfx, sHerald_Pal);
    SetGlowColor(0);
    DrawForNothing(JAMES_BACK);
    CopyWindowToVram(sStillWindowId - 1, COPYWIN_GFX);
    CreateTask(Task_ForNothing, 0);
}

static void StartForNothingPart(u32 state)
{
    u32 taskId = FindTaskIdByFunc(Task_ForNothing);

    if (taskId == TASK_NONE) // there was no room for the scene: a moment in the empty hall
        taskId = CreateTask(Task_ForNothing, 0), state = NOTHING_LOOKED;
    gTasks[taskId].tState = state;
    gTasks[taskId].tTimer = 0;
    gTasks[taskId].tStep = 0;
}

// all three need waitstate
void StonesWakeUp(void)
{
    StartForNothingPart(NOTHING_STONES);
}

void JamesLooks(void)
{
    StartForNothingPart(NOTHING_LOOKS);
}

void JamesGoes(void)
{
    StartForNothingPart(NOTHING_GOES);
}

#undef tState
#undef tTimer
#undef tStep
#undef tLight
