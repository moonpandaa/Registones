// Registones: PIET from "Delivery Run". Drawn by scripts/missions/run/piet.py
const u16 gObjectEventPal_Piet[] = INCGFX_U16("graphics/object_events/palettes/registones/piet.pal", ".gbapal");
const u32 gObjectEventPic_Piet[] = INCGFX_U32("graphics/object_events/pics/people/registones/piet.png", ".4bpp", "-mwidth 2 -mheight 4");

static const struct SpriteFrameImage sPicTable_Piet[] = {
    overworld_ascending_frames(gObjectEventPic_Piet, 2, 4),
};

const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_Piet = {
    .tileTag = TAG_NONE,
    .paletteTag = OBJ_EVENT_PAL_TAG_PIET,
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
    .images = sPicTable_Piet,
    .affineAnims = gDummySpriteAffineAnimTable,
};
