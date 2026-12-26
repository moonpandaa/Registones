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
#include "constants/flags.h"
#include "event_data.h"

// Registones: a big city with its own art.
// A city like QUEEN CITY fills both tilesets by itself, so the routes around it can't show it with theirs.
// Its tilesets keep every block the routes show close to the city under the same number, tile and palette.
// That is why the city's tilesets can already be loaded while the player is still a screen away: nothing visible changes.
// The tilesets are made by scripts/cities/citykit.py; "bands" there must cover what is seen from the distances below.

#define NEAR_X 8 // the first steps from which the city can be seen
#define NEAR_Y 5
#define NEAR_SIDE 8 // how far past the city's corners it still counts as near

struct CityOutskirts
{
    u16 routeLayout;
    u16 cityLayout;
    u8 cityIsTo; // the side of the route the city lies on
    s8 offset;   // how far along that side the city begins
};

static const struct CityOutskirts sCityOutskirts[] =
{
    {LAYOUT_ROUTE110, LAYOUT_MAUVILLE_CITY, CONNECTION_NORTH, 0},
    {LAYOUT_ROUTE111, LAYOUT_MAUVILLE_CITY, CONNECTION_SOUTH, 0},
    {LAYOUT_ROUTE111_NO_MIRAGE_TOWER, LAYOUT_MAUVILLE_CITY, CONNECTION_SOUTH, 0},
    {LAYOUT_ROUTE117, LAYOUT_MAUVILLE_CITY, CONNECTION_EAST, 0},
    {LAYOUT_ROUTE118, LAYOUT_MAUVILLE_CITY, CONNECTION_WEST, 0},
    {LAYOUT_ROUTE104, LAYOUT_RUSTBORO_CITY, CONNECTION_NORTH, 0},
    {LAYOUT_ROUTE115, LAYOUT_RUSTBORO_CITY, CONNECTION_SOUTH, 0},
    {LAYOUT_ROUTE116, LAYOUT_RUSTBORO_CITY, CONNECTION_WEST, 0},
    {LAYOUT_ROUTE106, LAYOUT_DEWFORD_TOWN, CONNECTION_SOUTH, 60},
    {LAYOUT_ROUTE107, LAYOUT_DEWFORD_TOWN, CONNECTION_WEST, 0},
    {LAYOUT_ROUTE110, LAYOUT_SLATEPORT_CITY, CONNECTION_SOUTH, 0},
    {LAYOUT_ROUTE109, LAYOUT_SLATEPORT_CITY, CONNECTION_NORTH, 0},
    {LAYOUT_ROUTE134, LAYOUT_SLATEPORT_CITY, CONNECTION_WEST, 0},
    {LAYOUT_ROUTE112, LAYOUT_LAVARIDGE_TOWN, CONNECTION_WEST, 40},
    {LAYOUT_ROUTE104, LAYOUT_PETALBURG_CITY, CONNECTION_EAST, 50},
    {LAYOUT_ROUTE102, LAYOUT_PETALBURG_CITY, CONNECTION_WEST, -10},
    {LAYOUT_ROUTE119, LAYOUT_FORTREE_CITY, CONNECTION_EAST, 0},
    {LAYOUT_ROUTE120, LAYOUT_FORTREE_CITY, CONNECTION_WEST, 0},
    {LAYOUT_ROUTE121, LAYOUT_LILYCOVE_CITY, CONNECTION_EAST, -10},
    {LAYOUT_ROUTE124, LAYOUT_LILYCOVE_CITY, CONNECTION_WEST, 10},
    {LAYOUT_ROUTE124, LAYOUT_MOSSDEEP_CITY, CONNECTION_EAST, 40},
    {LAYOUT_ROUTE125, LAYOUT_MOSSDEEP_CITY, CONNECTION_SOUTH, 0},
    {LAYOUT_ROUTE127, LAYOUT_MOSSDEEP_CITY, CONNECTION_NORTH, 0},
    {LAYOUT_ROUTE114, LAYOUT_FALLARBOR_TOWN, CONNECTION_EAST, 0},
    {LAYOUT_ROUTE113, LAYOUT_FALLARBOR_TOWN, CONNECTION_WEST, 0},
    {LAYOUT_ROUTE117, LAYOUT_VERDANTURF_TOWN, CONNECTION_WEST, 0},
    {LAYOUT_ROUTE116, LAYOUT_VERDANTURF_TOWN, CONNECTION_SOUTH, 80},
    {LAYOUT_ROUTE101, LAYOUT_OLDALE_TOWN, CONNECTION_NORTH, 0},
    {LAYOUT_ROUTE102, LAYOUT_OLDALE_TOWN, CONNECTION_EAST, 0},
    {LAYOUT_ROUTE103, LAYOUT_OLDALE_TOWN, CONNECTION_SOUTH, 0},
    {LAYOUT_ROUTE101, LAYOUT_LITTLEROOT_TOWN, CONNECTION_SOUTH, 0},
    {LAYOUT_ROUTE131, LAYOUT_PACIFIDLOG_TOWN, CONNECTION_WEST, 0},
    {LAYOUT_ROUTE132, LAYOUT_PACIFIDLOG_TOWN, CONNECTION_EAST, 0},
    {LAYOUT_ROUTE128, LAYOUT_EVER_GRANDE_CITY, CONNECTION_EAST, -40},
};

static const u16 sRedesignedCities[][2] =
{
    {LAYOUT_MAUVILLE_CITY, HEAL_LOCATION_MAUVILLE_CITY},
    {LAYOUT_RUSTBORO_CITY, HEAL_LOCATION_RUSTBORO_CITY},
    {LAYOUT_DEWFORD_TOWN, HEAL_LOCATION_DEWFORD_TOWN},
    {LAYOUT_SLATEPORT_CITY, HEAL_LOCATION_SLATEPORT_CITY},
    {LAYOUT_LAVARIDGE_TOWN, HEAL_LOCATION_LAVARIDGE_TOWN},
    {LAYOUT_PETALBURG_CITY, HEAL_LOCATION_PETALBURG_CITY},
    {LAYOUT_FORTREE_CITY, HEAL_LOCATION_FORTREE_CITY},
    {LAYOUT_LILYCOVE_CITY, HEAL_LOCATION_LILYCOVE_CITY},
    {LAYOUT_MOSSDEEP_CITY, HEAL_LOCATION_MOSSDEEP_CITY},
    {LAYOUT_SOOTOPOLIS_CITY, HEAL_LOCATION_SOOTOPOLIS_CITY},
    {LAYOUT_FALLARBOR_TOWN, HEAL_LOCATION_FALLARBOR_TOWN},
    {LAYOUT_VERDANTURF_TOWN, HEAL_LOCATION_VERDANTURF_TOWN},
    {LAYOUT_OLDALE_TOWN, HEAL_LOCATION_OLDALE_TOWN},
    {LAYOUT_LITTLEROOT_TOWN, HEAL_LOCATION_LITTLEROOT_TOWN_BRENDANS_HOUSE},
    {LAYOUT_PACIFIDLOG_TOWN, HEAL_LOCATION_PACIFIDLOG_TOWN},
    {LAYOUT_EVER_GRANDE_CITY, HEAL_LOCATION_EVER_GRANDE_CITY},
};

// What a leader did to the streets is on the map itself; these are the blocks after the player has won.
struct ChangedBlock
{
    u8 x;
    u8 y;
    u16 block;
};

struct CityChange
{
    u16 layout;
    u16 flag;
    u16 count;
    const struct ChangedBlock *blocks;
};

#include "data/cities/queen_city.h"
#include "data/cities/expo_city.h"
#include "data/cities/oaktown.h"
#include "data/cities/harbourton.h"
#include "data/cities/frisco.h"
#include "data/cities/octavia.h"
#include "data/cities/alpenwald.h"
#include "data/cities/salem_city.h"
#include "data/cities/westville.h"
#include "data/cities/eisen.h"
#include "data/cities/zandahr.h"
#include "data/cities/cape.h"
#include "data/cities/bronx.h"
#include "data/cities/brook.h"
#include "data/cities/atlantis.h"
#include "data/cities/citadel.h"

static const struct CityChange sCityChanges[] =
{
    {LAYOUT_MAUVILLE_CITY, FLAG_DEFEATED_MAUVILLE_GYM, ARRAY_COUNT(sQueenCityAfter), sQueenCityAfter},
    {LAYOUT_RUSTBORO_CITY, FLAG_DEFEATED_RUSTBORO_GYM, ARRAY_COUNT(sExpoCityAfter), sExpoCityAfter},
    {LAYOUT_DEWFORD_TOWN, FLAG_DEFEATED_DEWFORD_GYM, ARRAY_COUNT(sOaktownAfter), sOaktownAfter},
    {LAYOUT_SLATEPORT_CITY, FLAG_DELIVERED_DEVON_GOODS, ARRAY_COUNT(sHarbourtonAfter), sHarbourtonAfter},
    {LAYOUT_LAVARIDGE_TOWN, FLAG_DEFEATED_LAVARIDGE_GYM, ARRAY_COUNT(sFriscoAfter), sFriscoAfter},
    {LAYOUT_PETALBURG_CITY, FLAG_DEFEATED_PETALBURG_GYM, ARRAY_COUNT(sOctaviaAfter), sOctaviaAfter},
    {LAYOUT_FORTREE_CITY, FLAG_DEFEATED_FORTREE_GYM, ARRAY_COUNT(sAlpenwaldAfter), sAlpenwaldAfter},
    {LAYOUT_LILYCOVE_CITY, FLAG_HIDE_LILYCOVE_CITY_AQUA_GRUNTS, ARRAY_COUNT(sSalemCityAfter), sSalemCityAfter},
    {LAYOUT_MOSSDEEP_CITY, FLAG_BADGE07_GET, ARRAY_COUNT(sWestvilleAfter), sWestvilleAfter},
    {LAYOUT_SOOTOPOLIS_CITY, FLAG_BADGE08_GET, ARRAY_COUNT(sEisenAfter), sEisenAfter},
    {LAYOUT_FALLARBOR_TOWN, 0, ARRAY_COUNT(sZandahrAfter), sZandahrAfter},
    {LAYOUT_VERDANTURF_TOWN, 0, ARRAY_COUNT(sCapeAfter), sCapeAfter},
    {LAYOUT_OLDALE_TOWN, 0, ARRAY_COUNT(sBronxAfter), sBronxAfter},
    {LAYOUT_LITTLEROOT_TOWN, 0, ARRAY_COUNT(sBrookAfter), sBrookAfter},
    {LAYOUT_PACIFIDLOG_TOWN, 0, ARRAY_COUNT(sAtlantisAfter), sAtlantisAfter},
    {LAYOUT_EVER_GRANDE_CITY, 0, ARRAY_COUNT(sCitadelAfter), sCitadelAfter},
};

static EWRAM_DATA struct MapLayout sLayoutNearCity = {0};

static const struct MapLayout *GetCitySeenFrom(const struct MapLayout *route, u32 mapLayoutId)
{
    s32 x = gSaveBlock1Ptr->pos.x, y = gSaveBlock1Ptr->pos.y;

    for (u32 i = 0; i < ARRAY_COUNT(sCityOutskirts); i++)
    {
        bool32 isNear = FALSE;
        const struct MapLayout *city;
        s32 along, length;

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
        if (!isNear)
            continue;

        city = GetMapLayout(sCityOutskirts[i].cityLayout);
        if (sCityOutskirts[i].cityIsTo == CONNECTION_NORTH || sCityOutskirts[i].cityIsTo == CONNECTION_SOUTH)
            along = x - sCityOutskirts[i].offset, length = city->width;
        else
            along = y - sCityOutskirts[i].offset, length = city->height;
        if (along >= -NEAR_SIDE && along < length + NEAR_SIDE)
            return city;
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

static bool32 IsCityWhole(const struct CityChange *change)
{
    // OTTO is a kind man until his test goes wrong, and so nothing in OCTAVIA is broken before that
    if (change->layout == LAYOUT_PETALBURG_CITY && VarGet(VAR_PETALBURG_GYM_STATE) < 6)
        return TRUE;
    // Everyone comes back to ZANDAHR once THANATOS has fallen
    if (change->layout == LAYOUT_FALLARBOR_TOWN)
        return VarGet(VAR_MT_VOR_STATE) >= 7;
    return FlagGet(change->flag);
}

// After blocks (srcX, srcY, width, height) of a city were copied to (destX, destY) of the map in memory
void ApplyCityChanges(u32 mapLayoutId, s32 destX, s32 destY, s32 srcX, s32 srcY, s32 width, s32 height)
{
    for (u32 i = 0; i < ARRAY_COUNT(sCityChanges); i++)
    {
        const struct CityChange *change = &sCityChanges[i];

        if (change->layout != mapLayoutId || !IsCityWhole(change))
            continue;
        for (u32 j = 0; j < change->count; j++)
        {
            s32 x = change->blocks[j].x - srcX, y = change->blocks[j].y - srcY;

            if (x >= 0 && y >= 0 && x < width && y < height)
                gBackupMapLayout.map[(destY + y) * gBackupMapLayout.width + destX + x] = change->blocks[j].block;
        }
    }
}

// Nobody can walk over the blocks from (VAR_0x8004, VAR_0x8005), VAR_0x8006 wide and VAR_0x8007 high, whatever is painted on them
void MakeTilesSolid(void)
{
    for (u32 y = 0; y < gSpecialVar_0x8007; y++)
    {
        for (u32 x = 0; x < gSpecialVar_0x8006; x++)
            MapGridSetMetatileImpassabilityAt(gSpecialVar_0x8004 + x + MAP_OFFSET, gSpecialVar_0x8005 + y + MAP_OFFSET, TRUE);
    }
}
