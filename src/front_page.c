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
static const u32 sFrontPage5_Gfx[] = INCGFX_U32("graphics/front_page/page5.png", ".4bpp.smol");
static const u32 sFrontPage6_Gfx[] = INCGFX_U32("graphics/front_page/page6.png", ".4bpp.smol");
static const u32 sFrontPage7_Gfx[] = INCGFX_U32("graphics/front_page/page7.png", ".4bpp.smol");
static const u32 sFrontPage8_Gfx[] = INCGFX_U32("graphics/front_page/page8.png", ".4bpp.smol");
static const u32 sFrontPage9_Gfx[] = INCGFX_U32("graphics/front_page/page9.png", ".4bpp.smol");
static const u32 sFrontPage10_Gfx[] = INCGFX_U32("graphics/front_page/page10.png", ".4bpp.smol");
static const u32 sFrontPage11_Gfx[] = INCGFX_U32("graphics/front_page/page11.png", ".4bpp.smol");
static const u32 sFrontPage12_Gfx[] = INCGFX_U32("graphics/front_page/page12.png", ".4bpp.smol");
static const u32 sFrontPage13_Gfx[] = INCGFX_U32("graphics/front_page/page13.png", ".4bpp.smol");
static const u32 sFrontPage14_Gfx[] = INCGFX_U32("graphics/front_page/page14.png", ".4bpp.smol");
static const u32 sFrontPage15_Gfx[] = INCGFX_U32("graphics/front_page/page15.png", ".4bpp.smol");
static const u16 sFrontPage_Pal[] = INCGFX_U16("graphics/front_page/page1.png", ".gbapal"); // every page shares it

static const u32 *const sFrontPages[] =
{
    sFrontPage1_Gfx,
    sFrontPage2_Gfx,
    sFrontPage3_Gfx,
    sFrontPage4_Gfx,
    sFrontPage5_Gfx,
    sFrontPage6_Gfx,
    sFrontPage7_Gfx,
    sFrontPage8_Gfx,
    sFrontPage9_Gfx,
    sFrontPage10_Gfx,
    sFrontPage11_Gfx,
    sFrontPage12_Gfx,
    sFrontPage13_Gfx,
    sFrontPage14_Gfx,
    sFrontPage15_Gfx,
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
