#include "global.h"
#include "bg.h"
#include "event_data.h"
#include "field_name_box.h"
#include "gpu_regs.h"
#include "menu.h"
#include "palette.h"
#include "window.h"
#include "constants/rgb.h"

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
