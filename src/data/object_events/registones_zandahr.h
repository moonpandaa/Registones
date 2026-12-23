// Registones: the statue of you in ZANDAHR. Drawn by scripts/missions/zandahr/things.py
const u32 gObjectEventPic_HeroStatue[] = INCGFX_U32("graphics/object_events/pics/people/registones/hero_statue.png", ".4bpp", "-mwidth 8 -mheight 8");
const u16 gObjectEventPal_HeroStatue[] = INCGFX_U16("graphics/object_events/palettes/registones/hero_statue.pal", ".gbapal");

static const struct SpriteFrameImage sPicTable_StatueSheet[] = {
    overworld_frame(gObjectEventPic_HeroStatue, 8, 8, 0),
};

const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_StatueSheet = {
    .tileTag = TAG_NONE,
    .paletteTag = OBJ_EVENT_PAL_TAG_HERO_STATUE,
    .reflectionPaletteTag = OBJ_EVENT_PAL_TAG_NONE,
    .size = 2048,
    .width = 64,
    .height = 64,
    .paletteSlot = PALSLOT_NPC_SPECIAL,
    .shadowSize = SHADOW_SIZE_NONE,
    .inanimate = TRUE,
    .tracks = TRACKS_NONE,
    .compressionMode = OBJECT_EVENT_COMPRESSION_NONE,
    .oam = &gObjectEventBaseOam_64x64,
    .subspriteTables = sOamTables_64x64,
    .anims = sAnimTable_Inanimate,
    .images = sPicTable_StatueSheet,
    .affineAnims = gDummySpriteAffineAnimTable,
};

static const struct SpriteFrameImage sPicTable_StatueSlipBoy[] = {
    overworld_frame(gObjectEventPic_HeroStatue, 8, 8, 1),
};

const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_StatueSlipBoy = {
    .tileTag = TAG_NONE,
    .paletteTag = OBJ_EVENT_PAL_TAG_HERO_STATUE,
    .reflectionPaletteTag = OBJ_EVENT_PAL_TAG_NONE,
    .size = 2048,
    .width = 64,
    .height = 64,
    .paletteSlot = PALSLOT_NPC_SPECIAL,
    .shadowSize = SHADOW_SIZE_NONE,
    .inanimate = TRUE,
    .tracks = TRACKS_NONE,
    .compressionMode = OBJECT_EVENT_COMPRESSION_NONE,
    .oam = &gObjectEventBaseOam_64x64,
    .subspriteTables = sOamTables_64x64,
    .anims = sAnimTable_Inanimate,
    .images = sPicTable_StatueSlipBoy,
    .affineAnims = gDummySpriteAffineAnimTable,
};

static const struct SpriteFrameImage sPicTable_StatueBoy[] = {
    overworld_frame(gObjectEventPic_HeroStatue, 8, 8, 2),
};

const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_StatueBoy = {
    .tileTag = TAG_NONE,
    .paletteTag = OBJ_EVENT_PAL_TAG_HERO_STATUE,
    .reflectionPaletteTag = OBJ_EVENT_PAL_TAG_NONE,
    .size = 2048,
    .width = 64,
    .height = 64,
    .paletteSlot = PALSLOT_NPC_SPECIAL,
    .shadowSize = SHADOW_SIZE_NONE,
    .inanimate = TRUE,
    .tracks = TRACKS_NONE,
    .compressionMode = OBJECT_EVENT_COMPRESSION_NONE,
    .oam = &gObjectEventBaseOam_64x64,
    .subspriteTables = sOamTables_64x64,
    .anims = sAnimTable_Inanimate,
    .images = sPicTable_StatueBoy,
    .affineAnims = gDummySpriteAffineAnimTable,
};

static const struct SpriteFrameImage sPicTable_StatueSlipGirl[] = {
    overworld_frame(gObjectEventPic_HeroStatue, 8, 8, 3),
};

const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_StatueSlipGirl = {
    .tileTag = TAG_NONE,
    .paletteTag = OBJ_EVENT_PAL_TAG_HERO_STATUE,
    .reflectionPaletteTag = OBJ_EVENT_PAL_TAG_NONE,
    .size = 2048,
    .width = 64,
    .height = 64,
    .paletteSlot = PALSLOT_NPC_SPECIAL,
    .shadowSize = SHADOW_SIZE_NONE,
    .inanimate = TRUE,
    .tracks = TRACKS_NONE,
    .compressionMode = OBJECT_EVENT_COMPRESSION_NONE,
    .oam = &gObjectEventBaseOam_64x64,
    .subspriteTables = sOamTables_64x64,
    .anims = sAnimTable_Inanimate,
    .images = sPicTable_StatueSlipGirl,
    .affineAnims = gDummySpriteAffineAnimTable,
};

static const struct SpriteFrameImage sPicTable_StatueGirl[] = {
    overworld_frame(gObjectEventPic_HeroStatue, 8, 8, 4),
};

const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_StatueGirl = {
    .tileTag = TAG_NONE,
    .paletteTag = OBJ_EVENT_PAL_TAG_HERO_STATUE,
    .reflectionPaletteTag = OBJ_EVENT_PAL_TAG_NONE,
    .size = 2048,
    .width = 64,
    .height = 64,
    .paletteSlot = PALSLOT_NPC_SPECIAL,
    .shadowSize = SHADOW_SIZE_NONE,
    .inanimate = TRUE,
    .tracks = TRACKS_NONE,
    .compressionMode = OBJECT_EVENT_COMPRESSION_NONE,
    .oam = &gObjectEventBaseOam_64x64,
    .subspriteTables = sOamTables_64x64,
    .anims = sAnimTable_Inanimate,
    .images = sPicTable_StatueGirl,
    .affineAnims = gDummySpriteAffineAnimTable,
};
