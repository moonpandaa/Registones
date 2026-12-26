#include "global.h"
#include "field_camera.h"
#include "fieldmap.h"
#include "painted_door.h"
#include "palette.h"
#include "constants/rgb.h"

// The redrawn towns have dozens of different doors. Instead of storing pictures of each one opening,
// the frames are made from the pixels of the closed door while the game runs.

#define DOOR_TILES_MAX   16
#define DOOR_TILE_START  (NUM_TILES_TOTAL - DOOR_TILES_MAX)
#define TILE_SIDE        8
#define BLOCK_SIDE       16
#define TILE_NUM_MASK    0x3FF
#define TILE_HFLIP       (1 << 10)
#define TILE_VFLIP       (1 << 11)
#define TILE_PAL(entry)  ((entry) >> 12)
#define TILES_PER_LAYER  4
#define NO_COLOR         0xFF

enum DoorwayColor
{
    DOORWAY_SHADOW,
    DOORWAY_ROOM,
    DOORWAY_SILL,
    DOORWAY_FLOOR,
    DOORWAY_COLORS_COUNT,
};

static const u16 sDoorwayColors[DOORWAY_COLORS_COUNT] =
{
    [DOORWAY_SHADOW] = RGB(3, 3, 4),
    [DOORWAY_ROOM]   = RGB(5, 6, 11),
    [DOORWAY_SILL]   = RGB(16, 11, 8),
    [DOORWAY_FLOOR]  = RGB(22, 17, 10),
};

// How much of a leaf is still seen in each frame, in eighths
static const u8 sLeafWidths[PAINTED_DOOR_FRAMES] = {6, 3, 1};

static const u16 *GetBlockTiles(s32 x, s32 y)
{
    const struct MapLayout *layout = gMapHeader.mapLayout;
    u32 metatile = MapGridGetMetatileIdAt(x, y);

    if (metatile < NUM_METATILES_IN_PRIMARY)
        return layout->primaryTileset->metatiles + metatile * NUM_TILES_PER_METATILE;
    return layout->secondaryTileset->metatiles + (metatile - NUM_METATILES_IN_PRIMARY) * NUM_TILES_PER_METATILE;
}

static u32 GetTilePixel(u32 entry, u32 px, u32 py)
{
    const u8 *tile = (const u8 *)(VRAM + TILE_OFFSET_4BPP(entry & TILE_NUM_MASK));
    u32 pair;

    if (entry & TILE_HFLIP)
        px = TILE_SIDE - 1 - px;
    if (entry & TILE_VFLIP)
        py = TILE_SIDE - 1 - py;
    pair = tile[py * 4 + px / 2];
    return (px & 1) ? pair >> 4 : pair & 0xF;
}

static bool32 IsTileBlank(u32 entry)
{
    const u32 *tile = (const u32 *)(VRAM + TILE_OFFSET_4BPP(entry & TILE_NUM_MASK));

    for (u32 i = 0; i < TILE_SIZE_4BPP / sizeof(u32); i++)
    {
        if (tile[i] != 0)
            return FALSE;
    }
    return TRUE;
}

// The color a player sees at a pixel (counted from the corner of the block at x, y): palette * 16 + number
static u32 GetSeenColor(s32 x, s32 y, s32 px, s32 py)
{
    const u16 *tiles = GetBlockTiles(x + (px >> 4), y + (py >> 4));
    u32 corner = ((px >> 3) & 1) + ((py >> 3) & 1) * 2;
    u32 entry = tiles[TILES_PER_LAYER + corner];
    u32 color = GetTilePixel(entry, px & 7, py & 7);

    if (color == 0)
    {
        entry = tiles[corner];
        color = GetTilePixel(entry, px & 7, py & 7);
    }
    return TILE_PAL(entry) * 16 + color;
}

static u32 FindNearestColor(u32 pal, u32 color)
{
    u32 best = 1, bestDistance = UINT32_MAX;

    for (u32 i = 1; i < 16; i++)
    {
        u32 other = gPlttBufferUnfaded[BG_PLTT_ID(pal) + i];
        s32 r = GET_R(other) - GET_R(color), g = GET_G(other) - GET_G(color), b = GET_B(other) - GET_B(color);
        u32 distance = r * r + g * g + b * b;

        if (distance < bestDistance)
        {
            bestDistance = distance;
            best = i;
        }
    }
    return best;
}

// Which column of the closed door is seen at column px of the opening one. Returns FALSE if the leaf is out of the way.
static bool32 GetLeafColumn(const struct PaintedDoor *door, u32 frame, s32 px, s32 *column, bool32 *isEdge)
{
    s32 left = door->left, right = door->right, middle = (left + right) / 2;
    bool32 hingeRight = (door->style == PAINTED_DOOR_SWING_RIGHT);
    bool32 slides = (door->style == PAINTED_DOOR_SLIDE || door->style == PAINTED_DOOR_SLIDE_ONE);
    s32 width, seen, i;

    if (door->style == PAINTED_DOOR_DOUBLE || door->style == PAINTED_DOOR_SLIDE)
    {
        hingeRight = (px >= middle);
        if (hingeRight)
            left = middle;
        else
            right = middle;
    }

    width = right - left;
    seen = max(1, width * sLeafWidths[frame] / 8);
    i = hingeRight ? right - 1 - px : px - left; // Counted from the hinge
    if (i >= seen)
        return FALSE;

    *isEdge = (!slides && i == seen - 1);
    if (slides)
        i += width - seen;
    else
        i = i * width / seen;
    *column = hingeRight ? right - 1 - i : left + i;
    return TRUE;
}

static u32 GetDoorwayColor(const struct PaintedDoor *door, s32 py)
{
    if (py == door->top)
        return DOORWAY_SHADOW;
    if (py == door->bottom - 1)
        return DOORWAY_FLOOR;
    if (py == door->bottom - 2)
        return DOORWAY_SILL;
    return DOORWAY_ROOM;
}

// Makes one 8x8 tile of the opening door. tileX and tileY are in pixels from the corner of the block at x, y.
static void MakeDoorTile(const struct PaintedDoor *door, u32 frame, s32 x, s32 y, s32 tileX, s32 tileY, u32 entry, u32 tileNum)
{
    u32 tile[TILE_SIZE_4BPP / sizeof(u32)];
    u8 doorway[DOORWAY_COLORS_COUNT];
    u8 converted[16];
    u32 pal = TILE_PAL(entry), convertedPal = pal;

    for (u32 i = 0; i < DOORWAY_COLORS_COUNT; i++)
        doorway[i] = FindNearestColor(pal, sDoorwayColors[i]);

    for (s32 row = 0; row < TILE_SIDE; row++)
    {
        s32 py = tileY + row;

        tile[row] = 0;
        for (s32 col = 0; col < TILE_SIDE; col++)
        {
            s32 px = tileX + col, column;
            bool32 isEdge;
            u32 color;

            if (px < door->left || px >= door->right || py < door->top || py >= door->bottom)
            {
                color = GetTilePixel(entry, col, row);
            }
            else if (!GetLeafColumn(door, frame, px, &column, &isEdge))
            {
                color = doorway[GetDoorwayColor(door, py)];
            }
            else if (isEdge)
            {
                color = doorway[DOORWAY_SILL];
            }
            else
            {
                u32 seen = GetSeenColor(x, y, column, py);

                color = seen % 16;
                if (seen / 16 != pal)
                {
                    if (seen / 16 != convertedPal)
                    {
                        convertedPal = seen / 16;
                        memset(converted, NO_COLOR, sizeof(converted));
                    }
                    if (converted[color] == NO_COLOR)
                        converted[color] = FindNearestColor(pal, gPlttBufferUnfaded[BG_PLTT_ID(convertedPal) + color]);
                    color = converted[color];
                }
            }
            tile[row] |= color << (col * 4);
        }
    }
    CpuFastCopy(tile, (void *)(VRAM + TILE_OFFSET_4BPP(tileNum)), TILE_SIZE_4BPP);
}

void DrawPaintedDoor(const struct PaintedDoor *door, u32 frame, s32 x, s32 y)
{
    u32 tileNum = DOOR_TILE_START;

    for (s32 blockY = door->top >> 4; blockY <= (door->bottom - 1) >> 4; blockY++)
    {
        for (s32 blockX = door->left >> 4; blockX <= (door->right - 1) >> 4; blockX++)
        {
            u16 tiles[NUM_TILES_PER_METATILE];

            memcpy(tiles, GetBlockTiles(x + blockX, y + blockY), sizeof(tiles));
            for (u32 corner = 0; corner < TILES_PER_LAYER; corner++)
            {
                s32 tileX = blockX * BLOCK_SIDE + (corner & 1) * TILE_SIDE;
                s32 tileY = blockY * BLOCK_SIDE + (corner >> 1) * TILE_SIDE;
                u32 slot = corner;

                if (tileX >= door->right || tileX + TILE_SIDE <= door->left || tileY >= door->bottom || tileY + TILE_SIDE <= door->top)
                    continue;
                if (tileNum == NUM_TILES_TOTAL)
                    return;
                if (!IsTileBlank(tiles[TILES_PER_LAYER + corner]))
                    slot += TILES_PER_LAYER;
                MakeDoorTile(door, frame, x, y, tileX, tileY, tiles[slot], tileNum);
                tiles[slot] = (tiles[slot] & ~(TILE_NUM_MASK | TILE_HFLIP | TILE_VFLIP)) | tileNum;
                tileNum++;
            }
            // Whoever walks in is seen in front of the doorway, but still goes under what hangs above it
            if (blockY == 0)
                DrawDoorMetatileAt(x + blockX, y, tiles);
            else
                DrawMetatileTilesAt(x + blockX, y + blockY, tiles);
        }
    }
}

void DrawPaintedDoorClosed(const struct PaintedDoor *door, s32 x, s32 y)
{
    for (s32 blockY = door->top >> 4; blockY <= (door->bottom - 1) >> 4; blockY++)
    {
        for (s32 blockX = door->left >> 4; blockX <= (door->right - 1) >> 4; blockX++)
            CurrentMapDrawMetatileAt(x + blockX, y + blockY);
    }
}
