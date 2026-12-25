#ifndef GUARD_CITY_OUTSKIRTS_H
#define GUARD_CITY_OUTSKIRTS_H

const struct MapLayout *GetLayoutNearCity(const struct MapLayout *mapLayout, u32 mapLayoutId);
bool32 UpdateCityOutskirts(void);
bool32 IsRedesignedCity(u32 mapLayoutId);
void MoveOldSaveOutOfWall(void);

#endif // GUARD_CITY_OUTSKIRTS_H
