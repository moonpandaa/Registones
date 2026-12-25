#include "global.h"
#include "city_outskirts.h"
#include "field_camera.h"
#include "field_weather.h"
#include "fieldmap.h"
#include "load_save.h"
#include "overworld.h"
#include "tileset_anims.h"
#include "constants/heal_locations.h"
#include "constants/layouts.h"

// Registones: a big city with its own art.
// A city like QUEEN CITY fills both tilesets by itself, so the routes around it can't show it with theirs.
// Its tilesets keep every block the routes show close to the city under the same number, tile and palette.
// That is why the city's tilesets can already be loaded while the player is still a screen away: nothing visible changes.
// The tilesets are made by scripts/cities/citykit.py; "bands" there must cover what is seen from the distances below.

#define NEAR_X 8 // the first steps from which the city can be seen
#define NEAR_Y 5

struct CityOutskirts
{
    u16 routeLayout;
    u16 cityLayout;
    u8 cityIsTo; // the side of the route the city lies on
};

static const struct CityOutskirts sCityOutskirts[] =
{
    {LAYOUT_ROUTE110, LAYOUT_MAUVILLE_CITY, CONNECTION_NORTH},
    {LAYOUT_ROUTE111, LAYOUT_MAUVILLE_CITY, CONNECTION_SOUTH},
    {LAYOUT_ROUTE111_NO_MIRAGE_TOWER, LAYOUT_MAUVILLE_CITY, CONNECTION_SOUTH},
    {LAYOUT_ROUTE117, LAYOUT_MAUVILLE_CITY, CONNECTION_EAST},
    {LAYOUT_ROUTE118, LAYOUT_MAUVILLE_CITY, CONNECTION_WEST},
};

static const u16 sRedesignedCities[][2] =
{
    {LAYOUT_MAUVILLE_CITY, HEAL_LOCATION_MAUVILLE_CITY},
};

static EWRAM_DATA struct MapLayout sLayoutNearCity = {0};

static const struct MapLayout *GetCitySeenFrom(const struct MapLayout *route, u32 mapLayoutId)
{
    s32 x = gSaveBlock1Ptr->pos.x, y = gSaveBlock1Ptr->pos.y;

    for (u32 i = 0; i < ARRAY_COUNT(sCityOutskirts); i++)
    {
        bool32 isNear = FALSE;

        if (sCityOutskirts[i].routeLayout != mapLayoutId)
            continue;
        switch (sCityOutskirts[i].cityIsTo)
        {
        case CONNECTION_NORTH:
            isNear = (y <= NEAR_Y);
            break;
        case CONNECTION_SOUTH:
            isNear = (y >= route->height - 1 - NEAR_Y);
            break;
        case CONNECTION_WEST:
            isNear = (x <= NEAR_X);
            break;
        case CONNECTION_EAST:
            isNear = (x >= route->width - 1 - NEAR_X);
            break;
        }
        if (isNear)
            return GetMapLayout(sCityOutskirts[i].cityLayout);
    }
    return NULL;
}

// The route's own layout, or the same one with the city's tilesets when the player is close to it
const struct MapLayout *GetLayoutNearCity(const struct MapLayout *mapLayout, u32 mapLayoutId)
{
    const struct MapLayout *city;

    if (mapLayout == NULL)
        return mapLayout;
    city = GetCitySeenFrom(mapLayout, mapLayoutId);
    if (city == NULL)
        return mapLayout;
    sLayoutNearCity = *mapLayout;
    sLayoutNearCity.primaryTileset = city->primaryTileset;
    sLayoutNearCity.secondaryTileset = city->secondaryTileset;
    return &sLayoutNearCity;
}

// After every step: TRUE when other tilesets were loaded and the map has to be drawn again
bool32 UpdateCityOutskirts(void)
{
    const struct MapLayout *layout = GetMapLayout(gSaveBlock1Ptr->mapLayoutId);
    const struct Tileset *before = gMapHeader.mapLayout->secondaryTileset;

    gMapHeader.mapLayout = GetLayoutNearCity(layout, gSaveBlock1Ptr->mapLayoutId);
    if (gMapHeader.mapLayout->secondaryTileset == before)
        return FALSE;

    CopyMapTilesetsToVram(gMapHeader.mapLayout);
    LoadSecondaryTilesetPalette(gMapHeader.mapLayout, TRUE);
    ApplyWeatherColorMapToPals(GetNumPalsInPrimary(gMapHeader.mapLayout), NUM_PALS_TOTAL - GetNumPalsInPrimary(gMapHeader.mapLayout));
    InitSecondaryTilesetAnimation();
    return TRUE;
}

bool32 IsRedesignedCity(u32 mapLayoutId)
{
    for (u32 i = 0; i < ARRAY_COUNT(sRedesignedCities); i++)
    {
        if (sRedesignedCities[i][0] == mapLayoutId)
            return TRUE;
    }
    return FALSE;
}

// A game saved before the city was rebuilt can stand where there is a house now: it continues in front of the POKéMON CENTER
void MoveOldSaveOutOfWall(void)
{
    s32 x = gSaveBlock1Ptr->pos.x, y = gSaveBlock1Ptr->pos.y;
    const struct MapLayout *layout = gMapHeader.mapLayout;

    if (UseContinueGameWarp())
        return;
    for (u32 i = 0; i < ARRAY_COUNT(sRedesignedCities); i++)
    {
        if (sRedesignedCities[i][0] != gSaveBlock1Ptr->mapLayoutId)
            continue;
        if (x < 0 || y < 0 || x >= layout->width || y >= layout->height || UNPACK_COLLISION(layout->map[x + layout->width * y]))
        {
            SetContinueGameWarpStatus();
            SetContinueGameWarpToHealLocation(sRedesignedCities[i][1]);
        }
        return;
    }
}
