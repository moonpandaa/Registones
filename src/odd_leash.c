#include "global.h"
#include "event_data.h"
#include "fieldmap.h"
#include "odd_leash.h"
#include "constants/maps.h"

// Registones: the places behind DR. ODD's doors. Whoever came in through the ring stays near it and goes home
// through it, so that nobody can walk into the story from the wrong side.

static const struct
{
    u16 map;
    u8 left, top, right, bottom; // the last tiles you can stand on
} sPlaces[] =
{
    {MAP_PETALBURG_WOODS,  0, 0, 47, 43},
    {MAP_ROUTE106,        46, 0, 72, 19},
    {MAP_ROUTE113,         2, 0, 24, 19},
};

static u32 GetPlace(void)
{
    u32 i, map = (gSaveBlock1Ptr->location.mapGroup << 8) | gSaveBlock1Ptr->location.mapNum;

    for (i = 0; i < ARRAY_COUNT(sPlaces); i++)
    {
        if (sPlaces[i].map == map)
            break;
    }
    return i;
}

bool32 IsOnOddLeash(void)
{
    return FlagGet(FLAG_CAME_THROUGH_ODD_DOOR) && GetPlace() < ARRAY_COUNT(sPlaces);
}

// x and y as the field uses them, with the map's border
bool32 IsPastOddLeash(s32 x, s32 y)
{
    u32 i, place;

    if (!FlagGet(FLAG_CAME_THROUGH_ODD_DOOR))
        return FALSE;
    place = GetPlace();
    if (place >= ARRAY_COUNT(sPlaces))
        return FALSE;

    x -= MAP_OFFSET;
    y -= MAP_OFFSET;
    if (x < sPlaces[place].left || x > sPlaces[place].right || y < sPlaces[place].top || y > sPlaces[place].bottom)
        return TRUE;

    // no doors, caves or ways out either
    for (i = 0; i < gMapHeader.events->warpCount; i++)
    {
        if (gMapHeader.events->warps[i].x == x && gMapHeader.events->warps[i].y == y)
            return TRUE;
    }
    return FALSE;
}

// on every new map: home again, or carried off to a POKEMON CENTER
void UpdateOddLeash(void)
{
    if (GetPlace() >= ARRAY_COUNT(sPlaces))
        FlagClear(FLAG_CAME_THROUGH_ODD_DOOR);
}
