// Registones: map-only Pokémon. Same six frames as the followers: down, up, left, two each
const u32 gObjectEventPic_GreyMachamp[] = INCGFX_U32("graphics/object_events/pics/pokemon/registones/grey_machamp.png", ".4bpp", "-mwidth 4 -mheight 4");
const u16 gObjectEventPal_GreyMachamp[] = INCGFX_U16("graphics/object_events/palettes/registones/grey_machamp.pal", ".gbapal");

static const struct SpriteFrameImage sPicTable_GreyMachamp[] = {
    overworld_ascending_frames(gObjectEventPic_GreyMachamp, 4, 4),
};

const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_GreyMachamp = {
    .tileTag = TAG_NONE,
    .paletteTag = OBJ_EVENT_PAL_TAG_GREY_MACHAMP,
    .reflectionPaletteTag = OBJ_EVENT_PAL_TAG_NONE,
    .size = 512,
    .width = 32,
    .height = 32,
    .paletteSlot = PALSLOT_NPC_SPECIAL,
    .shadowSize = SHADOW_SIZE_M,
    .inanimate = FALSE,
    .tracks = TRACKS_FOOT,
    .compressionMode = OBJECT_EVENT_COMPRESSION_NONE,
    .oam = &gObjectEventBaseOam_32x32,
    .subspriteTables = sOamTables_32x32,
    .anims = sAnimTable_Following,
    .images = sPicTable_GreyMachamp,
    .affineAnims = gDummySpriteAffineAnimTable,
};

// REGIREAL in its lake. Facing down = asleep, only the fingertips; left, right, up = coming out of the water
const u32 gObjectEventPic_GiantHand[] = INCGFX_U32("graphics/object_events/pics/misc/registones/giant_hand.png", ".4bpp", "-mwidth 8 -mheight 8");
const u16 gObjectEventPal_GiantHand[] = INCGFX_U16("graphics/object_events/palettes/registones/giant_hand.pal", ".gbapal");

static const struct SpriteFrameImage sPicTable_GiantHand[] = {
    overworld_frame(gObjectEventPic_GiantHand, 8, 8, 0),
    overworld_frame(gObjectEventPic_GiantHand, 8, 8, 1),
    overworld_frame(gObjectEventPic_GiantHand, 8, 8, 2),
    overworld_frame(gObjectEventPic_GiantHand, 8, 8, 3),
};

const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_GiantHand = {
    .tileTag = TAG_NONE,
    .paletteTag = OBJ_EVENT_PAL_TAG_GIANT_HAND,
    .reflectionPaletteTag = OBJ_EVENT_PAL_TAG_NONE,
    .size = 2048,
    .width = 64,
    .height = 64,
    .paletteSlot = PALSLOT_NPC_SPECIAL,
    .shadowSize = SHADOW_SIZE_M,
    .inanimate = FALSE,
    .tracks = TRACKS_NONE,
    .compressionMode = OBJECT_EVENT_COMPRESSION_NONE,
    .oam = &gObjectEventBaseOam_64x64,
    .subspriteTables = sOamTables_64x64,
    .anims = sAnimTable_GiantHand,
    .images = sPicTable_GiantHand,
    .affineAnims = gDummySpriteAffineAnimTable,
};

// What the REALITY STONE made out of IVORY
const u32 gObjectEventPic_IvoryPiece[] = INCGFX_U32("graphics/object_events/pics/misc/registones/ivory_piece.png", ".4bpp", "-mwidth 2 -mheight 2");
const u16 gObjectEventPal_IvoryPiece[] = INCGFX_U16("graphics/object_events/palettes/registones/ivory_piece.pal", ".gbapal");

static const struct SpriteFrameImage sPicTable_IvoryPiece[] = {
    overworld_frame(gObjectEventPic_IvoryPiece, 2, 2, 0),
};

const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_IvoryPiece = {
    .tileTag = TAG_NONE,
    .paletteTag = OBJ_EVENT_PAL_TAG_IVORY_PIECE,
    .reflectionPaletteTag = OBJ_EVENT_PAL_TAG_NONE,
    .size = 128,
    .width = 16,
    .height = 16,
    .paletteSlot = PALSLOT_NPC_SPECIAL,
    .shadowSize = SHADOW_SIZE_S,
    .inanimate = TRUE,
    .tracks = TRACKS_NONE,
    .compressionMode = OBJECT_EVENT_COMPRESSION_NONE,
    .oam = &gObjectEventBaseOam_16x16,
    .subspriteTables = sOamTables_16x16,
    .anims = sAnimTable_Inanimate,
    .images = sPicTable_IvoryPiece,
    .affineAnims = gDummySpriteAffineAnimTable,
};

// The spears that nail the hole in the sky open over EISEN CITY
const u32 gObjectEventPic_SkySpear[] = INCGFX_U32("graphics/object_events/pics/misc/registones/sky_spear.png", ".4bpp", "-mwidth 8 -mheight 8");
const u16 gObjectEventPal_SkySpear[] = INCGFX_U16("graphics/object_events/palettes/registones/sky_spear.pal", ".gbapal");

static const struct SpriteFrameImage sPicTable_SkySpear[] = {
    overworld_frame(gObjectEventPic_SkySpear, 8, 8, 0),
    overworld_frame(gObjectEventPic_SkySpear, 8, 8, 1),
};

const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_SkySpear = {
    .tileTag = TAG_NONE,
    .paletteTag = OBJ_EVENT_PAL_TAG_SKY_SPEAR,
    .reflectionPaletteTag = OBJ_EVENT_PAL_TAG_NONE,
    .size = 2048,
    .width = 64,
    .height = 64,
    .paletteSlot = PALSLOT_NPC_SPECIAL,
    .shadowSize = SHADOW_SIZE_M,
    .inanimate = FALSE,
    .tracks = TRACKS_NONE,
    .compressionMode = OBJECT_EVENT_COMPRESSION_NONE,
    .oam = &gObjectEventBaseOam_64x64,
    .subspriteTables = sOamTables_64x64,
    .anims = sAnimTable_SkySpear,
    .images = sPicTable_SkySpear,
    .affineAnims = gDummySpriteAffineAnimTable,
};

// Half of a spaceship. Facing down = nose first out of the sky; left, right, up = MAGNUS folding it smaller and smaller
const u32 gObjectEventPic_HalfShip[] = INCGFX_U32("graphics/object_events/pics/misc/registones/half_ship.png", ".4bpp", "-mwidth 8 -mheight 8");
const u16 gObjectEventPal_HalfShip[] = INCGFX_U16("graphics/object_events/palettes/registones/half_ship.pal", ".gbapal");

static const struct SpriteFrameImage sPicTable_HalfShip[] = {
    overworld_frame(gObjectEventPic_HalfShip, 8, 8, 0),
    overworld_frame(gObjectEventPic_HalfShip, 8, 8, 1),
    overworld_frame(gObjectEventPic_HalfShip, 8, 8, 2),
    overworld_frame(gObjectEventPic_HalfShip, 8, 8, 3),
};

const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_HalfShip = {
    .tileTag = TAG_NONE,
    .paletteTag = OBJ_EVENT_PAL_TAG_HALF_SHIP,
    .reflectionPaletteTag = OBJ_EVENT_PAL_TAG_NONE,
    .size = 2048,
    .width = 64,
    .height = 64,
    .paletteSlot = PALSLOT_NPC_SPECIAL,
    .shadowSize = SHADOW_SIZE_M,
    .inanimate = FALSE,
    .tracks = TRACKS_NONE,
    .compressionMode = OBJECT_EVENT_COMPRESSION_NONE,
    .oam = &gObjectEventBaseOam_64x64,
    .subspriteTables = sOamTables_64x64,
    .anims = sAnimTable_GiantHand,
    .images = sPicTable_HalfShip,
    .affineAnims = gDummySpriteAffineAnimTable,
};
