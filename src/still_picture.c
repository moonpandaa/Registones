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

static const u32 sGoldMan_Gfx[] = INCGFX_U32("graphics/still_pictures/gold_man.png", ".4bpp.smol");
static const u16 sGoldMan_Pal[] = INCGFX_U16("graphics/still_pictures/gold_man.png", ".gbapal");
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
    {sGoldMan_Gfx, sGoldMan_Pal},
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

bool32 IsStillPictureUp(void)
{
    return sStillWindowId != 0;
}

void HideStillPicture(void)
{
    if (sStillWindowId == 0)
        return;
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
    u8 dark[STILL_BYTES];
    u8 lit[STILL_BYTES];
    u8 shadow[SHADOW_SIZE * SHADOW_SIZE * 4 / 2];
};

enum { STERN_WAIT, STERN_WALK, STERN_STAND, STERN_EYES, STERN_LAMP, STERN_DONE };

static EWRAM_DATA struct SternScene *sStern = NULL;

// how long the lamp is on, off, on, off... until it stays on
static const u8 sLampFrames[] = {4, 34, 3, 12, 3, 42, 4, 8};

static bool32 IsBehindTube(u32 x, u32 y)
{
    return x >= 156 && x <= 192 && y >= 15 && y <= 78;
}

static void ShowSternPixels(const u8 *pixels)
{
    CpuFastCopy(pixels, (void *)GetWindowAttribute(sStillWindowId - 1, WINDOW_TILE_DATA), STILL_BYTES);
}

static void DrawSternShadow(u32 left, u32 top, u32 pose)
{
    u8 *dest = (u8 *)GetWindowAttribute(sStillWindowId - 1, WINDOW_TILE_DATA);
    const u8 *src = &sStern->shadow[pose * SHADOW_SIZE * SHADOW_SIZE / 2];
    u32 x, y;

    ShowSternPixels(sStern->dark);
    for (y = 0; y < SHADOW_SIZE && top + y < STILL_HEIGHT * 8; y++)
    {
        for (x = 0; x < SHADOW_SIZE; x++)
        {
            u32 toX = left + x, toY = top + y;
            u32 color = (src[((y / 8) * 8 + x / 8) * TILE_SIZE_4BPP + (y % 8) * 4 + (x % 8) / 2] >> ((x % 2) * 4)) & 0xF;
            u8 *pixel;

            if (color == 0 || toX >= STILL_WIDTH * 8 || IsBehindTube(toX, toY))
                continue;
            if (color == SHADOW_BLACK)
                color = 0;
            pixel = &dest[((toY / 8) * STILL_WIDTH + toX / 8) * TILE_SIZE_4BPP + (toY % 8) * 4 + (toX % 8) / 2];
            if (toX % 2)
                *pixel = (*pixel & 0x0F) | (color << 4);
            else
                *pixel = (*pixel & 0xF0) | color;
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
