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

// The stands in the CAVE OF ORIGIN. Facing down = empty; left, right, up = POWER, SPACE and TIME float over them
const u32 gObjectEventPic_StoneStandA[] = INCGFX_U32("graphics/object_events/pics/misc/registones/stone_stand_a.png", ".4bpp", "-mwidth 2 -mheight 4");
const u16 gObjectEventPal_StoneStandA[] = INCGFX_U16("graphics/object_events/palettes/registones/stone_stand_a.pal", ".gbapal");

static const struct SpriteFrameImage sPicTable_StoneStandA[] = {
    overworld_frame(gObjectEventPic_StoneStandA, 2, 4, 0),
    overworld_frame(gObjectEventPic_StoneStandA, 2, 4, 1),
    overworld_frame(gObjectEventPic_StoneStandA, 2, 4, 2),
    overworld_frame(gObjectEventPic_StoneStandA, 2, 4, 3),
};

const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_StoneStandA = {
    .tileTag = TAG_NONE,
    .paletteTag = OBJ_EVENT_PAL_TAG_STONE_STAND_A,
    .reflectionPaletteTag = OBJ_EVENT_PAL_TAG_NONE,
    .size = 256,
    .width = 16,
    .height = 32,
    .paletteSlot = PALSLOT_NPC_SPECIAL,
    .shadowSize = SHADOW_SIZE_M,
    .inanimate = FALSE,
    .tracks = TRACKS_NONE,
    .compressionMode = OBJECT_EVENT_COMPRESSION_NONE,
    .oam = &gObjectEventBaseOam_16x32,
    .subspriteTables = sOamTables_16x32,
    .anims = sAnimTable_GiantHand,
    .images = sPicTable_StoneStandA,
    .affineAnims = gDummySpriteAffineAnimTable,
};

// The other three stands: MIND, REALITY and, one day, SOUL
const u32 gObjectEventPic_StoneStandB[] = INCGFX_U32("graphics/object_events/pics/misc/registones/stone_stand_b.png", ".4bpp", "-mwidth 2 -mheight 4");
const u16 gObjectEventPal_StoneStandB[] = INCGFX_U16("graphics/object_events/palettes/registones/stone_stand_b.pal", ".gbapal");

static const struct SpriteFrameImage sPicTable_StoneStandB[] = {
    overworld_frame(gObjectEventPic_StoneStandB, 2, 4, 0),
    overworld_frame(gObjectEventPic_StoneStandB, 2, 4, 1),
    overworld_frame(gObjectEventPic_StoneStandB, 2, 4, 2),
    overworld_frame(gObjectEventPic_StoneStandB, 2, 4, 3),
};

const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_StoneStandB = {
    .tileTag = TAG_NONE,
    .paletteTag = OBJ_EVENT_PAL_TAG_STONE_STAND_B,
    .reflectionPaletteTag = OBJ_EVENT_PAL_TAG_NONE,
    .size = 256,
    .width = 16,
    .height = 32,
    .paletteSlot = PALSLOT_NPC_SPECIAL,
    .shadowSize = SHADOW_SIZE_M,
    .inanimate = FALSE,
    .tracks = TRACKS_NONE,
    .compressionMode = OBJECT_EVENT_COMPRESSION_NONE,
    .oam = &gObjectEventBaseOam_16x32,
    .subspriteTables = sOamTables_16x32,
    .anims = sAnimTable_GiantHand,
    .images = sPicTable_StoneStandB,
    .affineAnims = gDummySpriteAffineAnimTable,
};

// REGIMON before it wakes up. Left = five of its six eyes are lit, up = its chest too
const u32 gObjectEventPic_RegimonAsleep[] = INCGFX_U32("graphics/object_events/pics/misc/registones/regimon_asleep.png", ".4bpp", "-mwidth 4 -mheight 4");
const u16 gObjectEventPal_RegimonAsleep[] = INCGFX_U16("graphics/object_events/palettes/registones/regimon_asleep.pal", ".gbapal");

static const struct SpriteFrameImage sPicTable_RegimonAsleep[] = {
    overworld_frame(gObjectEventPic_RegimonAsleep, 4, 4, 0),
    overworld_frame(gObjectEventPic_RegimonAsleep, 4, 4, 1),
    overworld_frame(gObjectEventPic_RegimonAsleep, 4, 4, 2),
    overworld_frame(gObjectEventPic_RegimonAsleep, 4, 4, 3),
};

const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_RegimonAsleep = {
    .tileTag = TAG_NONE,
    .paletteTag = OBJ_EVENT_PAL_TAG_REGIMON_ASLEEP,
    .reflectionPaletteTag = OBJ_EVENT_PAL_TAG_NONE,
    .size = 512,
    .width = 32,
    .height = 32,
    .paletteSlot = PALSLOT_NPC_SPECIAL,
    .shadowSize = SHADOW_SIZE_M,
    .inanimate = FALSE,
    .tracks = TRACKS_NONE,
    .compressionMode = OBJECT_EVENT_COMPRESSION_NONE,
    .oam = &gObjectEventBaseOam_32x32,
    .subspriteTables = sOamTables_32x32,
    .anims = sAnimTable_GiantHand,
    .images = sPicTable_RegimonAsleep,
    .affineAnims = gDummySpriteAffineAnimTable,
};

// The four carved slabs on the way down
const u32 gObjectEventPic_CarvedSlab[] = INCGFX_U32("graphics/object_events/pics/misc/registones/carved_slab.png", ".4bpp", "-mwidth 4 -mheight 4");
const u16 gObjectEventPal_CarvedSlab[] = INCGFX_U16("graphics/object_events/palettes/registones/carved_slab.pal", ".gbapal");

static const struct SpriteFrameImage sPicTable_CarvedSlab[] = {
    overworld_frame(gObjectEventPic_CarvedSlab, 4, 4, 0),
    overworld_frame(gObjectEventPic_CarvedSlab, 4, 4, 1),
    overworld_frame(gObjectEventPic_CarvedSlab, 4, 4, 2),
    overworld_frame(gObjectEventPic_CarvedSlab, 4, 4, 3),
};

const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_CarvedSlab = {
    .tileTag = TAG_NONE,
    .paletteTag = OBJ_EVENT_PAL_TAG_CARVED_SLAB,
    .reflectionPaletteTag = OBJ_EVENT_PAL_TAG_NONE,
    .size = 512,
    .width = 32,
    .height = 32,
    .paletteSlot = PALSLOT_NPC_SPECIAL,
    .shadowSize = SHADOW_SIZE_M,
    .inanimate = FALSE,
    .tracks = TRACKS_NONE,
    .compressionMode = OBJECT_EVENT_COMPRESSION_NONE,
    .oam = &gObjectEventBaseOam_32x32,
    .subspriteTables = sOamTables_32x32,
    .anims = sAnimTable_GiantHand,
    .images = sPicTable_CarvedSlab,
    .affineAnims = gDummySpriteAffineAnimTable,
};

// The old picture of RAYQUAZA: down = tail, up = the middle, left = the head
const u32 gObjectEventPic_SerpentSlab[] = INCGFX_U32("graphics/object_events/pics/misc/registones/serpent_slab.png", ".4bpp", "-mwidth 4 -mheight 4");

static const struct SpriteFrameImage sPicTable_SerpentSlab[] = {
    overworld_frame(gObjectEventPic_SerpentSlab, 4, 4, 0),
    overworld_frame(gObjectEventPic_SerpentSlab, 4, 4, 1),
    overworld_frame(gObjectEventPic_SerpentSlab, 4, 4, 2),
    overworld_frame(gObjectEventPic_SerpentSlab, 4, 4, 3),
};

const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_SerpentSlab = {
    .tileTag = TAG_NONE,
    .paletteTag = OBJ_EVENT_PAL_TAG_CARVED_SLAB,
    .reflectionPaletteTag = OBJ_EVENT_PAL_TAG_NONE,
    .size = 512,
    .width = 32,
    .height = 32,
    .paletteSlot = PALSLOT_NPC_SPECIAL,
    .shadowSize = SHADOW_SIZE_M,
    .inanimate = FALSE,
    .tracks = TRACKS_NONE,
    .compressionMode = OBJECT_EVENT_COMPRESSION_NONE,
    .oam = &gObjectEventBaseOam_32x32,
    .subspriteTables = sOamTables_32x32,
    .anims = sAnimTable_GiantHand,
    .images = sPicTable_SerpentSlab,
    .affineAnims = gDummySpriteAffineAnimTable,
};

// The stone door in front of VICTORY ROAD. A: down = dark, left, right, up = one, two, three stones lit. B: down = four, left = five, right, up = sinking
const u16 gObjectEventPal_SixDotDoor[] = INCGFX_U16("graphics/object_events/palettes/registones/six_dot_door.pal", ".gbapal");
const u32 gObjectEventPic_SixDotDoorA[] = INCGFX_U32("graphics/object_events/pics/misc/registones/six_dot_door_a.png", ".4bpp", "-mwidth 4 -mheight 4");

static const struct SpriteFrameImage sPicTable_SixDotDoorA[] = {
    overworld_frame(gObjectEventPic_SixDotDoorA, 4, 4, 0),
    overworld_frame(gObjectEventPic_SixDotDoorA, 4, 4, 1),
    overworld_frame(gObjectEventPic_SixDotDoorA, 4, 4, 2),
    overworld_frame(gObjectEventPic_SixDotDoorA, 4, 4, 3),
};

const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_SixDotDoorA = {
    .tileTag = TAG_NONE,
    .paletteTag = OBJ_EVENT_PAL_TAG_SIX_DOT_DOOR,
    .reflectionPaletteTag = OBJ_EVENT_PAL_TAG_NONE,
    .size = 512,
    .width = 32,
    .height = 32,
    .paletteSlot = PALSLOT_NPC_SPECIAL,
    .shadowSize = SHADOW_SIZE_NONE,
    .inanimate = TRUE,
    .tracks = TRACKS_NONE,
    .compressionMode = OBJECT_EVENT_COMPRESSION_NONE,
    .oam = &gObjectEventBaseOam_32x32,
    .subspriteTables = sOamTables_32x32,
    .anims = sAnimTable_GiantHand,
    .images = sPicTable_SixDotDoorA,
    .affineAnims = gDummySpriteAffineAnimTable,
};
const u32 gObjectEventPic_SixDotDoorB[] = INCGFX_U32("graphics/object_events/pics/misc/registones/six_dot_door_b.png", ".4bpp", "-mwidth 4 -mheight 4");

static const struct SpriteFrameImage sPicTable_SixDotDoorB[] = {
    overworld_frame(gObjectEventPic_SixDotDoorB, 4, 4, 0),
    overworld_frame(gObjectEventPic_SixDotDoorB, 4, 4, 1),
    overworld_frame(gObjectEventPic_SixDotDoorB, 4, 4, 2),
    overworld_frame(gObjectEventPic_SixDotDoorB, 4, 4, 3),
};

const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_SixDotDoorB = {
    .tileTag = TAG_NONE,
    .paletteTag = OBJ_EVENT_PAL_TAG_SIX_DOT_DOOR,
    .reflectionPaletteTag = OBJ_EVENT_PAL_TAG_NONE,
    .size = 512,
    .width = 32,
    .height = 32,
    .paletteSlot = PALSLOT_NPC_SPECIAL,
    .shadowSize = SHADOW_SIZE_NONE,
    .inanimate = TRUE,
    .tracks = TRACKS_NONE,
    .compressionMode = OBJECT_EVENT_COMPRESSION_NONE,
    .oam = &gObjectEventBaseOam_32x32,
    .subspriteTables = sOamTables_32x32,
    .anims = sAnimTable_GiantHand,
    .images = sPicTable_SixDotDoorB,
    .affineAnims = gDummySpriteAffineAnimTable,
};

// VICTOR's iron men, as tall as a house. Down, left and right = where the head is looking; up = from behind
const u32 gObjectEventPic_SentinelBig[] = INCGFX_U32("graphics/object_events/pics/misc/registones/sentinel.png", ".4bpp", "-mwidth 8 -mheight 8");
const u16 gObjectEventPal_SentinelBig[] = INCGFX_U16("graphics/object_events/palettes/registones/sentinel.pal", ".gbapal");

static const struct SpriteFrameImage sPicTable_SentinelBig[] = {
    overworld_frame(gObjectEventPic_SentinelBig, 8, 8, 0),
    overworld_frame(gObjectEventPic_SentinelBig, 8, 8, 1),
    overworld_frame(gObjectEventPic_SentinelBig, 8, 8, 2),
    overworld_frame(gObjectEventPic_SentinelBig, 8, 8, 3),
};

const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_SentinelBig = {
    .tileTag = TAG_NONE,
    .paletteTag = OBJ_EVENT_PAL_TAG_SENTINEL_BIG,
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
    .images = sPicTable_SentinelBig,
    .affineAnims = gDummySpriteAffineAnimTable,
};

// What VICTOR leaves on the ground where he has taken somebody
const u32 gObjectEventPic_GreenMark[] = INCGFX_U32("graphics/object_events/pics/misc/registones/green_mark.png", ".4bpp", "-mwidth 2 -mheight 2");
const u16 gObjectEventPal_GreenMark[] = INCGFX_U16("graphics/object_events/palettes/registones/green_mark.pal", ".gbapal");

static const struct SpriteFrameImage sPicTable_GreenMark[] = {
    overworld_frame(gObjectEventPic_GreenMark, 2, 2, 0),
};

const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_GreenMark = {
    .tileTag = TAG_NONE,
    .paletteTag = OBJ_EVENT_PAL_TAG_GREEN_MARK,
    .reflectionPaletteTag = OBJ_EVENT_PAL_TAG_NONE,
    .size = 128,
    .width = 16,
    .height = 16,
    .paletteSlot = PALSLOT_NPC_SPECIAL,
    .shadowSize = SHADOW_SIZE_NONE,
    .inanimate = TRUE,
    .tracks = TRACKS_NONE,
    .compressionMode = OBJECT_EVENT_COMPRESSION_NONE,
    .oam = &gObjectEventBaseOam_16x16,
    .subspriteTables = sOamTables_16x16,
    .anims = sAnimTable_Inanimate,
    .images = sPicTable_GreenMark,
    .affineAnims = gDummySpriteAffineAnimTable,
};

// ...and one that MAGNUS has finished with
const u32 gObjectEventPic_SentinelFolded[] = INCGFX_U32("graphics/object_events/pics/misc/registones/sentinel_folded.png", ".4bpp", "-mwidth 8 -mheight 8");

static const struct SpriteFrameImage sPicTable_SentinelFolded[] = {
    overworld_frame(gObjectEventPic_SentinelFolded, 8, 8, 0),
    overworld_frame(gObjectEventPic_SentinelFolded, 8, 8, 0),
    overworld_frame(gObjectEventPic_SentinelFolded, 8, 8, 0),
    overworld_frame(gObjectEventPic_SentinelFolded, 8, 8, 0),
};

const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_SentinelFolded = {
    .tileTag = TAG_NONE,
    .paletteTag = OBJ_EVENT_PAL_TAG_SENTINEL_BIG,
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
    .images = sPicTable_SentinelFolded,
    .affineAnims = gDummySpriteAffineAnimTable,
};

const u32 gObjectEventPic_SupperTable[] = INCGFX_U32("graphics/object_events/pics/misc/registones/supper_table.png", ".4bpp", "-mwidth 8 -mheight 8");
const u16 gObjectEventPal_SupperTable[] = INCGFX_U16("graphics/object_events/palettes/registones/supper_table.pal", ".gbapal");
static const struct SpriteFrameImage sPicTable_SupperTable[] = {
    overworld_frame(gObjectEventPic_SupperTable, 8, 8, 0),
    overworld_frame(gObjectEventPic_SupperTable, 8, 8, 0),
    overworld_frame(gObjectEventPic_SupperTable, 8, 8, 0),
    overworld_frame(gObjectEventPic_SupperTable, 8, 8, 0),
    overworld_frame(gObjectEventPic_SupperTable, 8, 8, 0),
    overworld_frame(gObjectEventPic_SupperTable, 8, 8, 0),
    overworld_frame(gObjectEventPic_SupperTable, 8, 8, 0),
    overworld_frame(gObjectEventPic_SupperTable, 8, 8, 0),
    overworld_frame(gObjectEventPic_SupperTable, 8, 8, 0),
};

const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_SupperTable = {
    .tileTag = TAG_NONE,
    .paletteTag = OBJ_EVENT_PAL_TAG_SUPPER_TABLE,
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
    .images = sPicTable_SupperTable,
    .affineAnims = gDummySpriteAffineAnimTable,
};
