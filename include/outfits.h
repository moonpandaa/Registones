#ifndef GUARD_OUTFITS_H
#define GUARD_OUTFITS_H

#include "constants/outfits.h"

const u16 *GetOutfitObjectEventPalette(u16 paletteTag, const u16 *palette);
const u16 *GetOutfitTrainerPicPalette(u32 trainerPic, const u16 *palette);
void ReloadFieldInNewOutfit(void);

#endif // GUARD_OUTFITS_H
