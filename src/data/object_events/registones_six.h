// Registones: things from QUEEN CITY after the sixth badge. Drawn by scripts/missions/six/things.py
const u32 gObjectEventPic_StormDrain[] = INCGFX_U32("graphics/object_events/pics/people/registones/storm_drain.png", ".4bpp", "-mwidth 4 -mheight 4");
const u16 gObjectEventPal_StormDrain[] = INCGFX_U16("graphics/object_events/palettes/registones/storm_drain.pal", ".gbapal");
const u32 gObjectEventPic_SandHeap[] = INCGFX_U32("graphics/object_events/pics/people/registones/sand_heap.png", ".4bpp", "-mwidth 4 -mheight 4");
const u16 gObjectEventPal_SandHeap[] = INCGFX_U16("graphics/object_events/palettes/registones/sand_heap.pal", ".gbapal");
const u32 gObjectEventPic_PeterNet[] = INCGFX_U32("graphics/object_events/pics/people/registones/peter_net.png", ".4bpp", "-mwidth 4 -mheight 4");
const u16 gObjectEventPal_PeterNet[] = INCGFX_U16("graphics/object_events/palettes/registones/peter_net.pal", ".gbapal");
const u32 gObjectEventPic_LastDrop[] = INCGFX_U32("graphics/object_events/pics/people/registones/last_drop.png", ".4bpp", "-mwidth 2 -mheight 2");
const u16 gObjectEventPal_LastDrop[] = INCGFX_U16("graphics/object_events/palettes/registones/last_drop.pal", ".gbapal");

static const union AnimCmd sAnim_SixProp[] =
{
    ANIMCMD_FRAME(0, 24),
    ANIMCMD_FRAME(1, 24),
    ANIMCMD_JUMP(0),
};

// a prop may be told to walk (the last drop does), so every direction has an entry
static const union AnimCmd *const sAnimTable_SixProp[ANIM_RUN_SOUTH] =
{
    [0 ... ANIM_RUN_SOUTH - 1] = sAnim_SixProp,
};

static const struct SpriteFrameImage sPicTable_StormDrainGoo[] = {
    overworld_frame(gObjectEventPic_StormDrain, 4, 4, 0),
    overworld_frame(gObjectEventPic_StormDrain, 4, 4, 1),
};

const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_StormDrainGoo = {
    .tileTag = TAG_NONE,
    .paletteTag = OBJ_EVENT_PAL_TAG_STORM_DRAIN,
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
    .anims = sAnimTable_SixProp,
    .images = sPicTable_StormDrainGoo,
    .affineAnims = gDummySpriteAffineAnimTable,
};

static const struct SpriteFrameImage sPicTable_StormDrain[] = {
    overworld_frame(gObjectEventPic_StormDrain, 4, 4, 2),
    overworld_frame(gObjectEventPic_StormDrain, 4, 4, 2),
};

const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_StormDrain = {
    .tileTag = TAG_NONE,
    .paletteTag = OBJ_EVENT_PAL_TAG_STORM_DRAIN,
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
    .anims = sAnimTable_SixProp,
    .images = sPicTable_StormDrain,
    .affineAnims = gDummySpriteAffineAnimTable,
};

static const struct SpriteFrameImage sPicTable_SandHeap[] = {
    overworld_frame(gObjectEventPic_SandHeap, 4, 4, 0),
    overworld_frame(gObjectEventPic_SandHeap, 4, 4, 1),
};

const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_SandHeap = {
    .tileTag = TAG_NONE,
    .paletteTag = OBJ_EVENT_PAL_TAG_SAND_HEAP,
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
    .anims = sAnimTable_SixProp,
    .images = sPicTable_SandHeap,
    .affineAnims = gDummySpriteAffineAnimTable,
};

static const struct SpriteFrameImage sPicTable_PeterNet[] = {
    overworld_frame(gObjectEventPic_PeterNet, 4, 4, 0),
    overworld_frame(gObjectEventPic_PeterNet, 4, 4, 1),
};

const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_PeterNet = {
    .tileTag = TAG_NONE,
    .paletteTag = OBJ_EVENT_PAL_TAG_PETER_NET,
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
    .anims = sAnimTable_SixProp,
    .images = sPicTable_PeterNet,
    .affineAnims = gDummySpriteAffineAnimTable,
};

static const struct SpriteFrameImage sPicTable_LastDrop[] = {
    overworld_frame(gObjectEventPic_LastDrop, 2, 2, 0),
    overworld_frame(gObjectEventPic_LastDrop, 2, 2, 1),
};

const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_LastDrop = {
    .tileTag = TAG_NONE,
    .paletteTag = OBJ_EVENT_PAL_TAG_LAST_DROP,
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
    .anims = sAnimTable_SixProp,
    .images = sPicTable_LastDrop,
    .affineAnims = gDummySpriteAffineAnimTable,
};
