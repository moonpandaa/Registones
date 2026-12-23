#include "global.h"
#include "event_data.h"
#include "menu.h"
#include "palette.h"
#include "sound.h"
#include "window.h"
#include "constants/songs.h"

// Registones: the front page of THE DAILY HORN, shown above the message box. The pages are painted by scripts/missions/queen/props.py

#define FRONT_PAGE_WIDTH    22
#define FRONT_PAGE_HEIGHT   12
#define FRONT_PAGE_PALETTE  13

static const u32 sFrontPage1_Gfx[] = INCGFX_U32("graphics/front_page/page1.png", ".4bpp.smol");
static const u32 sFrontPage2_Gfx[] = INCGFX_U32("graphics/front_page/page2.png", ".4bpp.smol");
static const u32 sFrontPage3_Gfx[] = INCGFX_U32("graphics/front_page/page3.png", ".4bpp.smol");
static const u32 sFrontPage4_Gfx[] = INCGFX_U32("graphics/front_page/page4.png", ".4bpp.smol");
static const u16 sFrontPage_Pal[] = INCGFX_U16("graphics/front_page/page1.png", ".gbapal"); // every page shares it

static const u32 *const sFrontPages[] =
{
    sFrontPage1_Gfx,
    sFrontPage2_Gfx,
    sFrontPage3_Gfx,
    sFrontPage4_Gfx,
};

static EWRAM_DATA u8 sFrontPageWindowId = 0; // plus one, so that 0 means that no page is up

void HideFrontPage(void)
{
    if (sFrontPageWindowId == 0)
        return;
    ClearStdWindowAndFrame(sFrontPageWindowId - 1, TRUE);
    RemoveWindow(sFrontPageWindowId - 1);
    sFrontPageWindowId = 0;
}

// VAR_0x8004: which page, from 0
void ShowFrontPage(void)
{
    struct WindowTemplate template;
    u32 windowId;

    if (gSpecialVar_0x8004 >= ARRAY_COUNT(sFrontPages))
        return;
    HideFrontPage();
    template = CreateWindowTemplate(0, 4, 1, FRONT_PAGE_WIDTH, FRONT_PAGE_HEIGHT, FRONT_PAGE_PALETTE, 1);
    windowId = AddWindow(&template);
    sFrontPageWindowId = windowId + 1;
    LoadPalette(sFrontPage_Pal, BG_PLTT_ID(FRONT_PAGE_PALETTE), PLTT_SIZE_4BPP);
    SetStandardWindowBorderStyle(windowId, FALSE);
    CopyToWindowPixelBuffer(windowId, sFrontPages[gSpecialVar_0x8004], 0, 0);
    PutWindowTilemap(windowId);
    CopyWindowToVram(windowId, COPYWIN_FULL);
    PlaySE(SE_CARD);
}
