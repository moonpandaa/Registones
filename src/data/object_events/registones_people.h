// Registones: the people of Titan. Their pictures are drawn as text and written by a script, all in the standard order:
// down, up, left, then two walking frames for each


const u32 gObjectEventPic_Scarlet[] = INCGFX_U32("graphics/object_events/pics/people/registones/scarlet.png", ".4bpp", "-mwidth 2 -mheight 4");
const u16 gObjectEventPal_Scarlet[] = INCGFX_U16("graphics/object_events/palettes/registones/scarlet.pal", ".gbapal");

const u32 gObjectEventPic_Husband[] = INCGFX_U32("graphics/object_events/pics/people/registones/husband.png", ".4bpp", "-mwidth 2 -mheight 4");
const u16 gObjectEventPal_Husband[] = INCGFX_U16("graphics/object_events/palettes/registones/husband.pal", ".gbapal");

const u32 gObjectEventPic_Tommy[] = INCGFX_U32("graphics/object_events/pics/people/registones/tommy.png", ".4bpp", "-mwidth 2 -mheight 2");
const u16 gObjectEventPal_Tommy[] = INCGFX_U16("graphics/object_events/palettes/registones/tommy.pal", ".gbapal");

const u32 gObjectEventPic_Billy[] = INCGFX_U32("graphics/object_events/pics/people/registones/billy.png", ".4bpp", "-mwidth 2 -mheight 2");
const u16 gObjectEventPal_Billy[] = INCGFX_U16("graphics/object_events/palettes/registones/billy.pal", ".gbapal");

static const struct SpriteFrameImage sPicTable_Scarlet[] = {
    overworld_ascending_frames(gObjectEventPic_Scarlet, 2, 4),
};

static const struct SpriteFrameImage sPicTable_Husband[] = {
    overworld_ascending_frames(gObjectEventPic_Husband, 2, 4),
};

static const struct SpriteFrameImage sPicTable_Tommy[] = {
    overworld_ascending_frames(gObjectEventPic_Tommy, 2, 2),
};

static const struct SpriteFrameImage sPicTable_Billy[] = {
    overworld_ascending_frames(gObjectEventPic_Billy, 2, 2),
};

const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_Scarlet = {
    .tileTag = TAG_NONE,
    .paletteTag = OBJ_EVENT_PAL_TAG_SCARLET,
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
    .images = sPicTable_Scarlet,
    .affineAnims = gDummySpriteAffineAnimTable,
};

const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_Husband = {
    .tileTag = TAG_NONE,
    .paletteTag = OBJ_EVENT_PAL_TAG_HUSBAND,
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
    .images = sPicTable_Husband,
    .affineAnims = gDummySpriteAffineAnimTable,
};

const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_Tommy = {
    .tileTag = TAG_NONE,
    .paletteTag = OBJ_EVENT_PAL_TAG_TOMMY,
    .reflectionPaletteTag = OBJ_EVENT_PAL_TAG_NONE,
    .size = 128,
    .width = 16,
    .height = 16,
    .paletteSlot = PALSLOT_NPC_SPECIAL,
    .shadowSize = SHADOW_SIZE_S,
    .inanimate = FALSE,
    .tracks = TRACKS_FOOT,
    .compressionMode = OBJECT_EVENT_COMPRESSION_NONE,
    .oam = &gObjectEventBaseOam_16x16,
    .subspriteTables = sOamTables_16x16,
    .anims = sAnimTable_Standard,
    .images = sPicTable_Tommy,
    .affineAnims = gDummySpriteAffineAnimTable,
};

const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_Billy = {
    .tileTag = TAG_NONE,
    .paletteTag = OBJ_EVENT_PAL_TAG_BILLY,
    .reflectionPaletteTag = OBJ_EVENT_PAL_TAG_NONE,
    .size = 128,
    .width = 16,
    .height = 16,
    .paletteSlot = PALSLOT_NPC_SPECIAL,
    .shadowSize = SHADOW_SIZE_S,
    .inanimate = FALSE,
    .tracks = TRACKS_FOOT,
    .compressionMode = OBJECT_EVENT_COMPRESSION_NONE,
    .oam = &gObjectEventBaseOam_16x16,
    .subspriteTables = sOamTables_16x16,
    .anims = sAnimTable_Standard,
    .images = sPicTable_Billy,
    .affineAnims = gDummySpriteAffineAnimTable,
};
