#include "global.h"
#include "data.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "field_specials.h"
#include "graphics.h"
#include "main.h"
#include "malloc.h"
#include "money.h"
#include "outfits.h"
#include "overworld.h"
#include "script_menu.h"
#include "string_util.h"
#include "strings.h"
#include "constants/event_objects.h"
#include "constants/region_map_sections.h"
#include "constants/rgb.h"
#include "constants/trainers.h"

// Outfits recolor the player's clothes everywhere: on the map, in battle and on the Trainer Card.
// All of the player's pictures share one palette layout, and colors 5 to 14 are the clothes
// (and the girl's hair). The rest is skin and outlines, which never change.
#define FIRST_CLOTHES_COLOR  5
#define NUM_CLOTHES_COLORS   10

static const u16 sOutfitColors[OUTFIT_COUNT][GENDER_COUNT][NUM_CLOTHES_COLORS] =
{
    [OUTFIT_SHIELD] =
    {
        [MALE]   = {RGB(11, 17, 27), RGB(7, 12, 22), RGB(5, 9, 17), RGB(3, 5, 11), RGB(27, 28, 29), RGB(29, 9, 9), RGB(21, 5, 6), RGB(30, 30, 31), RGB(22, 23, 26), RGB(31, 31, 31)},
        [FEMALE] = {RGB(7, 10, 17), RGB(4, 6, 11), RGB(20, 13, 10), RGB(9, 6, 7), RGB(25, 25, 27), RGB(29, 9, 9), RGB(21, 5, 6), RGB(11, 17, 27), RGB(6, 11, 21), RGB(31, 31, 31)},
    },
    [OUTFIT_ARMOR] =
    {
        [MALE]   = {RGB(28, 9, 7), RGB(22, 5, 5), RGB(16, 3, 4), RGB(9, 2, 3), RGB(27, 28, 29), RGB(31, 27, 11), RGB(26, 19, 5), RGB(31, 27, 11), RGB(26, 19, 5), RGB(31, 31, 31)},
        [FEMALE] = {RGB(18, 5, 5), RGB(10, 2, 3), RGB(20, 13, 10), RGB(9, 6, 7), RGB(25, 25, 27), RGB(31, 27, 11), RGB(26, 19, 5), RGB(28, 9, 7), RGB(21, 4, 5), RGB(31, 31, 31)},
    },
    [OUTFIT_THUNDER] =
    {
        [MALE]   = {RGB(15, 17, 20), RGB(10, 12, 15), RGB(7, 8, 11), RGB(4, 5, 7), RGB(27, 28, 29), RGB(28, 7, 7), RGB(20, 4, 5), RGB(19, 27, 31), RGB(10, 19, 27), RGB(31, 31, 31)},
        [FEMALE] = {RGB(10, 12, 15), RGB(5, 6, 8), RGB(20, 13, 10), RGB(9, 6, 7), RGB(25, 25, 27), RGB(28, 7, 7), RGB(20, 4, 5), RGB(18, 21, 25), RGB(11, 14, 19), RGB(31, 31, 31)},
    },
    [OUTFIT_PANTHER] =
    {
        [MALE]   = {RGB(10, 9, 13), RGB(7, 6, 9), RGB(5, 4, 7), RGB(2, 2, 4), RGB(27, 28, 29), RGB(23, 15, 31), RGB(15, 8, 24), RGB(27, 27, 29), RGB(19, 19, 22), RGB(31, 31, 31)},
        [FEMALE] = {RGB(8, 7, 11), RGB(4, 3, 6), RGB(20, 13, 10), RGB(9, 6, 7), RGB(25, 25, 27), RGB(23, 15, 31), RGB(15, 8, 24), RGB(10, 9, 13), RGB(5, 4, 7), RGB(31, 31, 31)},
    },
    [OUTFIT_WEB] =
    {
        [MALE]   = {RGB(9, 14, 27), RGB(6, 10, 22), RGB(4, 7, 16), RGB(2, 4, 10), RGB(27, 28, 29), RGB(29, 7, 7), RGB(21, 4, 5), RGB(29, 7, 7), RGB(21, 4, 5), RGB(31, 31, 31)},
        [FEMALE] = {RGB(7, 11, 23), RGB(3, 5, 12), RGB(20, 13, 10), RGB(9, 6, 7), RGB(25, 25, 27), RGB(29, 7, 7), RGB(21, 4, 5), RGB(29, 7, 7), RGB(21, 4, 5), RGB(31, 31, 31)},
    },
    [OUTFIT_SLIME] =
    {
        [MALE]   = {RGB(10, 10, 12), RGB(6, 6, 8), RGB(4, 4, 6), RGB(2, 2, 3), RGB(27, 28, 29), RGB(30, 30, 30), RGB(21, 22, 24), RGB(30, 30, 30), RGB(21, 22, 24), RGB(31, 31, 31)},
        [FEMALE] = {RGB(9, 9, 11), RGB(4, 4, 5), RGB(20, 13, 10), RGB(9, 6, 7), RGB(25, 25, 27), RGB(30, 30, 30), RGB(21, 22, 24), RGB(9, 9, 11), RGB(4, 4, 6), RGB(31, 31, 31)},
    },
    [OUTFIT_GAMMA] =
    {
        [MALE]   = {RGB(19, 13, 25), RGB(14, 9, 20), RGB(10, 6, 15), RGB(6, 3, 9), RGB(27, 28, 29), RGB(17, 28, 11), RGB(9, 20, 7), RGB(17, 28, 11), RGB(9, 20, 7), RGB(31, 31, 31)},
        [FEMALE] = {RGB(16, 11, 22), RGB(9, 5, 14), RGB(20, 13, 10), RGB(9, 6, 7), RGB(25, 25, 27), RGB(22, 16, 28), RGB(14, 9, 20), RGB(16, 27, 10), RGB(8, 19, 6), RGB(31, 31, 31)},
    },
    [OUTFIT_CREW] =
    {
        [MALE]   = {RGB(14, 23, 30), RGB(8, 17, 27), RGB(5, 12, 21), RGB(3, 7, 14), RGB(27, 28, 29), RGB(31, 31, 31), RGB(22, 24, 27), RGB(9, 10, 12), RGB(4, 4, 6), RGB(31, 31, 31)},
        [FEMALE] = {RGB(7, 8, 10), RGB(3, 4, 5), RGB(20, 13, 10), RGB(9, 6, 7), RGB(25, 25, 27), RGB(31, 31, 31), RGB(22, 24, 27), RGB(12, 21, 29), RGB(6, 14, 24), RGB(31, 31, 31)},
    },
    [OUTFIT_FAMILY] =
    {
        [MALE]   = {RGB(31, 31, 31), RGB(26, 27, 29), RGB(20, 21, 24), RGB(11, 12, 15), RGB(27, 28, 29), RGB(8, 8, 10), RGB(3, 3, 5), RGB(8, 8, 10), RGB(3, 3, 5), RGB(31, 31, 31)},
        [FEMALE] = {RGB(8, 8, 10), RGB(3, 3, 5), RGB(20, 13, 10), RGB(9, 6, 7), RGB(25, 25, 27), RGB(8, 8, 10), RGB(3, 3, 5), RGB(30, 30, 31), RGB(22, 23, 26), RGB(31, 31, 31)},
    },
    [OUTFIT_LEGEND] =
    {
        [MALE]   = {RGB(26, 22, 14), RGB(21, 15, 9), RGB(15, 11, 7), RGB(9, 6, 5), RGB(27, 28, 29), RGB(11, 17, 14), RGB(7, 11, 9), RGB(9, 9, 13), RGB(5, 5, 8), RGB(31, 31, 31)},
        [FEMALE] = {RGB(9, 9, 13), RGB(5, 5, 8), RGB(20, 13, 10), RGB(9, 6, 7), RGB(25, 25, 27), RGB(11, 17, 14), RGB(7, 11, 9), RGB(26, 22, 14), RGB(20, 14, 8), RGB(31, 31, 31)},
    },
    [OUTFIT_MERC] =
    {
        [MALE]   = {RGB(26, 5, 6), RGB(20, 3, 5), RGB(14, 2, 4), RGB(7, 1, 3), RGB(27, 28, 29), RGB(7, 7, 9), RGB(3, 3, 5), RGB(7, 7, 9), RGB(3, 3, 5), RGB(31, 31, 31)},
        [FEMALE] = {RGB(7, 7, 9), RGB(3, 3, 5), RGB(20, 13, 10), RGB(9, 6, 7), RGB(25, 25, 27), RGB(7, 7, 9), RGB(3, 3, 5), RGB(26, 5, 6), RGB(19, 3, 5), RGB(31, 31, 31)},
    },
    // Registones: from the stores
    [OUTFIT_TOURIST] =
    {
        [MALE]   = {RGB(31, 27, 13), RGB(27, 21, 8), RGB(21, 15, 5), RGB(12, 8, 3), RGB(27, 28, 29), RGB(9, 20, 27), RGB(5, 13, 20), RGB(30, 30, 31), RGB(22, 23, 26), RGB(31, 31, 31)},
        [FEMALE] = {RGB(27, 22, 14), RGB(19, 14, 8), RGB(20, 13, 10), RGB(9, 6, 7), RGB(25, 25, 27), RGB(9, 20, 27), RGB(5, 13, 20), RGB(31, 27, 13), RGB(21, 15, 5), RGB(31, 31, 31)},
    },
    [OUTFIT_MIDNIGHT] =
    {
        [MALE]   = {RGB(8, 9, 16), RGB(5, 6, 12), RGB(3, 4, 9), RGB(1, 2, 5), RGB(27, 28, 29), RGB(19, 21, 27), RGB(12, 14, 20), RGB(14, 16, 25), RGB(8, 10, 18), RGB(31, 31, 31)},
        [FEMALE] = {RGB(6, 6, 11), RGB(3, 3, 6), RGB(20, 13, 10), RGB(9, 6, 7), RGB(25, 25, 27), RGB(19, 21, 27), RGB(12, 14, 20), RGB(8, 9, 16), RGB(3, 4, 9), RGB(31, 31, 31)},
    },
    [OUTFIT_RANGER] =
    {
        [MALE]   = {RGB(15, 21, 11), RGB(11, 16, 8), RGB(7, 12, 6), RGB(4, 7, 4), RGB(27, 28, 29), RGB(28, 18, 6), RGB(21, 12, 4), RGB(25, 22, 15), RGB(18, 15, 10), RGB(31, 31, 31)},
        [FEMALE] = {RGB(16, 13, 9), RGB(10, 8, 5), RGB(20, 13, 10), RGB(9, 6, 7), RGB(25, 25, 27), RGB(28, 18, 6), RGB(21, 12, 4), RGB(15, 21, 11), RGB(7, 12, 6), RGB(31, 31, 31)},
    },
    [OUTFIT_TYCOON] =
    {
        [MALE]   = {RGB(9, 10, 14), RGB(6, 7, 10), RGB(4, 5, 8), RGB(2, 2, 4), RGB(27, 28, 29), RGB(31, 25, 9), RGB(24, 17, 4), RGB(28, 5, 7), RGB(20, 3, 5), RGB(31, 31, 31)},
        [FEMALE] = {RGB(9, 10, 14), RGB(5, 5, 8), RGB(20, 13, 10), RGB(9, 6, 7), RGB(25, 25, 27), RGB(31, 25, 9), RGB(24, 17, 4), RGB(9, 10, 14), RGB(4, 5, 8), RGB(31, 31, 31)},
    },
    [OUTFIT_ARC] =
    {
        [MALE]   = {RGB(18, 21, 25), RGB(13, 16, 20), RGB(9, 11, 15), RGB(5, 6, 9), RGB(27, 28, 29), RGB(12, 29, 31), RGB(6, 21, 28), RGB(12, 29, 31), RGB(6, 21, 28), RGB(31, 31, 31)},
        [FEMALE] = {RGB(10, 12, 16), RGB(6, 7, 10), RGB(20, 13, 10), RGB(9, 6, 7), RGB(25, 25, 27), RGB(12, 29, 31), RGB(6, 21, 28), RGB(18, 21, 25), RGB(9, 11, 15), RGB(31, 31, 31)},
    },
    [OUTFIT_LIFEGUARD] =
    {
        [MALE]   = {RGB(30, 9, 6), RGB(25, 5, 4), RGB(19, 3, 3), RGB(10, 1, 2), RGB(27, 28, 29), RGB(31, 30, 27), RGB(24, 23, 21), RGB(31, 26, 8), RGB(25, 18, 4), RGB(31, 31, 31)},
        [FEMALE] = {RGB(30, 9, 6), RGB(21, 4, 3), RGB(20, 13, 10), RGB(9, 6, 7), RGB(25, 25, 27), RGB(31, 30, 27), RGB(24, 23, 21), RGB(30, 9, 6), RGB(19, 3, 3), RGB(31, 31, 31)},
    },
    [OUTFIT_ALOHA] =
    {
        [MALE]   = {RGB(8, 24, 23), RGB(5, 18, 19), RGB(3, 13, 15), RGB(1, 7, 9), RGB(27, 28, 29), RGB(31, 19, 8), RGB(25, 12, 4), RGB(31, 27, 10), RGB(29, 15, 17), RGB(31, 31, 31)},
        [FEMALE] = {RGB(28, 24, 17), RGB(21, 16, 10), RGB(20, 13, 10), RGB(9, 6, 7), RGB(25, 25, 27), RGB(31, 19, 8), RGB(25, 12, 4), RGB(8, 24, 23), RGB(3, 13, 15), RGB(31, 31, 31)},
    },
    [OUTFIT_SAILOR] =
    {
        [MALE]   = {RGB(30, 30, 31), RGB(25, 26, 29), RGB(19, 20, 25), RGB(10, 11, 16), RGB(27, 28, 29), RGB(6, 10, 22), RGB(3, 6, 15), RGB(6, 10, 22), RGB(3, 6, 15), RGB(31, 31, 31)},
        [FEMALE] = {RGB(6, 10, 22), RGB(3, 6, 14), RGB(20, 13, 10), RGB(9, 6, 7), RGB(25, 25, 27), RGB(6, 10, 22), RGB(3, 6, 15), RGB(30, 30, 31), RGB(19, 20, 25), RGB(31, 31, 31)},
    },
    [OUTFIT_NOIR] =
    {
        [MALE]   = {RGB(12, 11, 11), RGB(8, 8, 8), RGB(6, 5, 6), RGB(3, 2, 3), RGB(27, 28, 29), RGB(25, 23, 20), RGB(17, 15, 13), RGB(24, 21, 16), RGB(16, 13, 10), RGB(31, 31, 31)},
        [FEMALE] = {RGB(9, 8, 9), RGB(5, 4, 5), RGB(20, 13, 10), RGB(9, 6, 7), RGB(25, 25, 27), RGB(25, 23, 20), RGB(17, 15, 13), RGB(12, 11, 11), RGB(6, 5, 6), RGB(31, 31, 31)},
    },
    [OUTFIT_ONSEN] =
    {
        [MALE]   = {RGB(12, 14, 24), RGB(8, 10, 19), RGB(6, 7, 14), RGB(3, 4, 8), RGB(27, 28, 29), RGB(30, 30, 31), RGB(22, 23, 26), RGB(29, 13, 14), RGB(21, 8, 10), RGB(31, 31, 31)},
        [FEMALE] = {RGB(30, 30, 31), RGB(23, 24, 27), RGB(20, 13, 10), RGB(9, 6, 7), RGB(25, 25, 27), RGB(30, 30, 31), RGB(22, 23, 26), RGB(12, 14, 24), RGB(6, 7, 14), RGB(31, 31, 31)},
    },
    [OUTFIT_LUMBER] =
    {
        [MALE]   = {RGB(26, 8, 6), RGB(19, 5, 5), RGB(12, 3, 4), RGB(6, 2, 3), RGB(27, 28, 29), RGB(10, 8, 7), RGB(6, 5, 4), RGB(25, 19, 11), RGB(18, 12, 6), RGB(31, 31, 31)},
        [FEMALE] = {RGB(9, 13, 21), RGB(5, 8, 14), RGB(20, 13, 10), RGB(9, 6, 7), RGB(25, 25, 27), RGB(10, 8, 7), RGB(6, 5, 4), RGB(26, 8, 6), RGB(12, 3, 4), RGB(31, 31, 31)},
    },
    [OUTFIT_MUTANT] =
    {
        [MALE]   = {RGB(31, 27, 6), RGB(27, 21, 3), RGB(21, 15, 2), RGB(11, 8, 2), RGB(27, 28, 29), RGB(8, 13, 27), RGB(4, 8, 20), RGB(8, 13, 27), RGB(4, 8, 20), RGB(31, 31, 31)},
        [FEMALE] = {RGB(8, 12, 25), RGB(4, 7, 17), RGB(20, 13, 10), RGB(9, 6, 7), RGB(25, 25, 27), RGB(8, 13, 27), RGB(4, 8, 20), RGB(31, 27, 6), RGB(21, 15, 2), RGB(31, 31, 31)},
    },
    [OUTFIT_FROST] =
    {
        [MALE]   = {RGB(25, 30, 31), RGB(18, 26, 30), RGB(12, 20, 27), RGB(6, 12, 19), RGB(27, 28, 29), RGB(12, 23, 31), RGB(6, 16, 27), RGB(31, 31, 31), RGB(22, 27, 30), RGB(31, 31, 31)},
        [FEMALE] = {RGB(15, 25, 31), RGB(9, 18, 27), RGB(20, 13, 10), RGB(9, 6, 7), RGB(25, 25, 27), RGB(12, 23, 31), RGB(6, 16, 27), RGB(25, 30, 31), RGB(12, 20, 27), RGB(31, 31, 31)},
    },
    [OUTFIT_SITCOM] =
    {
        [MALE]   = {RGB(22, 22, 22), RGB(16, 16, 16), RGB(12, 12, 12), RGB(6, 6, 6), RGB(27, 28, 29), RGB(28, 28, 28), RGB(20, 20, 20), RGB(13, 13, 13), RGB(8, 8, 8), RGB(31, 31, 31)},
        [FEMALE] = {RGB(14, 14, 14), RGB(9, 9, 9), RGB(16, 16, 16), RGB(7, 7, 7), RGB(25, 25, 27), RGB(28, 28, 28), RGB(20, 20, 20), RGB(22, 22, 22), RGB(12, 12, 12), RGB(31, 31, 31)},
    },
    [OUTFIT_MAGNET] =
    {
        [MALE]   = {RGB(25, 6, 14), RGB(19, 4, 11), RGB(14, 3, 9), RGB(7, 1, 5), RGB(27, 28, 29), RGB(20, 12, 26), RGB(13, 7, 19), RGB(20, 12, 26), RGB(13, 7, 19), RGB(31, 31, 31)},
        [FEMALE] = {RGB(17, 9, 23), RGB(11, 5, 16), RGB(20, 13, 10), RGB(9, 6, 7), RGB(25, 25, 27), RGB(20, 12, 26), RGB(13, 7, 19), RGB(25, 6, 14), RGB(14, 3, 9), RGB(31, 31, 31)},
    },
    [OUTFIT_MYSTIC] =
    {
        [MALE]   = {RGB(9, 14, 26), RGB(6, 10, 20), RGB(4, 7, 15), RGB(2, 4, 9), RGB(27, 28, 29), RGB(31, 25, 9), RGB(24, 17, 4), RGB(28, 6, 7), RGB(20, 3, 5), RGB(31, 31, 31)},
        [FEMALE] = {RGB(28, 6, 7), RGB(20, 3, 5), RGB(20, 13, 10), RGB(9, 6, 7), RGB(25, 25, 27), RGB(31, 25, 9), RGB(24, 17, 4), RGB(9, 14, 26), RGB(4, 7, 15), RGB(31, 31, 31)},
    },
    [OUTFIT_TIDE] =
    {
        [MALE]   = {RGB(8, 23, 15), RGB(5, 17, 12), RGB(3, 12, 9), RGB(2, 7, 6), RGB(27, 28, 29), RGB(31, 26, 9), RGB(24, 18, 4), RGB(31, 26, 9), RGB(24, 18, 4), RGB(31, 31, 31)},
        [FEMALE] = {RGB(8, 21, 16), RGB(4, 13, 11), RGB(20, 13, 10), RGB(9, 6, 7), RGB(25, 25, 27), RGB(31, 26, 9), RGB(24, 18, 4), RGB(8, 23, 15), RGB(3, 12, 9), RGB(31, 31, 31)},
    },
    [OUTFIT_ROYAL] =
    {
        [MALE]   = {RGB(18, 7, 24), RGB(13, 5, 19), RGB(9, 3, 14), RGB(5, 1, 8), RGB(27, 28, 29), RGB(31, 27, 12), RGB(25, 19, 5), RGB(31, 30, 28), RGB(23, 22, 24), RGB(31, 31, 31)},
        [FEMALE] = {RGB(31, 30, 28), RGB(23, 21, 23), RGB(20, 13, 10), RGB(9, 6, 7), RGB(25, 25, 27), RGB(31, 27, 12), RGB(25, 19, 5), RGB(18, 7, 24), RGB(9, 3, 14), RGB(31, 31, 31)},
    },
    [OUTFIT_NOVA] =
    {
        [MALE]   = {RGB(5, 11, 26), RGB(3, 7, 20), RGB(2, 5, 14), RGB(1, 2, 8), RGB(27, 28, 29), RGB(31, 26, 6), RGB(25, 18, 3), RGB(31, 26, 6), RGB(25, 18, 3), RGB(31, 31, 31)},
        [FEMALE] = {RGB(31, 26, 6), RGB(24, 17, 3), RGB(20, 13, 10), RGB(9, 6, 7), RGB(25, 25, 27), RGB(31, 26, 6), RGB(25, 18, 3), RGB(5, 11, 26), RGB(2, 5, 14), RGB(31, 31, 31)},
    },
    // end of the stores
};

static const u16 *GetMannequinPalette(u16 paletteTag, const u16 *palette);

static EWRAM_DATA u16 sOutfitPalette[16] = {0};

static const u16 *ApplyOutfit(const u16 *palette)
{
    u32 i;
    u32 outfit = VarGet(VAR_OUTFIT);

    if (outfit == OUTFIT_CLASSIC || outfit >= OUTFIT_COUNT)
        return palette;

    for (i = 0; i < ARRAY_COUNT(sOutfitPalette); i++)
        sOutfitPalette[i] = palette[i];
    for (i = 0; i < NUM_CLOTHES_COLORS; i++)
        sOutfitPalette[FIRST_CLOTHES_COLOR + i] = sOutfitColors[outfit][gSaveBlock2Ptr->playerGender][i];
    return sOutfitPalette;
}

// James uses the other character's palette, so he keeps his own clothes
const u16 *GetOutfitObjectEventPalette(u16 paletteTag, const u16 *palette)
{
    if (paletteTag == (gSaveBlock2Ptr->playerGender == MALE ? OBJ_EVENT_PAL_TAG_BRENDAN : OBJ_EVENT_PAL_TAG_MAY))
        return ApplyOutfit(palette);
    return GetMannequinPalette(paletteTag, palette);
}

const u16 *GetOutfitTrainerPicPalette(u32 trainerPic, const u16 *palette)
{
    if (trainerPic == (gSaveBlock2Ptr->playerGender == MALE ? TRAINER_PIC_BRENDAN : TRAINER_PIC_MAY))
        return ApplyOutfit(palette);
    return palette;
}

// Called by the Suitcase's script with the screen faded out. Everything on the map loads again in the new colors.
void ReloadFieldInNewOutfit(void)
{
    SetMainCallback2(CB2_ReturnToFieldContinueScript);
}

// Registones: the clothing stores
struct OutfitInfo
{
    const u8 *name;
    const u8 *card;
    u16 flag; // 0 = in the SUITCASE from the start
    u16 price;
};

static const struct OutfitInfo sOutfitInfo[OUTFIT_COUNT] =
{
    [OUTFIT_CLASSIC] = {.name = COMPOUND_STRING("CLASSIC"), .flag = 0},
    [OUTFIT_SHIELD] = {.name = COMPOUND_STRING("SHIELD"), .flag = 0},
    [OUTFIT_ARMOR] = {.name = COMPOUND_STRING("ARMOR"), .flag = 0},
    [OUTFIT_THUNDER] = {.name = COMPOUND_STRING("THUNDER"), .flag = 0},
    [OUTFIT_PANTHER] = {.name = COMPOUND_STRING("PANTHER"), .flag = FLAG_BADGE02_GET},
    [OUTFIT_WEB] = {.name = COMPOUND_STRING("WEB"), .flag = FLAG_BADGE03_GET},
    [OUTFIT_SLIME] = {.name = COMPOUND_STRING("SLIME"), .flag = FLAG_BADGE04_GET},
    [OUTFIT_GAMMA] = {.name = COMPOUND_STRING("GAMMA"), .flag = FLAG_BADGE05_GET},
    [OUTFIT_CREW] = {.name = COMPOUND_STRING("CREW"), .flag = FLAG_GOT_CREW_OUTFIT},
    [OUTFIT_FAMILY] = {.name = COMPOUND_STRING("FAMILY"), .flag = FLAG_DINNER_DONE},
    [OUTFIT_LEGEND] = {.name = COMPOUND_STRING("LEGEND"), .flag = FLAG_GOT_LEGEND_OUTFIT},
    [OUTFIT_MERC] = {.name = COMPOUND_STRING("MERC"), .flag = FLAG_GOT_MERC_OUTFIT},
    [OUTFIT_TOURIST] = {.name = COMPOUND_STRING("TOURIST"), .flag = FLAG_OWNS_OUTFIT_0 + OUTFIT_TOURIST, .price = 3000, .card = COMPOUND_STRING("Sold everywhere. Sunburn sold\nseparately.")},
    [OUTFIT_MIDNIGHT] = {.name = COMPOUND_STRING("MIDNIGHT"), .flag = FLAG_OWNS_OUTFIT_0 + OUTFIT_MIDNIGHT, .price = 3500, .card = COMPOUND_STRING("Dark blue from head to toe. Good for\nwalking home late.")},
    [OUTFIT_RANGER] = {.name = COMPOUND_STRING("RANGER"), .flag = FLAG_OWNS_OUTFIT_0 + OUTFIT_RANGER, .price = 4000, .card = COMPOUND_STRING("Nine pockets. Seven of them are real.")},
    [OUTFIT_TYCOON] = {.name = COMPOUND_STRING("TYCOON"), .flag = FLAG_OWNS_OUTFIT_0 + OUTFIT_TYCOON, .price = 18000, .card = COMPOUND_STRING("EXPO CITY only. Comes with a red tie\nand somebody else's confidence.")},
    [OUTFIT_ARC] = {.name = COMPOUND_STRING("ARC"), .flag = FLAG_OWNS_OUTFIT_0 + OUTFIT_ARC, .price = 20000, .card = COMPOUND_STRING("EXPO CITY only. It glows. Nobody at the\nstore knows how to turn it off.")},
    [OUTFIT_LIFEGUARD] = {.name = COMPOUND_STRING("LIFEGUARD"), .flag = FLAG_OWNS_OUTFIT_0 + OUTFIT_LIFEGUARD, .price = 7000, .card = COMPOUND_STRING("OAKTOWN only. You must not run near\nthe pool in this.")},
    [OUTFIT_ALOHA] = {.name = COMPOUND_STRING("ALOHA"), .flag = FLAG_OWNS_OUTFIT_0 + OUTFIT_ALOHA, .price = 8000, .card = COMPOUND_STRING("OAKTOWN only. The flowers were painted\nby a man on holiday.")},
    [OUTFIT_SAILOR] = {.name = COMPOUND_STRING("SAILOR"), .flag = FLAG_OWNS_OUTFIT_0 + OUTFIT_SAILOR, .price = 7500, .card = COMPOUND_STRING("HARBOURTON only. The knot takes four\nyears to learn.")},
    [OUTFIT_NOIR] = {.name = COMPOUND_STRING("NOIR"), .flag = FLAG_OWNS_OUTFIT_0 + OUTFIT_NOIR, .price = 12000, .card = COMPOUND_STRING("QUEEN CITY only. It always looks like\nit's raining on you.")},
    [OUTFIT_ONSEN] = {.name = COMPOUND_STRING("ONSEN"), .flag = FLAG_OWNS_OUTFIT_0 + OUTFIT_ONSEN, .price = 9000, .card = COMPOUND_STRING("FRISCO SPRINGS only. A bathrobe. Yes,\nyou can wear it to a battle.")},
    [OUTFIT_LUMBER] = {.name = COMPOUND_STRING("LUMBER"), .flag = FLAG_OWNS_OUTFIT_0 + OUTFIT_LUMBER, .price = 9000, .card = COMPOUND_STRING("ALPENWALD only. Smells like a tree.\nThe tree is fine with it.")},
    [OUTFIT_MUTANT] = {.name = COMPOUND_STRING("MUTANT"), .flag = FLAG_OWNS_OUTFIT_0 + OUTFIT_MUTANT, .price = 15000, .card = COMPOUND_STRING("SALEM CITY only. Yellow and blue. It\nstretches more than it should.")},
    [OUTFIT_FROST] = {.name = COMPOUND_STRING("FROST"), .flag = FLAG_OWNS_OUTFIT_0 + OUTFIT_FROST, .price = 14000, .card = COMPOUND_STRING("SALEM CITY only. Keep out of the oven.")},
    [OUTFIT_SITCOM] = {.name = COMPOUND_STRING("SITCOM"), .flag = FLAG_OWNS_OUTFIT_0 + OUTFIT_SITCOM, .price = 12000, .card = COMPOUND_STRING("WESTVILLE only. Black and white, even\nwhen nothing else is.")},
    [OUTFIT_MAGNET] = {.name = COMPOUND_STRING("MAGNET"), .flag = FLAG_OWNS_OUTFIT_0 + OUTFIT_MAGNET, .price = 16000, .card = COMPOUND_STRING("EISEN CITY only. Coins stick to it. The\nstore calls that a feature.")},
    [OUTFIT_MYSTIC] = {.name = COMPOUND_STRING("MYSTIC"), .flag = FLAG_OWNS_OUTFIT_0 + OUTFIT_MYSTIC, .price = 15000, .card = COMPOUND_STRING("CAPE TOWN only. The cape is thinking\nabout you.")},
    [OUTFIT_TIDE] = {.name = COMPOUND_STRING("TIDE"), .flag = FLAG_OWNS_OUTFIT_0 + OUTFIT_TIDE, .price = 13000, .card = COMPOUND_STRING("ATLANTIS only. Already wet. Always\nwet.")},
    [OUTFIT_ROYAL] = {.name = COMPOUND_STRING("ROYAL"), .flag = FLAG_OWNS_OUTFIT_0 + OUTFIT_ROYAL, .price = 20000, .card = COMPOUND_STRING("CITADEL only. For people who have come\nall this way.")},
    [OUTFIT_NOVA] = {.name = COMPOUND_STRING("NOVA"), .flag = FLAG_OWNS_OUTFIT_0 + OUTFIT_NOVA, .price = 10000, .card = COMPOUND_STRING("ZANDAHR only. The first thing they made\nafter they had hands again.")},
};

static const u8 sSoldEverywhere[] = {OUTFIT_TOURIST, OUTFIT_MIDNIGHT, OUTFIT_RANGER};

static const struct
{
    mapsec_u16_t mapSec;
    u8 outfits[NUM_MANNEQUINS - ARRAY_COUNT(sSoldEverywhere)];
} sOnlyHere[] =
{
    {MAPSEC_RUSTBORO_CITY, {OUTFIT_TYCOON, OUTFIT_ARC}},
    {MAPSEC_DEWFORD_TOWN, {OUTFIT_LIFEGUARD, OUTFIT_ALOHA}},
    {MAPSEC_SLATEPORT_CITY, {OUTFIT_SAILOR}},
    {MAPSEC_MAUVILLE_CITY, {OUTFIT_NOIR}},
    {MAPSEC_LAVARIDGE_TOWN, {OUTFIT_ONSEN}},
    {MAPSEC_FORTREE_CITY, {OUTFIT_LUMBER}},
    {MAPSEC_LILYCOVE_CITY, {OUTFIT_MUTANT, OUTFIT_FROST}},
    {MAPSEC_MOSSDEEP_CITY, {OUTFIT_SITCOM}},
    {MAPSEC_SOOTOPOLIS_CITY, {OUTFIT_MAGNET}},
    {MAPSEC_VERDANTURF_TOWN, {OUTFIT_MYSTIC}},
    {MAPSEC_PACIFIDLOG_TOWN, {OUTFIT_TIDE}},
    {MAPSEC_EVER_GRANDE_CITY, {OUTFIT_ROYAL}},
    {MAPSEC_FALLARBOR_TOWN, {OUTFIT_NOVA}},
};

// 0 = that mannequin isn't there
static u32 GetMannequinsOutfit(u32 mannequin)
{
    u32 i;

    if (mannequin < ARRAY_COUNT(sSoldEverywhere))
        return sSoldEverywhere[mannequin];
    if (mannequin >= NUM_MANNEQUINS)
        return OUTFIT_CLASSIC;
    for (i = 0; i < ARRAY_COUNT(sOnlyHere); i++)
    {
        if (sOnlyHere[i].mapSec == gMapHeader.regionMapSectionId)
            return sOnlyHere[i].outfits[mannequin - ARRAY_COUNT(sSoldEverywhere)];
    }
    return OUTFIT_CLASSIC;
}

static bool32 OwnsOutfit(u32 outfit)
{
    return sOutfitInfo[outfit].flag == 0 || FlagGet(sOutfitInfo[outfit].flag);
}

// VAR_0x8004 = the outfit a mannequin (VAR_0x8005, from 0) wears. Name in STR_VAR_1, price in STR_VAR_2, card in STR_VAR_3. Returns TRUE if the player already has it
u16 LookAtMannequin(void)
{
    u32 outfit = GetMannequinsOutfit(gSpecialVar_0x8005);

    gSpecialVar_0x8004 = outfit;
    StringCopy(gStringVar1, sOutfitInfo[outfit].name);
    ConvertIntToDecimalStringN(gStringVar2, sOutfitInfo[outfit].price, STR_CONV_MODE_LEFT_ALIGN, 5);
    StringCopy(gStringVar3, sOutfitInfo[outfit].card != NULL ? sOutfitInfo[outfit].card : gText_EmptyString2);
    return OwnsOutfit(outfit);
}

// VAR_0x8004 = the outfit. FALSE = not enough money
u16 BuyOutfit(void)
{
    const struct OutfitInfo *info = &sOutfitInfo[gSpecialVar_0x8004];

    if (!IsEnoughMoney(&gSaveBlock1Ptr->money, info->price))
        return FALSE;
    RemoveMoney(&gSaveBlock1Ptr->money, info->price);
    FlagSet(info->flag);
    return TRUE;
}

// How many outfits only this store sells
u16 CountOutfitsOnlyHere(void)
{
    u32 i, count = 0;

    for (i = ARRAY_COUNT(sSoldEverywhere); i < NUM_MANNEQUINS; i++)
    {
        if (GetMannequinsOutfit(i) != OUTFIT_CLASSIC)
            count++;
    }
    return count;
}

// Everything in the SUITCASE, for the menu that the script opens after this
void PushOwnedOutfits(void)
{
    u32 i;

    for (i = 0; i < OUTFIT_COUNT; i++)
    {
        if (OwnsOutfit(i))
        {
            struct ListMenuItem item;
            u8 *name = Alloc(20);

            StringCopy(name, sOutfitInfo[i].name);
            item.name = name;
            item.id = i;
            MultichoiceDynamic_PushElement(item);
        }
    }
}

void BufferWornOutfit(void)
{
    StringCopy(gStringVar1, sOutfitInfo[VarGet(VAR_OUTFIT) < OUTFIT_COUNT ? VarGet(VAR_OUTFIT) : OUTFIT_CLASSIC].name);
}

// Mannequins have the player's figure, in white plastic
const u16 *GetMannequinPalette(u16 paletteTag, const u16 *palette)
{
    u32 i, outfit;

    if (paletteTag < OBJ_EVENT_PAL_TAG_MANNEQUIN_1 || paletteTag >= OBJ_EVENT_PAL_TAG_MANNEQUIN_1 + NUM_MANNEQUINS)
        return palette;

    outfit = GetMannequinsOutfit(paletteTag - OBJ_EVENT_PAL_TAG_MANNEQUIN_1);
    palette = gSaveBlock2Ptr->playerGender == MALE ? gObjectEventPal_Brendan : gObjectEventPal_May;
    for (i = 0; i < ARRAY_COUNT(sOutfitPalette); i++)
        sOutfitPalette[i] = palette[i];
    if (outfit != OUTFIT_CLASSIC)
    {
        for (i = 0; i < NUM_CLOTHES_COLORS; i++)
            sOutfitPalette[FIRST_CLOTHES_COLOR + i] = sOutfitColors[outfit][gSaveBlock2Ptr->playerGender][i];
    }
    sOutfitPalette[1] = RGB(29, 29, 30);
    sOutfitPalette[2] = RGB(25, 26, 28);
    sOutfitPalette[3] = RGB(20, 21, 24);
    sOutfitPalette[4] = RGB(14, 15, 18);
    return sOutfitPalette;
}
// end of the clothing stores
