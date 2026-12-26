#include "global.h"
#include "decompress.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "fieldmap.h"
#include "floating_metal.h"
#include "sprite.h"
#include "trig.h"
#include "constants/flags.h"
#include "constants/map_groups.h"

// Registones: until MAGNUS is beaten, the metal of EISEN CITY circles his lair.
// Two rings: a tight one around the helmet, and a wide one over the lake that turns the other way.
// The pictures are drawn by scripts/cities/floating_metal.py

#define TAG_FLOATING_METAL 0x7E20

#define METAL_TILES 128

// The spot the rings turn around, in blocks (the middle of the helmet)
#define LAIR_X 31
#define LAIR_Y 29

struct FloatingMetal
{
    u8 tile;        // first tile in the sheet
    bool8 isWide;   // 64x32 instead of 32x32
    bool8 isOuter;  // in the ring over the lake
    u8 start;       // where on the ring it begins, 256 = once around
    s8 height;      // pixels, up is negative
    s8 spin;        // how fast it turns, 0 = it only rocks
};

static const u32 sFloatingMetal_Gfx[] = INCGFX_U32("graphics/eisen/metal.png", ".4bpp.smol");
static const u16 sFloatingMetal_Pal[] = INCGFX_U16("graphics/eisen/metal.png", ".gbapal");

enum
{
    TILE_TRAM   = 0,
    TILE_GIRDER = 32,
    TILE_PLATE  = 64,
    TILE_GEAR   = 80,
    TILE_SAFE   = 96,
    TILE_ANVIL  = 112,
};

static const struct FloatingMetal sFloatingMetal[] =
{
    {TILE_GIRDER, TRUE,  FALSE,   0,  -6,  1},
    {TILE_PLATE,  FALSE, FALSE,  51,   6, -2},
    {TILE_GEAR,   FALSE, FALSE, 102, -10,  3},
    {TILE_ANVIL,  FALSE, FALSE, 154,   4,  0},
    {TILE_PLATE,  FALSE, FALSE, 205,  -4,  2},
    {TILE_TRAM,   TRUE,  TRUE,    0,   0,  0},
    {TILE_GIRDER, TRUE,  TRUE,   64,   4, -1},
    {TILE_SAFE,   FALSE, TRUE,  128,  -4,  0},
    {TILE_GEAR,   FALSE, TRUE,  192,   2, -2},
};

#define sPiece  data[0]
#define sTime   data[1]
#define sBaseX  data[2]
#define sBaseY  data[3]

static void SpriteCB_FloatingMetal(struct Sprite *sprite);

static const struct SpriteTemplate sSpriteTemplate_FloatingMetal =
{
    .tileTag = TAG_FLOATING_METAL,
    .paletteTag = TAG_FLOATING_METAL,
    .oam = &gDummyOamData,
    .anims = gDummySpriteAnimTable,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCB_FloatingMetal,
};

static bool32 IsMetalFloating(void)
{
    return gSaveBlock1Ptr->location.mapGroup == MAP_GROUP(MAP_SOOTOPOLIS_CITY)
        && gSaveBlock1Ptr->location.mapNum == MAP_NUM(MAP_SOOTOPOLIS_CITY)
        && !FlagGet(FLAG_BADGE08_GET);
}

static void SpriteCB_FloatingMetal(struct Sprite *sprite)
{
    const struct FloatingMetal *piece = &sFloatingMetal[sprite->sPiece];
    u32 angle;
    s32 depth, scale, screenX, screenY, rotation;

    if (!IsMetalFloating())
    {
        DestroySprite(sprite);
        return;
    }

    sprite->sTime++;
    if (piece->isOuter)
        angle = (piece->start - sprite->sTime / 5) & 0xFF;
    else
        angle = (piece->start + sprite->sTime / 3) & 0xFF;

    depth = gSineTable[angle]; // -256 = behind the lair, 256 = in front of it
    if (piece->isOuter)
    {
        sprite->x = sprite->sBaseX + gSineTable[angle + 64] * 116 / 256;
        sprite->y = sprite->sBaseY + 36 + depth * (depth < 0 ? 40 : 104) / 256;
    }
    else
    {
        sprite->x = sprite->sBaseX + gSineTable[angle + 64] * 74 / 256;
        sprite->y = sprite->sBaseY + depth * 17 / 256;
    }
    sprite->y += piece->height + gSineTable[(sprite->sTime * 2 + piece->start) & 0xFF] * 3 / 256;

    // Behind the helmet it is hidden by it, in front it passes over everybody's head
    sprite->oam.priority = (depth < 0) ? 3 : 1;
    sprite->subpriority = (depth < 0) ? 0xF0 : 0;

    screenX = sprite->x + gSpriteCoordOffsetX;
    screenY = sprite->y + gSpriteCoordOffsetY;
    sprite->invisible = (screenX < -64 || screenX > DISPLAY_WIDTH + 64 || screenY < -48 || screenY > DISPLAY_HEIGHT + 48);
    if (sprite->invisible)
        return;

    scale = 280 - depth / 8; // farther away is smaller; 256 = as drawn
    if (piece->spin)
        rotation = (sprite->sTime * piece->spin * 128 + piece->start * 256) & 0xFFFF;
    else
        rotation = (gSineTable[(sprite->sTime + piece->start) & 0xFF] * 8) & 0xFFFF;
    SetOamMatrixRotationScaling(sprite->oam.matrixNum, scale, scale, rotation);
}

// Called once the map's object events have been put in place
void TryCreateFloatingMetal(void)
{
    struct CompressedSpriteSheet sheet = {sFloatingMetal_Gfx, METAL_TILES * TILE_SIZE_4BPP, TAG_FLOATING_METAL};
    struct SpritePalette palette = {sFloatingMetal_Pal, TAG_FLOATING_METAL};
    s16 baseX = LAIR_X + MAP_OFFSET, baseY = LAIR_Y + MAP_OFFSET;

    if (!IsMetalFloating() || GetSpriteTileStartByTag(TAG_FLOATING_METAL) != 0xFFFF)
        return;

    LoadCompressedSpriteSheet(&sheet);
    if (GetSpriteTileStartByTag(TAG_FLOATING_METAL) == 0xFFFF)
        return;
    LoadSpritePalette(&palette);
    SetSpritePosToOffsetMapCoords(&baseX, &baseY, 8, 8);

    for (u32 i = 0; i < ARRAY_COUNT(sFloatingMetal); i++)
    {
        u32 matrixNum = AllocOamMatrix();
        u32 spriteId;
        struct Sprite *sprite;

        if (matrixNum == 0xFF)
            return;
        spriteId = CreateSprite(&sSpriteTemplate_FloatingMetal, baseX, baseY, 0);
        if (spriteId == MAX_SPRITES)
        {
            FreeOamMatrix(matrixNum);
            return;
        }
        sprite = &gSprites[spriteId];
        sprite->sPiece = i;
        sprite->sBaseX = baseX;
        sprite->sBaseY = baseY;
        sprite->coordOffsetEnabled = TRUE;
        sprite->oam.shape = sFloatingMetal[i].isWide ? SPRITE_SHAPE(64x32) : SPRITE_SHAPE(32x32);
        sprite->oam.size = sFloatingMetal[i].isWide ? SPRITE_SIZE(64x32) : SPRITE_SIZE(32x32);
        sprite->oam.affineMode = ST_OAM_AFFINE_DOUBLE;
        sprite->oam.matrixNum = matrixNum;
        sprite->oam.tileNum += sFloatingMetal[i].tile;
        CalcCenterToCornerVec(sprite, sprite->oam.shape, sprite->oam.size, ST_OAM_AFFINE_DOUBLE);
        SpriteCB_FloatingMetal(sprite);
    }
}
