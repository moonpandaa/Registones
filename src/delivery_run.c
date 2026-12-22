#include "global.h"
#include "event_data.h"
#include "map_name_popup.h"
#include "menu.h"
#include "overworld.h"
#include "palette.h"
#include "script.h"
#include "sound.h"
#include "task.h"
#include "window.h"
#include "constants/event_objects.h"
#include "constants/maps.h"
#include "constants/songs.h"
#include "constants/vars.h"

// Registones: "Delivery Run" in QUEEN CITY. The SHAWARMA in the corner gets cold while you run.
// VAR_TEMP_1 is the stop you are running to (0 = no run, NUM_STOPS + 1 = all delivered), VAR_TEMP_2 the frames that are left,
// so a menu, a save or a talk in the middle doesn't break anything. Leaving the city ends the run.

#define NUM_STOPS        4
#define RUN_FRAMES       (26 * 60)

#define TIMER_PALETTE    13
#define TIMER_BASE_BLOCK 0x40
#define TIMER_WIDTH      10 // tiles
#define BAR_X            20
#define BAR_WIDTH        56
#define ICON_SIZE        16

// Colours in the picture's palette
#define COLOR_PAPER 1
#define COLOR_HOT   12
#define COLOR_WARM  13
#define COLOR_COLD  14
#define COLOR_FRAME 15

extern const u8 DeliveryRun_EventScript_Cold[];

static const u8 sLunch_Gfx[] = INCGFX_U8("graphics/delivery_run/lunch.png", ".4bpp"); // two pictures: the steam moves
static const u16 sLunch_Pal[] = INCGFX_U16("graphics/delivery_run/lunch.png", ".gbapal");

#define tWindowId data[0]
#define tReady    data[1]
#define tBar      data[2]
#define tSteam    data[3]

static bool32 IsRunning(void)
{
    u32 stop = VarGet(VAR_TEMP_1);

    return gSaveBlock1Ptr->location.mapGroup == MAP_GROUP(MAP_MAUVILLE_CITY)
        && gSaveBlock1Ptr->location.mapNum == MAP_NUM(MAP_MAUVILLE_CITY)
        && stop >= 1 && stop <= NUM_STOPS;
}

static void DrawTimer(s16 *data, u32 framesLeft)
{
    u32 steam = (framesLeft / 16) & 1;
    u32 bar = (framesLeft * BAR_WIDTH + RUN_FRAMES - 1) / RUN_FRAMES;
    u32 color = COLOR_HOT;

    if (steam == tSteam && bar == tBar)
        return;

    tSteam = steam;
    tBar = bar;
    if (framesLeft < RUN_FRAMES / 4)
        color = COLOR_COLD;
    else if (framesLeft < RUN_FRAMES / 2)
        color = COLOR_WARM;

    FillWindowPixelBuffer(tWindowId, PIXEL_FILL(COLOR_PAPER));
    BlitBitmapRectToWindow(tWindowId, sLunch_Gfx, steam * ICON_SIZE, 0, ICON_SIZE * 2, ICON_SIZE, 1, 0, ICON_SIZE, ICON_SIZE);
    FillWindowPixelRect(tWindowId, PIXEL_FILL(COLOR_FRAME), BAR_X - 1, 4, BAR_WIDTH + 2, 8);
    FillWindowPixelRect(tWindowId, PIXEL_FILL(COLOR_PAPER), BAR_X, 5, BAR_WIDTH, 6);
    FillWindowPixelRect(tWindowId, PIXEL_FILL(color), BAR_X, 5, bar, 6);
    CopyWindowToVram(tWindowId, COPYWIN_GFX);
}

static void Task_DeliveryTimer(u8 taskId)
{
    s16 *data = gTasks[taskId].data;
    u32 framesLeft = VarGet(VAR_TEMP_2);

    if (!IsRunning())
    {
        if (tReady)
        {
            ClearStdWindowAndFrameToTransparent(tWindowId, TRUE);
            RemoveWindow(tWindowId);
        }
        DestroyTask(taskId);
        return;
    }
    if (gPaletteFade.active)
        return;

    if (!tReady)
    {
        struct WindowTemplate template = CreateWindowTemplate(0, 1, 1, TIMER_WIDTH, 2, TIMER_PALETTE, TIMER_BASE_BLOCK);

        // The name of the city uses the same corner, and wipes it when it leaves
        HideMapNamePopUpWindow();
        tReady = TRUE;
        tSteam = tBar = -1;
        tWindowId = AddWindow(&template);
        LoadPalette(sLunch_Pal, BG_PLTT_ID(TIMER_PALETTE), PLTT_SIZE_4BPP);
        SetStandardWindowBorderStyle(tWindowId, FALSE);
        PutWindowTilemap(tWindowId);
        DrawTimer(data, framesLeft);
        CopyWindowToVram(tWindowId, COPYWIN_FULL);
    }

    // Talking and menus stop the clock
    if (ArePlayerFieldControlsLocked())
        return;

    if (framesLeft != 0)
        VarSet(VAR_TEMP_2, --framesLeft);
    if (framesLeft < RUN_FRAMES / 4 && framesLeft % 60 == 59)
        PlaySE(SE_BALL);
    DrawTimer(data, framesLeft);
    if (framesLeft == 0)
        ScriptContext_SetupScript(DeliveryRun_EventScript_Cold);
}

// Also called when the field comes back after a menu
void ResumeDeliveryRun(void)
{
    if (IsRunning() && !FuncIsActiveTask(Task_DeliveryTimer))
        CreateTask(Task_DeliveryTimer, 80);
}

void StartDeliveryRun(void)
{
    VarSet(VAR_TEMP_1, 1);
    VarSet(VAR_TEMP_2, RUN_FRAMES);
    ResumeDeliveryRun();
}
