// Registones: DR. RICHARDS's old crew, for "Dinner at Last". Drawn by scripts/missions/four/four.py
const u32 gObjectEventPic_Ben[] = INCGFX_U32("graphics/object_events/pics/people/registones/ben.png", ".4bpp", "-mwidth 4 -mheight 4");
const u16 gObjectEventPal_Ben[] = INCGFX_U16("graphics/object_events/palettes/registones/ben.pal", ".gbapal");
const u32 gObjectEventPic_Jonny[] = INCGFX_U32("graphics/object_events/pics/people/registones/jonny.png", ".4bpp", "-mwidth 2 -mheight 4");
const u16 gObjectEventPal_Jonny[] = INCGFX_U16("graphics/object_events/palettes/registones/jonny.pal", ".gbapal");
const u32 gObjectEventPic_JonnyFire[] = INCGFX_U32("graphics/object_events/pics/people/registones/jonny_fire.png", ".4bpp", "-mwidth 2 -mheight 4");
const u16 gObjectEventPal_JonnyFire[] = INCGFX_U16("graphics/object_events/palettes/registones/jonny_fire.pal", ".gbapal");
const u32 gObjectEventPic_Susan[] = INCGFX_U32("graphics/object_events/pics/people/registones/susan.png", ".4bpp", "-mwidth 2 -mheight 4");
const u16 gObjectEventPal_Susan[] = INCGFX_U16("graphics/object_events/palettes/registones/susan.pal", ".gbapal");

static const struct SpriteFrameImage sPicTable_Ben[] = {
    overworld_ascending_frames(gObjectEventPic_Ben, 4, 4),
};

const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_Ben = {
    .tileTag = TAG_NONE,
    .paletteTag = OBJ_EVENT_PAL_TAG_BEN,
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
    .images = sPicTable_Ben,
    .affineAnims = gDummySpriteAffineAnimTable,
};

static const struct SpriteFrameImage sPicTable_Jonny[] = {
    overworld_ascending_frames(gObjectEventPic_Jonny, 2, 4),
};

const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_Jonny = {
    .tileTag = TAG_NONE,
    .paletteTag = OBJ_EVENT_PAL_TAG_JONNY,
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
    .images = sPicTable_Jonny,
    .affineAnims = gDummySpriteAffineAnimTable,
};

static const struct SpriteFrameImage sPicTable_JonnyFire[] = {
    overworld_ascending_frames(gObjectEventPic_JonnyFire, 2, 4),
};

const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_JonnyFire = {
    .tileTag = TAG_NONE,
    .paletteTag = OBJ_EVENT_PAL_TAG_JONNY_FIRE,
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
    .images = sPicTable_JonnyFire,
    .affineAnims = gDummySpriteAffineAnimTable,
};

static const struct SpriteFrameImage sPicTable_Susan[] = {
    overworld_ascending_frames(gObjectEventPic_Susan, 2, 4),
};

const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_Susan = {
    .tileTag = TAG_NONE,
    .paletteTag = OBJ_EVENT_PAL_TAG_SUSAN,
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
    .images = sPicTable_Susan,
    .affineAnims = gDummySpriteAffineAnimTable,
};

const u32 gObjectEventPic_Franklin[] = INCGFX_U32("graphics/object_events/pics/people/registones/franklin.png", ".4bpp", "-mwidth 2 -mheight 2");

static const struct SpriteFrameImage sPicTable_Franklin[] = {
    overworld_frame(gObjectEventPic_Franklin, 2, 2, 0),
    overworld_frame(gObjectEventPic_Franklin, 2, 2, 1),
};

static const union AnimCmd sAnim_Franklin[] =
{
    ANIMCMD_FRAME(0, 50),
    ANIMCMD_FRAME(0, 50),
    ANIMCMD_FRAME(1, 10),
    ANIMCMD_FRAME(0, 10),
    ANIMCMD_FRAME(1, 10),
    ANIMCMD_JUMP(0),
};

static const union AnimCmd *const sAnimTable_Franklin[] =
{
    [ANIM_STD_FACE_SOUTH] = sAnim_Franklin,
    [ANIM_STD_FACE_NORTH] = sAnim_Franklin,
    [ANIM_STD_FACE_WEST] = sAnim_Franklin,
    [ANIM_STD_FACE_EAST] = sAnim_Franklin,
};

// He sits, and he shares JONNY's colors
const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_Franklin = {
    .tileTag = TAG_NONE,
    .paletteTag = OBJ_EVENT_PAL_TAG_JONNY,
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
    .anims = sAnimTable_Franklin,
    .images = sPicTable_Franklin,
    .affineAnims = gDummySpriteAffineAnimTable,
};
