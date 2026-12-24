#include "global.h"
#include "decompress.h"
#include "event_data.h"
#include "malloc.h"
#include "palette.h"
#include "seen_map.h"
#include "constants/region_map_sections.h"

// Registones: the map of TITAN starts dark, and every place lights up once the player has been there

#define SEEN_MAP_WIDTH   30
#define SEEN_MAP_HEIGHT  20
#define FULL_MAP_WIDTH   64
#define FIRST_MAP_COLOR  112
#define MAX_MAP_TILES    256
#define BASE_TILES_SIZE  (240 * 64)
#define NUM_SEEN_ROUTES  (MAPSEC_ROUTE_134 - MAPSEC_ROUTE_101 + 1)
#define SEEN_MAP_READY   0x5E // so that a save from before this map is noticed

#include "data/region_map/seen_map.h"

struct SeenMapWork
{
    u8 ALIGNED(4) baseTiles[BASE_TILES_SIZE];
    u8 ALIGNED(4) baseMap[FULL_MAP_WIDTH * FULL_MAP_WIDTH];
    u8 ALIGNED(4) newMap[FULL_MAP_WIDTH * FULL_MAP_WIDTH];
    u32 sums[MAX_MAP_TILES];
    u32 tile[16];
    bool8 lit[SEEN_MAP_HEIGHT + 2][SEEN_MAP_WIDTH + 2]; // with a border, so that every square has neighbors
    u32 numTiles;
};

static const u16 sTownFlags[][2] =
{
    {MAPSEC_LITTLEROOT_TOWN,  FLAG_VISITED_LITTLEROOT_TOWN},
    {MAPSEC_OLDALE_TOWN,      FLAG_VISITED_OLDALE_TOWN},
    {MAPSEC_DEWFORD_TOWN,     FLAG_VISITED_DEWFORD_TOWN},
    {MAPSEC_LAVARIDGE_TOWN,   FLAG_VISITED_LAVARIDGE_TOWN},
    {MAPSEC_FALLARBOR_TOWN,   FLAG_VISITED_FALLARBOR_TOWN},
    {MAPSEC_VERDANTURF_TOWN,  FLAG_VISITED_VERDANTURF_TOWN},
    {MAPSEC_PACIFIDLOG_TOWN,  FLAG_VISITED_PACIFIDLOG_TOWN},
    {MAPSEC_PETALBURG_CITY,   FLAG_VISITED_PETALBURG_CITY},
    {MAPSEC_SLATEPORT_CITY,   FLAG_VISITED_SLATEPORT_CITY},
    {MAPSEC_MAUVILLE_CITY,    FLAG_VISITED_MAUVILLE_CITY},
    {MAPSEC_RUSTBORO_CITY,    FLAG_VISITED_RUSTBORO_CITY},
    {MAPSEC_FORTREE_CITY,     FLAG_VISITED_FORTREE_CITY},
    {MAPSEC_LILYCOVE_CITY,    FLAG_VISITED_LILYCOVE_CITY},
    {MAPSEC_MOSSDEEP_CITY,    FLAG_VISITED_MOSSDEEP_CITY},
    {MAPSEC_SOOTOPOLIS_CITY,  FLAG_VISITED_SOOTOPOLIS_CITY},
    {MAPSEC_EVER_GRANDE_CITY, FLAG_VISITED_EVER_GRANDE_CITY},
    {MAPSEC_BATTLE_FRONTIER,  FLAG_LANDMARK_BATTLE_FRONTIER},
    {MAPSEC_SOUTHERN_ISLAND,  FLAG_LANDMARK_SOUTHERN_ISLAND},
};

// In a save from before this map, whoever has been to the town must have come along the routes
static const struct
{
    u16 flag;
    u8 routes[5];
} sWaysToTowns[] =
{
    {FLAG_VISITED_OLDALE_TOWN,      {101}},
    {FLAG_VISITED_PETALBURG_CITY,   {102, 103}},
    {FLAG_VISITED_RUSTBORO_CITY,    {104}},
    {FLAG_VISITED_DEWFORD_TOWN,     {105, 106, 116}},
    {FLAG_VISITED_SLATEPORT_CITY,   {107, 108, 109}},
    {FLAG_VISITED_MAUVILLE_CITY,    {110}},
    {FLAG_VISITED_VERDANTURF_TOWN,  {117}},
    {FLAG_VISITED_FALLARBOR_TOWN,   {111, 112, 113}},
    {FLAG_VISITED_LAVARIDGE_TOWN,   {112}},
    {FLAG_VISITED_FORTREE_CITY,     {118, 119}},
    {FLAG_VISITED_LILYCOVE_CITY,    {120, 121}},
    {FLAG_VISITED_MOSSDEEP_CITY,    {124, 125}},
    {FLAG_VISITED_SOOTOPOLIS_CITY,  {126, 127, 128}},
    {FLAG_VISITED_PACIFIDLOG_TOWN,  {132, 133, 134}},
};

static void SetRouteSeen(u32 route)
{
    gSaveBlock3Ptr->seenRoutes[route / 8] |= 1 << (route % 8);
}

static void PrepareSeenRoutes(void)
{
    u32 i, j;

    if (gSaveBlock3Ptr->seenRoutesReady == SEEN_MAP_READY)
        return;

    memset(gSaveBlock3Ptr->seenRoutes, 0, sizeof(gSaveBlock3Ptr->seenRoutes));
    for (i = 0; i < ARRAY_COUNT(sWaysToTowns); i++)
    {
        if (!FlagGet(sWaysToTowns[i].flag))
            continue;
        for (j = 0; j < ARRAY_COUNT(sWaysToTowns[i].routes) && sWaysToTowns[i].routes[j] != 0; j++)
            SetRouteSeen(sWaysToTowns[i].routes[j] - 101);
    }
    gSaveBlock3Ptr->seenRoutesReady = SEEN_MAP_READY;
}

void SeePlace(mapsec_u16_t mapSec)
{
    PrepareSeenRoutes();
    if (mapSec >= MAPSEC_ROUTE_101 && mapSec <= MAPSEC_ROUTE_134)
        SetRouteSeen(mapSec - MAPSEC_ROUTE_101);
}

bool32 HasSeenPlace(mapsec_u16_t mapSec)
{
    u32 i;

    PrepareSeenRoutes();
    if (mapSec == gMapHeader.regionMapSectionId)
        return TRUE;
    if (mapSec >= MAPSEC_ROUTE_101 && mapSec <= MAPSEC_ROUTE_134)
    {
        i = mapSec - MAPSEC_ROUTE_101;
        return (gSaveBlock3Ptr->seenRoutes[i / 8] >> (i % 8)) & 1;
    }
    for (i = 0; i < ARRAY_COUNT(sTownFlags); i++)
    {
        if (sTownFlags[i][0] == mapSec)
            return FlagGet(sTownFlags[i][1]);
    }
    return FALSE;
}

u32 GetPercentOfTitanSeen(void)
{
    u32 i, seen = 0;

    for (i = 0; i < NUM_SEEN_ROUTES; i++)
        seen += HasSeenPlace(MAPSEC_ROUTE_101 + i);
    for (i = 0; i < ARRAY_COUNT(sTownFlags); i++)
        seen += HasSeenPlace(sTownFlags[i][0]);
    return seen * 100 / (NUM_SEEN_ROUTES + ARRAY_COUNT(sTownFlags));
}

static u8 GetDarkTwin(u32 color)
{
    if (color < FIRST_MAP_COLOR || color >= FIRST_MAP_COLOR + ARRAY_COUNT(sDarkTwins))
        return color;
    return sDarkTwins[color - FIRST_MAP_COLOR];
}

// Paints one square, lit or dark, with light spilling in from lit neighbors
static void PaintSquare(struct SeenMapWork *work, const u8 *src, u32 x, u32 y, bool32 spill)
{
    u32 i, j;
    u8 *dst = (u8 *)work->tile;
    bool32 left = spill && work->lit[y + 1][x], right = spill && work->lit[y + 1][x + 2];
    bool32 up = spill && work->lit[y][x + 1], down = spill && work->lit[y + 2][x + 1];

    if (work->lit[y + 1][x + 1])
    {
        memcpy(dst, src, 64);
        return;
    }
    for (j = 0; j < 8; j++)
    {
        for (i = 0; i < 8; i++, src++, dst++)
        {
            if ((left && i < sLightSpill[j]) || (right && 7 - i < sLightSpill[j])
             || (up && j < sLightSpill[i]) || (down && 7 - j < sLightSpill[i]))
                *dst = *src;
            else
                *dst = GetDarkTwin(*src);
        }
    }
}

// Returns the number of the painted square in VRAM, or MAX_MAP_TILES if there is no room for it
static u32 PlaceSquare(struct SeenMapWork *work, u32 *vram)
{
    u32 i, sum = 0;

    for (i = 0; i < ARRAY_COUNT(work->tile); i++)
        sum = sum * 31 + work->tile[i];
    for (i = 0; i < work->numTiles; i++)
    {
        if (work->sums[i] == sum && memcmp(vram + i * 16, work->tile, 64) == 0)
            return i;
    }
    if (work->numTiles == MAX_MAP_TILES)
        return MAX_MAP_TILES;
    CpuCopy32(work->tile, vram + work->numTiles * 16, 64);
    work->sums[work->numTiles] = sum;
    return work->numTiles++;
}

bool32 DrawSeenMap(const u32 *gfx, const u32 *tilemap, u32 charBase, u32 mapBase)
{
    u32 x, y, square;
    u32 *vram = (u32 *)BG_CHAR_ADDR(charBase);
    struct SeenMapWork *work;

    if (GetDecompressedDataSize(gfx) > BASE_TILES_SIZE || (work = AllocZeroed(sizeof(*work))) == NULL)
        return FALSE;

    DecompressDataWithHeaderWram(gfx, work->baseTiles);
    DecompressDataWithHeaderWram(tilemap, work->baseMap);
    for (y = 0; y < SEEN_MAP_HEIGHT; y++)
    {
        for (x = 0; x < SEEN_MAP_WIDTH; x++)
        {
            // Most squares have the same owner as the one before
            if (x != 0 && sSquareOwners[y][x] == sSquareOwners[y][x - 1])
                work->lit[y + 1][x + 1] = work->lit[y + 1][x];
            else
                work->lit[y + 1][x + 1] = HasSeenPlace(sSquareOwners[y][x]);
        }
    }

    // The open sea comes first, and fills everything around the map
    memcpy(work->tile, work->baseTiles, 64);
    PlaceSquare(work, vram);
    for (y = 0; y < SEEN_MAP_HEIGHT; y++)
    {
        for (x = 0; x < SEEN_MAP_WIDTH; x++)
        {
            const u8 *src = &work->baseTiles[work->baseMap[y * FULL_MAP_WIDTH + x] * 64];

            PaintSquare(work, src, x, y, TRUE);
            square = PlaceSquare(work, vram);
            if (square == MAX_MAP_TILES)
            {
                PaintSquare(work, src, x, y, FALSE);
                square = PlaceSquare(work, vram);
            }
            work->newMap[y * FULL_MAP_WIDTH + x] = (square == MAX_MAP_TILES) ? 0 : square;
        }
    }
    CpuCopy32(work->newMap, (void *)BG_SCREEN_ADDR(mapBase), sizeof(work->newMap));
    Free(work);
    return TRUE;
}

void LoadSeenMapPalette(u32 offset)
{
    LoadPalette(sSeenMapPalette, offset, sizeof(sSeenMapPalette));
}
