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
