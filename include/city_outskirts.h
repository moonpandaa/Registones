#ifndef GUARD_CITY_OUTSKIRTS_H
#define GUARD_CITY_OUTSKIRTS_H

const struct MapLayout *GetLayoutNearCity(const struct MapLayout *mapLayout, u32 mapLayoutId);
bool32 UpdateCityOutskirts(void);
bool32 IsRedesignedCity(u32 mapLayoutId);
void MoveOldSaveOutOfWall(void);
void ApplyCityChanges(u32 mapLayoutId, s32 destX, s32 destY, s32 srcX, s32 srcY, s32 width, s32 height);

#endif // GUARD_CITY_OUTSKIRTS_H
