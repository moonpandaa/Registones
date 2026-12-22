#include "global.h"
#include "event_data.h"
#include "menu.h"
#include "palette.h"
#include "sound.h"
#include "task.h"
#include "trig.h"
#include "util.h"
#include "window.h"
#include "constants/rgb.h"
#include "constants/songs.h"
#include "constants/vars.h"

// Registones: the map of TITAN on the big machine in DR. RICHARDS' LAB, with one light for every stone that is still out there

#define SIGNAL_MAP_WIDTH    21
#define SIGNAL_MAP_HEIGHT   12
#define SIGNAL_MAP_PALETTE  13

#define NUM_SIGNALS 6

// Colours in the picture's palette
#define COLOR_LAND  3
#define COLOR_LIGHT 5 // to 10, one for each signal
#define COLOR_RING  11 // to 13, from the inside out
#define NUM_RINGS   3

static const u32 sSignalMap_Gfx[] = INCGFX_U32("graphics/signal_map/map.png", ".4bpp.smol");
static const u16 sSignalMap_Pal[] = INCGFX_U16("graphics/signal_map/map.png", ".gbapal");

// In the order of the lights: POWER, TIME, SPACE, MIND, REALITY, SOUL. A light is gone once its variable reaches the state
static const u16 sSignalVars[NUM_SIGNALS][2] =
{
    {VAR_UNUSED_0x408B, 2},
    {VAR_UNUSED_0x40B8, 2},
    {VAR_UNUSED_0x4091, 2},
    {VAR_MIND_STONE_STATE, 2},
    {VAR_SEAFLOOR_CAVERN_STATE, 2},
    {VAR_MT_VOR_STATE, 5},
};

#define tWindowId data[0]
#define tLights   data[1] // one bit for each light that is on
#define tRinging  data[2]
#define tTimer    data[3]

static void Task_SignalMap(u8 taskId)
{
    u32 i;
    s16 *data = gTasks[taskId].data;
    u32 slot = BG_PLTT_ID(SIGNAL_MAP_PALETTE);

    if (gPaletteFade.active)
        return;

    tTimer++;
    for (i = 0; i < NUM_SIGNALS; i++)
    {
        // Every light breathes at its own moment
        u32 dim = 5 + Sin((tTimer * 3 + i * 43) & 0xFF, 5);

        gPlttBufferUnfaded[slot + COLOR_LIGHT + i] = sSignalMap_Pal[COLOR_LAND];
        if (tLights & (1 << i))
            gPlttBufferUnfaded[slot + COLOR_LIGHT + i] = sSignalMap_Pal[COLOR_LIGHT + i];
        else
            dim = 0;
        BlendPalette(slot + COLOR_LIGHT + i, 1, dim, sSignalMap_Pal[COLOR_LAND]);
    }
    for (i = 0; i < NUM_RINGS; i++)
    {
        // A ring runs outwards, again and again
        u32 age = (tTimer - i * 8) & 0x3F;
        u32 coeff = (tRinging && age < 24) ? 15 - age * 15 / 24 : 0;

        gPlttBufferUnfaded[slot + COLOR_RING + i] = sSignalMap_Pal[1];
        BlendPalette(slot + COLOR_RING + i, 1, coeff, sSignalMap_Pal[COLOR_LIGHT]);
    }
    if (tRinging && (tTimer & 0x3F) == 0)
        PlaySE(SE_PIN);
}

static u32 CountLights(u32 lights)
{
    u32 count;
    for (count = 0; lights != 0; lights >>= 1)
        count += lights & 1;
    return count;
}

// VAR_0x8004: TRUE = every signal that is still out there, FALSE = none yet. Returns how many are lit
u32 ShowSignalMap(void)
{
    u32 i;
    u8 taskId;
    struct WindowTemplate template;

    if (FindTaskIdByFunc(Task_SignalMap) != TASK_NONE)
        return 0;

    taskId = CreateTask(Task_SignalMap, 80);
    if (gSpecialVar_0x8004)
    {
        for (i = 0; i < NUM_SIGNALS; i++)
        {
            if (VarGet(sSignalVars[i][0]) < sSignalVars[i][1])
                gTasks[taskId].tLights |= 1 << i;
        }
        gTasks[taskId].tRinging = gTasks[taskId].tLights & 1;
    }

    template = CreateWindowTemplate(0, 4, 1, SIGNAL_MAP_WIDTH, SIGNAL_MAP_HEIGHT, SIGNAL_MAP_PALETTE, 1);
    gTasks[taskId].tWindowId = AddWindow(&template);
    LoadPalette(sSignalMap_Pal, BG_PLTT_ID(SIGNAL_MAP_PALETTE), PLTT_SIZE_4BPP);
    Task_SignalMap(taskId);
    SetStandardWindowBorderStyle(gTasks[taskId].tWindowId, FALSE);
    CopyToWindowPixelBuffer(gTasks[taskId].tWindowId, sSignalMap_Gfx, 0, 0);
    PutWindowTilemap(gTasks[taskId].tWindowId);
    CopyWindowToVram(gTasks[taskId].tWindowId, COPYWIN_FULL);
    return CountLights(gTasks[taskId].tLights);
}

void LightNextSignal(void)
{
    u8 taskId = FindTaskIdByFunc(Task_SignalMap);

    if (taskId == TASK_NONE)
        return;
    gTasks[taskId].tLights = (gTasks[taskId].tLights << 1) | 1;
    PlaySE(SE_CLICK);
}

void RingLoudestSignal(void)
{
    u8 taskId = FindTaskIdByFunc(Task_SignalMap);

    if (taskId == TASK_NONE)
        return;
    gTasks[taskId].tTimer = -1;
    gTasks[taskId].tRinging = TRUE;
}

void HideSignalMap(void)
{
    u8 taskId = FindTaskIdByFunc(Task_SignalMap);

    if (taskId == TASK_NONE)
        return;
    ClearStdWindowAndFrame(gTasks[taskId].tWindowId, TRUE);
    RemoveWindow(gTasks[taskId].tWindowId);
    DestroyTask(taskId);
}
