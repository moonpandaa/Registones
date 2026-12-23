// Registones: the ELITE FOUR, the CHAMPION, and what stands in their rooms. Drawn by scripts/art/league

const u32 gObjectEventPic_Cain[] = INCGFX_U32("graphics/object_events/pics/people/registones/cain.png", ".4bpp", "-mwidth 4 -mheight 4");
const u16 gObjectEventPal_Cain[] = INCGFX_U16("graphics/object_events/palettes/registones/cain.pal", ".gbapal");
const u32 gObjectEventPic_Hela[] = INCGFX_U32("graphics/object_events/pics/people/registones/hela.png", ".4bpp", "-mwidth 2 -mheight 4");
const u16 gObjectEventPal_Hela[] = INCGFX_U16("graphics/object_events/palettes/registones/hela.pal", ".gbapal");
const u32 gObjectEventPic_Armageddon[] = INCGFX_U32("graphics/object_events/pics/people/registones/armageddon.png", ".4bpp", "-mwidth 4 -mheight 4");
const u16 gObjectEventPal_Armageddon[] = INCGFX_U16("graphics/object_events/palettes/registones/armageddon.pal", ".gbapal");
const u32 gObjectEventPic_Rotron[] = INCGFX_U32("graphics/object_events/pics/people/registones/rotron.png", ".4bpp", "-mwidth 2 -mheight 4");
const u16 gObjectEventPal_Rotron[] = INCGFX_U16("graphics/object_events/palettes/registones/rotron.pal", ".gbapal");
const u32 gObjectEventPic_Nathaniel[] = INCGFX_U32("graphics/object_events/pics/people/registones/nathaniel.png", ".4bpp", "-mwidth 2 -mheight 4");
const u32 gObjectEventPic_Conqueror[] = INCGFX_U32("graphics/object_events/pics/people/registones/conqueror.png", ".4bpp", "-mwidth 2 -mheight 4");
const u16 gObjectEventPal_Conqueror[] = INCGFX_U16("graphics/object_events/palettes/registones/conqueror.pal", ".gbapal");
const u16 gObjectEventPal_Nathaniel[] = INCGFX_U16("graphics/object_events/palettes/registones/nathaniel.pal", ".gbapal");
const u32 gObjectEventPic_NathanielSeated[] = INCGFX_U32("graphics/object_events/pics/people/registones/nathaniel_seated.png", ".4bpp", "-mwidth 4 -mheight 4");
const u32 gObjectEventPic_ConquerorSeated[] = INCGFX_U32("graphics/object_events/pics/people/registones/conqueror_seated.png", ".4bpp", "-mwidth 4 -mheight 4");
const u16 gObjectEventPal_ConquerorSeated[] = INCGFX_U16("graphics/object_events/palettes/registones/conqueror_seated.pal", ".gbapal");
const u32 gObjectEventPic_TimeChair[] = INCGFX_U32("graphics/object_events/pics/people/registones/time_chair.png", ".4bpp", "-mwidth 4 -mheight 4");
const u32 gObjectEventPic_CainHole[] = INCGFX_U32("graphics/object_events/pics/people/registones/cain_hole.png", ".4bpp", "-mwidth 4 -mheight 4");
const u16 gObjectEventPal_CainHole[] = INCGFX_U16("graphics/object_events/palettes/registones/cain_hole.pal", ".gbapal");
const u32 gObjectEventPic_TimeDoor[] = INCGFX_U32("graphics/object_events/pics/people/registones/time_door.png", ".4bpp", "-mwidth 4 -mheight 4");
const u16 gObjectEventPal_TimeDoor[] = INCGFX_U16("graphics/object_events/palettes/registones/time_door.pal", ".gbapal");

static const struct SpriteFrameImage sPicTable_Cain[] = {
    overworld_ascending_frames(gObjectEventPic_Cain, 4, 4),
};

static const struct SpriteFrameImage sPicTable_Hela[] = {
    overworld_ascending_frames(gObjectEventPic_Hela, 2, 4),
};

static const struct SpriteFrameImage sPicTable_Armageddon[] = {
    overworld_ascending_frames(gObjectEventPic_Armageddon, 4, 4),
};

static const struct SpriteFrameImage sPicTable_Rotron[] = {
    overworld_ascending_frames(gObjectEventPic_Rotron, 2, 4),
};

static const struct SpriteFrameImage sPicTable_Nathaniel[] = {
    overworld_ascending_frames(gObjectEventPic_Nathaniel, 2, 4),
};

static const struct SpriteFrameImage sPicTable_Conqueror[] = {
    overworld_ascending_frames(gObjectEventPic_Conqueror, 2, 4),
};

static const struct SpriteFrameImage sPicTable_NathanielSeated[] = {
    overworld_frame(gObjectEventPic_NathanielSeated, 4, 4, 0),
};

static const struct SpriteFrameImage sPicTable_ConquerorSeated[] = {
    overworld_frame(gObjectEventPic_ConquerorSeated, 4, 4, 0),
};

static const struct SpriteFrameImage sPicTable_TimeChair[] = {
    overworld_frame(gObjectEventPic_TimeChair, 4, 4, 0),
};

static const struct SpriteFrameImage sPicTable_CainHole[] = {
    overworld_frame(gObjectEventPic_CainHole, 4, 4, 0),
};

static const struct SpriteFrameImage sPicTable_TimeDoor[] = {
    overworld_frame(gObjectEventPic_TimeDoor, 4, 4, 0),
    overworld_frame(gObjectEventPic_TimeDoor, 4, 4, 1),
    overworld_frame(gObjectEventPic_TimeDoor, 4, 4, 2),
    overworld_frame(gObjectEventPic_TimeDoor, 4, 4, 3),
};

const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_Cain = {
    .tileTag = TAG_NONE,
    .paletteTag = OBJ_EVENT_PAL_TAG_CAIN,
    .reflectionPaletteTag = OBJ_EVENT_PAL_TAG_NONE,
    .size = 512,
    .width = 32,
    .height = 32,
    .paletteSlot = PALSLOT_NPC_SPECIAL,
    .shadowSize = SHADOW_SIZE_L,
    .inanimate = FALSE,
    .tracks = TRACKS_FOOT,
    .compressionMode = OBJECT_EVENT_COMPRESSION_NONE,
    .oam = &gObjectEventBaseOam_32x32,
    .subspriteTables = sOamTables_32x32,
    .anims = sAnimTable_Standard,
    .images = sPicTable_Cain,
    .affineAnims = gDummySpriteAffineAnimTable,
};

const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_Hela = {
    .tileTag = TAG_NONE,
    .paletteTag = OBJ_EVENT_PAL_TAG_HELA,
    .reflectionPaletteTag = OBJ_EVENT_PAL_TAG_NONE,
    .size = 256,
    .width = 16,
    .height = 32,
    .paletteSlot = PALSLOT_NPC_SPECIAL,
    .shadowSize = SHADOW_SIZE_M,
    .inanimate = FALSE,
    .tracks = TRACKS_FOOT,
    .compressionMode = OBJECT_EVENT_COMPRESSION_NONE,
    .oam = &gObjectEventBaseOam_16x32,
    .subspriteTables = sOamTables_16x32,
    .anims = sAnimTable_Standard,
    .images = sPicTable_Hela,
    .affineAnims = gDummySpriteAffineAnimTable,
};

const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_Armageddon = {
    .tileTag = TAG_NONE,
    .paletteTag = OBJ_EVENT_PAL_TAG_ARMAGEDDON,
    .reflectionPaletteTag = OBJ_EVENT_PAL_TAG_NONE,
    .size = 512,
    .width = 32,
    .height = 32,
    .paletteSlot = PALSLOT_NPC_SPECIAL,
    .shadowSize = SHADOW_SIZE_L,
    .inanimate = FALSE,
    .tracks = TRACKS_FOOT,
    .compressionMode = OBJECT_EVENT_COMPRESSION_NONE,
    .oam = &gObjectEventBaseOam_32x32,
    .subspriteTables = sOamTables_32x32,
    .anims = sAnimTable_Standard,
    .images = sPicTable_Armageddon,
    .affineAnims = gDummySpriteAffineAnimTable,
};

const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_Rotron = {
    .tileTag = TAG_NONE,
    .paletteTag = OBJ_EVENT_PAL_TAG_ROTRON,
    .reflectionPaletteTag = OBJ_EVENT_PAL_TAG_NONE,
    .size = 256,
    .width = 16,
    .height = 32,
    .paletteSlot = PALSLOT_NPC_SPECIAL,
    .shadowSize = SHADOW_SIZE_M,
    .inanimate = FALSE,
    .tracks = TRACKS_FOOT,
    .compressionMode = OBJECT_EVENT_COMPRESSION_NONE,
    .oam = &gObjectEventBaseOam_16x32,
    .subspriteTables = sOamTables_16x32,
    .anims = sAnimTable_Standard,
    .images = sPicTable_Rotron,
    .affineAnims = gDummySpriteAffineAnimTable,
};

const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_Nathaniel = {
    .tileTag = TAG_NONE,
    .paletteTag = OBJ_EVENT_PAL_TAG_NATHANIEL,
    .reflectionPaletteTag = OBJ_EVENT_PAL_TAG_NONE,
    .size = 256,
    .width = 16,
    .height = 32,
    .paletteSlot = PALSLOT_NPC_SPECIAL,
    .shadowSize = SHADOW_SIZE_M,
    .inanimate = FALSE,
    .tracks = TRACKS_FOOT,
    .compressionMode = OBJECT_EVENT_COMPRESSION_NONE,
    .oam = &gObjectEventBaseOam_16x32,
    .subspriteTables = sOamTables_16x32,
    .anims = sAnimTable_Standard,
    .images = sPicTable_Nathaniel,
    .affineAnims = gDummySpriteAffineAnimTable,
};

const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_Conqueror = {
    .tileTag = TAG_NONE,
    .paletteTag = OBJ_EVENT_PAL_TAG_CONQUEROR,
    .reflectionPaletteTag = OBJ_EVENT_PAL_TAG_NONE,
    .size = 256,
    .width = 16,
    .height = 32,
    .paletteSlot = PALSLOT_NPC_SPECIAL,
    .shadowSize = SHADOW_SIZE_M,
    .inanimate = FALSE,
    .tracks = TRACKS_FOOT,
    .compressionMode = OBJECT_EVENT_COMPRESSION_NONE,
    .oam = &gObjectEventBaseOam_16x32,
    .subspriteTables = sOamTables_16x32,
    .anims = sAnimTable_Standard,
    .images = sPicTable_Conqueror,
    .affineAnims = gDummySpriteAffineAnimTable,
};

const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_NathanielSeated = {
    .tileTag = TAG_NONE,
    .paletteTag = OBJ_EVENT_PAL_TAG_NATHANIEL,
    .reflectionPaletteTag = OBJ_EVENT_PAL_TAG_NONE,
    .size = 512,
    .width = 32,
    .height = 32,
    .paletteSlot = PALSLOT_NPC_SPECIAL,
    .shadowSize = SHADOW_SIZE_L,
    .inanimate = TRUE,
    .tracks = TRACKS_NONE,
    .compressionMode = OBJECT_EVENT_COMPRESSION_NONE,
    .oam = &gObjectEventBaseOam_32x32,
    .subspriteTables = sOamTables_32x32,
    .anims = sAnimTable_Inanimate,
    .images = sPicTable_NathanielSeated,
    .affineAnims = gDummySpriteAffineAnimTable,
};

const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_ConquerorSeated = {
    .tileTag = TAG_NONE,
    .paletteTag = OBJ_EVENT_PAL_TAG_CONQUEROR_SEATED,
    .reflectionPaletteTag = OBJ_EVENT_PAL_TAG_NONE,
    .size = 512,
    .width = 32,
    .height = 32,
    .paletteSlot = PALSLOT_NPC_SPECIAL,
    .shadowSize = SHADOW_SIZE_L,
    .inanimate = TRUE,
    .tracks = TRACKS_NONE,
    .compressionMode = OBJECT_EVENT_COMPRESSION_NONE,
    .oam = &gObjectEventBaseOam_32x32,
    .subspriteTables = sOamTables_32x32,
    .anims = sAnimTable_Inanimate,
    .images = sPicTable_ConquerorSeated,
    .affineAnims = gDummySpriteAffineAnimTable,
};

const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_TimeChair = {
    .tileTag = TAG_NONE,
    .paletteTag = OBJ_EVENT_PAL_TAG_NATHANIEL,
    .reflectionPaletteTag = OBJ_EVENT_PAL_TAG_NONE,
    .size = 512,
    .width = 32,
    .height = 32,
    .paletteSlot = PALSLOT_NPC_SPECIAL,
    .shadowSize = SHADOW_SIZE_L,
    .inanimate = TRUE,
    .tracks = TRACKS_NONE,
    .compressionMode = OBJECT_EVENT_COMPRESSION_NONE,
    .oam = &gObjectEventBaseOam_32x32,
    .subspriteTables = sOamTables_32x32,
    .anims = sAnimTable_Inanimate,
    .images = sPicTable_TimeChair,
    .affineAnims = gDummySpriteAffineAnimTable,
};

const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_CainHole = {
    .tileTag = TAG_NONE,
    .paletteTag = OBJ_EVENT_PAL_TAG_CAIN_HOLE,
    .reflectionPaletteTag = OBJ_EVENT_PAL_TAG_NONE,
    .size = 512,
    .width = 32,
    .height = 32,
    .paletteSlot = PALSLOT_NPC_SPECIAL,
    .shadowSize = SHADOW_SIZE_L,
    .inanimate = TRUE,
    .tracks = TRACKS_NONE,
    .compressionMode = OBJECT_EVENT_COMPRESSION_NONE,
    .oam = &gObjectEventBaseOam_32x32,
    .subspriteTables = sOamTables_32x32,
    .anims = sAnimTable_Inanimate,
    .images = sPicTable_CainHole,
    .affineAnims = gDummySpriteAffineAnimTable,
};

const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_TimeDoor = {
    .tileTag = TAG_NONE,
    .paletteTag = OBJ_EVENT_PAL_TAG_TIME_DOOR,
    .reflectionPaletteTag = OBJ_EVENT_PAL_TAG_NONE,
    .size = 512,
    .width = 32,
    .height = 32,
    .paletteSlot = PALSLOT_NPC_SPECIAL,
    .shadowSize = SHADOW_SIZE_L,
    .inanimate = TRUE,
    .tracks = TRACKS_NONE,
    .compressionMode = OBJECT_EVENT_COMPRESSION_NONE,
    .oam = &gObjectEventBaseOam_32x32,
    .subspriteTables = sOamTables_32x32,
    .anims = sAnimTable_GiantHand,
    .images = sPicTable_TimeDoor,
    .affineAnims = gDummySpriteAffineAnimTable,
};
