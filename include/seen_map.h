#ifndef GUARD_SEEN_MAP_H
#define GUARD_SEEN_MAP_H

void SeePlace(mapsec_u16_t mapSec);
bool32 HasSeenPlace(mapsec_u16_t mapSec);
u32 GetPercentOfTitanSeen(void);
bool32 DrawSeenMap(const u32 *gfx, const u32 *tilemap, u32 charBase, u32 mapBase);
void LoadSeenMapPalette(u32 offset);

#endif // GUARD_SEEN_MAP_H
