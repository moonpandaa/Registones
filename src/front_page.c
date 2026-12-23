#include "global.h"
#include "event_data.h"
#include "menu.h"
#include "palette.h"
#include "sound.h"
#include "string_util.h"
#include "window.h"
#include "constants/flags.h"
#include "constants/songs.h"
#include "constants/vars.h"
#include "data/daily_horn.h"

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
static const u32 sFrontPage16_Gfx[] = INCGFX_U32("graphics/front_page/page16.png", ".4bpp.smol");
static const u32 sFrontPage17_Gfx[] = INCGFX_U32("graphics/front_page/page17.png", ".4bpp.smol");
static const u32 sFrontPage18_Gfx[] = INCGFX_U32("graphics/front_page/page18.png", ".4bpp.smol");
static const u32 sFrontPage19_Gfx[] = INCGFX_U32("graphics/front_page/page19.png", ".4bpp.smol");
static const u32 sFrontPage20_Gfx[] = INCGFX_U32("graphics/front_page/page20.png", ".4bpp.smol");
static const u32 sFrontPage21_Gfx[] = INCGFX_U32("graphics/front_page/page21.png", ".4bpp.smol");
static const u32 sFrontPage22_Gfx[] = INCGFX_U32("graphics/front_page/page22.png", ".4bpp.smol");
static const u32 sFrontPage23_Gfx[] = INCGFX_U32("graphics/front_page/page23.png", ".4bpp.smol");
static const u32 sFrontPage24_Gfx[] = INCGFX_U32("graphics/front_page/page24.png", ".4bpp.smol");
static const u32 sFrontPage25_Gfx[] = INCGFX_U32("graphics/front_page/page25.png", ".4bpp.smol");
static const u32 sFrontPage26_Gfx[] = INCGFX_U32("graphics/front_page/page26.png", ".4bpp.smol");
static const u32 sFrontPage27_Gfx[] = INCGFX_U32("graphics/front_page/page27.png", ".4bpp.smol");
static const u32 sFrontPage28_Gfx[] = INCGFX_U32("graphics/front_page/page28.png", ".4bpp.smol");
static const u32 sFrontPage29_Gfx[] = INCGFX_U32("graphics/front_page/page29.png", ".4bpp.smol");
static const u32 sFrontPage30_Gfx[] = INCGFX_U32("graphics/front_page/page30.png", ".4bpp.smol");
static const u32 sFrontPage31_Gfx[] = INCGFX_U32("graphics/front_page/page31.png", ".4bpp.smol");
static const u32 sFrontPage32_Gfx[] = INCGFX_U32("graphics/front_page/page32.png", ".4bpp.smol");
static const u32 sFrontPage33_Gfx[] = INCGFX_U32("graphics/front_page/page33.png", ".4bpp.smol");
static const u32 sFrontPage34_Gfx[] = INCGFX_U32("graphics/front_page/page34.png", ".4bpp.smol");
static const u32 sFrontPage35_Gfx[] = INCGFX_U32("graphics/front_page/page35.png", ".4bpp.smol");
static const u32 sFrontPage36_Gfx[] = INCGFX_U32("graphics/front_page/page36.png", ".4bpp.smol");
static const u32 sFrontPage37_Gfx[] = INCGFX_U32("graphics/front_page/page37.png", ".4bpp.smol");
static const u32 sFrontPage38_Gfx[] = INCGFX_U32("graphics/front_page/page38.png", ".4bpp.smol");
static const u32 sFrontPage39_Gfx[] = INCGFX_U32("graphics/front_page/page39.png", ".4bpp.smol");
static const u32 sFrontPage40_Gfx[] = INCGFX_U32("graphics/front_page/page40.png", ".4bpp.smol");
static const u32 sFrontPage41_Gfx[] = INCGFX_U32("graphics/front_page/page41.png", ".4bpp.smol");
static const u32 sFrontPage42_Gfx[] = INCGFX_U32("graphics/front_page/page42.png", ".4bpp.smol");
static const u32 sFrontPage43_Gfx[] = INCGFX_U32("graphics/front_page/page43.png", ".4bpp.smol");
static const u32 sFrontPage44_Gfx[] = INCGFX_U32("graphics/front_page/page44.png", ".4bpp.smol");
static const u32 sFrontPage45_Gfx[] = INCGFX_U32("graphics/front_page/page45.png", ".4bpp.smol");
static const u32 sFrontPage46_Gfx[] = INCGFX_U32("graphics/front_page/page46.png", ".4bpp.smol");
static const u32 sFrontPage47_Gfx[] = INCGFX_U32("graphics/front_page/page47.png", ".4bpp.smol");
static const u32 sFrontPage48_Gfx[] = INCGFX_U32("graphics/front_page/page48.png", ".4bpp.smol");
static const u32 sFrontPage49_Gfx[] = INCGFX_U32("graphics/front_page/page49.png", ".4bpp.smol");
static const u32 sFrontPage50_Gfx[] = INCGFX_U32("graphics/front_page/page50.png", ".4bpp.smol");
static const u32 sFrontPage51_Gfx[] = INCGFX_U32("graphics/front_page/page51.png", ".4bpp.smol");
static const u32 sFrontPage52_Gfx[] = INCGFX_U32("graphics/front_page/page52.png", ".4bpp.smol");
static const u32 sFrontPage53_Gfx[] = INCGFX_U32("graphics/front_page/page53.png", ".4bpp.smol");
static const u32 sFrontPage54_Gfx[] = INCGFX_U32("graphics/front_page/page54.png", ".4bpp.smol");
static const u32 sFrontPage55_Gfx[] = INCGFX_U32("graphics/front_page/page55.png", ".4bpp.smol");
static const u32 sFrontPage56_Gfx[] = INCGFX_U32("graphics/front_page/page56.png", ".4bpp.smol");
static const u32 sFrontPage57_Gfx[] = INCGFX_U32("graphics/front_page/page57.png", ".4bpp.smol");
static const u32 sFrontPage58_Gfx[] = INCGFX_U32("graphics/front_page/page58.png", ".4bpp.smol");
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
    sFrontPage16_Gfx,
    sFrontPage17_Gfx,
    sFrontPage18_Gfx,
    sFrontPage19_Gfx,
    sFrontPage20_Gfx,
    sFrontPage21_Gfx,
    sFrontPage22_Gfx,
    sFrontPage23_Gfx,
    sFrontPage24_Gfx,
    sFrontPage25_Gfx,
    sFrontPage26_Gfx,
    sFrontPage27_Gfx,
    sFrontPage28_Gfx,
    sFrontPage29_Gfx,
    sFrontPage30_Gfx,
    sFrontPage31_Gfx,
    sFrontPage32_Gfx,
    sFrontPage33_Gfx,
    sFrontPage34_Gfx,
    sFrontPage35_Gfx,
    sFrontPage36_Gfx,
    sFrontPage37_Gfx,
    sFrontPage38_Gfx,
    sFrontPage39_Gfx,
    sFrontPage40_Gfx,
    sFrontPage41_Gfx,
    sFrontPage42_Gfx,
    sFrontPage43_Gfx,
    sFrontPage44_Gfx,
    sFrontPage45_Gfx,
    sFrontPage46_Gfx,
    sFrontPage47_Gfx,
    sFrontPage48_Gfx,
    sFrontPage49_Gfx,
    sFrontPage50_Gfx,
    sFrontPage51_Gfx,
    sFrontPage52_Gfx,
    sFrontPage53_Gfx,
    sFrontPage54_Gfx,
    sFrontPage55_Gfx,
    sFrontPage56_Gfx,
    sFrontPage57_Gfx,
    sFrontPage58_Gfx,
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

static void ShowHornPage(u32 page, const u8 *text)
{
    gSpecialVar_0x8004 = page;
    ShowFrontPage();
    StringExpandPlaceholders(gStringVar4, text);
}

// The key item, page one: the last thing on the list that has happened. What to say about it goes to gStringVar4
void ShowTodaysNews(void)
{
    u32 i, latest = 0;

    for (i = 0; i < ARRAY_COUNT(sHornNews); i++)
    {
        if (sHornNews[i].isTrue())
            latest = i;
    }
    ShowHornPage(sHornNews[latest].page, sHornNews[latest].text);
}

// Page two: one side quest that is open and not done. There is a new edition for every half hour of play time
void ShowTodaysQuest(void)
{
    u32 i, open = 0, pick;

    for (i = 0; i < ARRAY_COUNT(sHornQuests); i++)
    {
        if (sHornQuests[i].isTrue())
            open++;
    }
    if (open == 0)
    {
        ShowHornPage(HORN_PAGE_NOTHING, DailyHorn_Text_Nothing);
        return;
    }
    pick = (gSaveBlock2Ptr->playTimeHours * 2 + gSaveBlock2Ptr->playTimeMinutes / 30) % open;
    for (i = 0; i < ARRAY_COUNT(sHornQuests); i++)
    {
        if (sHornQuests[i].isTrue() && pick-- == 0)
        {
            ShowHornPage(sHornQuests[i].page, sHornQuests[i].text);
            return;
        }
    }
}
