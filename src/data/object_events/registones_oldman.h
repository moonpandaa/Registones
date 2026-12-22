// Registones: the old man in sunglasses from "Old Man in Peril". Drawn by scripts/missions/oldman/oldman.py
const u16 gObjectEventPal_ManInPeril[] = INCGFX_U16("graphics/object_events/palettes/registones/old_man.pal", ".gbapal");
const u32 gObjectEventPic_ManInPeril[] = INCGFX_U32("graphics/object_events/pics/people/registones/old_man.png", ".4bpp", "-mwidth 2 -mheight 4");

static const struct SpriteFrameImage sPicTable_ManInPeril[] = {
    overworld_ascending_frames(gObjectEventPic_ManInPeril, 2, 4),
};

const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_ManInPeril = {
    .tileTag = TAG_NONE,
    .paletteTag = OBJ_EVENT_PAL_TAG_MAN_IN_PERIL,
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
    .images = sPicTable_ManInPeril,
    .affineAnims = gDummySpriteAffineAnimTable,
};
const u32 gObjectEventPic_ManInPerilHead[] = INCGFX_U32("graphics/object_events/pics/people/registones/old_man_head.png", ".4bpp", "-mwidth 2 -mheight 4");

static const struct SpriteFrameImage sPicTable_ManInPerilHead[] = {
    overworld_ascending_frames(gObjectEventPic_ManInPerilHead, 2, 4),
};

const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_ManInPerilHead = {
    .tileTag = TAG_NONE,
    .paletteTag = OBJ_EVENT_PAL_TAG_MAN_IN_PERIL,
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
    .images = sPicTable_ManInPerilHead,
    .affineAnims = gDummySpriteAffineAnimTable,
};
