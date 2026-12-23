#include "global.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "main.h"
#include "outfits.h"
#include "overworld.h"
#include "constants/event_objects.h"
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
};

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
    return palette;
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
