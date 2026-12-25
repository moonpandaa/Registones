// Registones: things from the QUEEN CITY missions. Drawn by scripts/missions/queen/props.py
const u32 gObjectEventPic_SpiderTank[] = INCGFX_U32("graphics/object_events/pics/people/registones/spider_tank.png", ".4bpp", "-mwidth 4 -mheight 4");
const u16 gObjectEventPal_SpiderTank[] = INCGFX_U16("graphics/object_events/palettes/registones/spider_tank.pal", ".gbapal");
const u32 gObjectEventPic_WebbedMan[] = INCGFX_U32("graphics/object_events/pics/people/registones/webbed_man.png", ".4bpp", "-mwidth 2 -mheight 4");
const u16 gObjectEventPal_WebbedMan[] = INCGFX_U16("graphics/object_events/palettes/registones/webbed_man.pal", ".gbapal");
const u32 gObjectEventPic_HangingSpider[] = INCGFX_U32("graphics/object_events/pics/people/registones/hanging_spider.png", ".4bpp", "-mwidth 8 -mheight 8");
const u16 gObjectEventPal_HangingSpider[] = INCGFX_U16("graphics/object_events/palettes/registones/hanging_spider.pal", ".gbapal");

const u32 gObjectEventPic_WildCape[] = INCGFX_U32("graphics/object_events/pics/people/registones/wild_cape.png", ".4bpp", "-mwidth 4 -mheight 4");
const u16 gObjectEventPal_WildCape[] = INCGFX_U16("graphics/object_events/palettes/registones/wild_cape.pal", ".gbapal");
const u32 gObjectEventPic_SparkRing[] = INCGFX_U32("graphics/object_events/pics/people/registones/spark_ring.png", ".4bpp", "-mwidth 4 -mheight 4");
const u16 gObjectEventPal_SparkRing[] = INCGFX_U16("graphics/object_events/palettes/registones/spark_ring.pal", ".gbapal");
const u32 gObjectEventPic_Relics[] = INCGFX_U32("graphics/object_events/pics/people/registones/relics.png", ".4bpp", "-mwidth 4 -mheight 4");
const u16 gObjectEventPal_Relics[] = INCGFX_U16("graphics/object_events/palettes/registones/relics.pal", ".gbapal");

const u32 gObjectEventPic_SugarCube[] = INCGFX_U32("graphics/object_events/pics/people/registones/sugar_cube.png", ".4bpp", "-mwidth 2 -mheight 2");
const u16 gObjectEventPal_SugarCube[] = INCGFX_U16("graphics/object_events/palettes/registones/sugar_cube.pal", ".gbapal");
const u32 gObjectEventPic_HeatmorFace[] = INCGFX_U32("graphics/object_events/pics/people/registones/heatmor_face.png", ".4bpp", "-mwidth 8 -mheight 8");
const u16 gObjectEventPal_HeatmorFace[] = INCGFX_U16("graphics/object_events/palettes/registones/heatmor_face.pal", ".gbapal");
const u32 gObjectEventPic_TinyHouse[] = INCGFX_U32("graphics/object_events/pics/people/registones/tiny_house.png", ".4bpp", "-mwidth 4 -mheight 4");
const u16 gObjectEventPal_TinyHouse[] = INCGFX_U16("graphics/object_events/palettes/registones/tiny_house.pal", ".gbapal");

const u32 gObjectEventPic_QuillShip[] = INCGFX_U32("graphics/object_events/pics/people/registones/quill_ship.png", ".4bpp", "-mwidth 8 -mheight 8");
const u16 gObjectEventPal_QuillShip[] = INCGFX_U16("graphics/object_events/palettes/registones/quill_ship.pal", ".gbapal");
const u32 gObjectEventPic_EgoFace[] = INCGFX_U32("graphics/object_events/pics/people/registones/ego_face.png", ".4bpp", "-mwidth 8 -mheight 8");
const u16 gObjectEventPal_EgoFace[] = INCGFX_U16("graphics/object_events/palettes/registones/ego_face.pal", ".gbapal");

static const union AnimCmd sAnim_QueenProp[] =
{
    ANIMCMD_FRAME(0, 24),
    ANIMCMD_FRAME(1, 24),
    ANIMCMD_JUMP(0),
};

static const union AnimCmd *const sAnimTable_QueenProp[] =
{
    [ANIM_STD_FACE_SOUTH] = sAnim_QueenProp,
    [ANIM_STD_FACE_NORTH] = sAnim_QueenProp,
    [ANIM_STD_FACE_WEST] = sAnim_QueenProp,
    [ANIM_STD_FACE_EAST] = sAnim_QueenProp,
};

static const struct SpriteFrameImage sPicTable_SpiderTank[] = {
    overworld_frame(gObjectEventPic_SpiderTank, 4, 4, 0),
    overworld_frame(gObjectEventPic_SpiderTank, 4, 4, 0),
};

const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_SpiderTank = {
    .tileTag = TAG_NONE,
    .paletteTag = OBJ_EVENT_PAL_TAG_SPIDER_TANK,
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
    .anims = sAnimTable_QueenProp,
    .images = sPicTable_SpiderTank,
    .affineAnims = gDummySpriteAffineAnimTable,
};

static const struct SpriteFrameImage sPicTable_SpiderTankBroken[] = {
    overworld_frame(gObjectEventPic_SpiderTank, 4, 4, 1),
    overworld_frame(gObjectEventPic_SpiderTank, 4, 4, 1),
};

const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_SpiderTankBroken = {
    .tileTag = TAG_NONE,
    .paletteTag = OBJ_EVENT_PAL_TAG_SPIDER_TANK,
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
    .anims = sAnimTable_QueenProp,
    .images = sPicTable_SpiderTankBroken,
    .affineAnims = gDummySpriteAffineAnimTable,
};

static const struct SpriteFrameImage sPicTable_WebbedMan[] = {
    overworld_frame(gObjectEventPic_WebbedMan, 2, 4, 0),
    overworld_frame(gObjectEventPic_WebbedMan, 2, 4, 0),
};

const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_WebbedMan = {
    .tileTag = TAG_NONE,
    .paletteTag = OBJ_EVENT_PAL_TAG_WEBBED_MAN,
    .reflectionPaletteTag = OBJ_EVENT_PAL_TAG_NONE,
    .size = 256,
    .width = 16,
    .height = 32,
    .paletteSlot = PALSLOT_NPC_SPECIAL,
    .shadowSize = SHADOW_SIZE_NONE,
    .inanimate = TRUE,
    .tracks = TRACKS_NONE,
    .compressionMode = OBJECT_EVENT_COMPRESSION_NONE,
    .oam = &gObjectEventBaseOam_16x32,
    .subspriteTables = sOamTables_16x32,
    .anims = sAnimTable_QueenProp,
    .images = sPicTable_WebbedMan,
    .affineAnims = gDummySpriteAffineAnimTable,
};

static const struct SpriteFrameImage sPicTable_HangingSpider[] = {
    overworld_frame(gObjectEventPic_HangingSpider, 8, 8, 0),
    overworld_frame(gObjectEventPic_HangingSpider, 8, 8, 1),
};

const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_HangingSpider = {
    .tileTag = TAG_NONE,
    .paletteTag = OBJ_EVENT_PAL_TAG_HANGING_SPIDER,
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
    .anims = sAnimTable_QueenProp,
    .images = sPicTable_HangingSpider,
    .affineAnims = gDummySpriteAffineAnimTable,
};

static const struct SpriteFrameImage sPicTable_WildCape[] = {
    overworld_frame(gObjectEventPic_WildCape, 4, 4, 0),
    overworld_frame(gObjectEventPic_WildCape, 4, 4, 1),
};

const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_WildCape = {
    .tileTag = TAG_NONE,
    .paletteTag = OBJ_EVENT_PAL_TAG_WILD_CAPE,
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
    .anims = sAnimTable_QueenProp,
    .images = sPicTable_WildCape,
    .affineAnims = gDummySpriteAffineAnimTable,
};

static const struct SpriteFrameImage sPicTable_StillCape[] = {
    overworld_frame(gObjectEventPic_WildCape, 4, 4, 2),
    overworld_frame(gObjectEventPic_WildCape, 4, 4, 2),
};

const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_StillCape = {
    .tileTag = TAG_NONE,
    .paletteTag = OBJ_EVENT_PAL_TAG_WILD_CAPE,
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
    .anims = sAnimTable_QueenProp,
    .images = sPicTable_StillCape,
    .affineAnims = gDummySpriteAffineAnimTable,
};

static const struct SpriteFrameImage sPicTable_SparkRing[] = {
    overworld_frame(gObjectEventPic_SparkRing, 4, 4, 0),
    overworld_frame(gObjectEventPic_SparkRing, 4, 4, 1),
};

const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_SparkRing = {
    .tileTag = TAG_NONE,
    .paletteTag = OBJ_EVENT_PAL_TAG_SPARK_RING,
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
    .anims = sAnimTable_QueenProp,
    .images = sPicTable_SparkRing,
    .affineAnims = gDummySpriteAffineAnimTable,
};

static const struct SpriteFrameImage sPicTable_RelicEye[] = {
    overworld_frame(gObjectEventPic_Relics, 4, 4, 0),
    overworld_frame(gObjectEventPic_Relics, 4, 4, 0),
};

const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_RelicEye = {
    .tileTag = TAG_NONE,
    .paletteTag = OBJ_EVENT_PAL_TAG_RELICS,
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
    .anims = sAnimTable_QueenProp,
    .images = sPicTable_RelicEye,
    .affineAnims = gDummySpriteAffineAnimTable,
};

static const struct SpriteFrameImage sPicTable_RelicBell[] = {
    overworld_frame(gObjectEventPic_Relics, 4, 4, 1),
    overworld_frame(gObjectEventPic_Relics, 4, 4, 1),
};

const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_RelicBell = {
    .tileTag = TAG_NONE,
    .paletteTag = OBJ_EVENT_PAL_TAG_RELICS,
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
    .anims = sAnimTable_QueenProp,
    .images = sPicTable_RelicBell,
    .affineAnims = gDummySpriteAffineAnimTable,
};

static const struct SpriteFrameImage sPicTable_RelicWand[] = {
    overworld_frame(gObjectEventPic_Relics, 4, 4, 2),
    overworld_frame(gObjectEventPic_Relics, 4, 4, 2),
};

const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_RelicWand = {
    .tileTag = TAG_NONE,
    .paletteTag = OBJ_EVENT_PAL_TAG_RELICS,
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
    .anims = sAnimTable_QueenProp,
    .images = sPicTable_RelicWand,
    .affineAnims = gDummySpriteAffineAnimTable,
};

static const struct SpriteFrameImage sPicTable_SugarCube[] = {
    overworld_frame(gObjectEventPic_SugarCube, 2, 2, 0),
    overworld_frame(gObjectEventPic_SugarCube, 2, 2, 0),
};

const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_SugarCube = {
    .tileTag = TAG_NONE,
    .paletteTag = OBJ_EVENT_PAL_TAG_SUGAR_CUBE,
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
    .anims = sAnimTable_QueenProp,
    .images = sPicTable_SugarCube,
    .affineAnims = gDummySpriteAffineAnimTable,
};

static const struct SpriteFrameImage sPicTable_HeatmorFace[] = {
    overworld_frame(gObjectEventPic_HeatmorFace, 8, 8, 0),
    overworld_frame(gObjectEventPic_HeatmorFace, 8, 8, 1),
};

const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_HeatmorFace = {
    .tileTag = TAG_NONE,
    .paletteTag = OBJ_EVENT_PAL_TAG_HEATMOR_FACE,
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
    .anims = sAnimTable_QueenProp,
    .images = sPicTable_HeatmorFace,
    .affineAnims = gDummySpriteAffineAnimTable,
};

static const struct SpriteFrameImage sPicTable_TinyHouse[] = {
    overworld_frame(gObjectEventPic_TinyHouse, 4, 4, 0),
    overworld_frame(gObjectEventPic_TinyHouse, 4, 4, 1),
};

const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_TinyHouse = {
    .tileTag = TAG_NONE,
    .paletteTag = OBJ_EVENT_PAL_TAG_TINY_HOUSE,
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
    .anims = sAnimTable_QueenProp,
    .images = sPicTable_TinyHouse,
    .affineAnims = gDummySpriteAffineAnimTable,
};

static const struct SpriteFrameImage sPicTable_QuillShip[] = {
    overworld_frame(gObjectEventPic_QuillShip, 8, 8, 0),
    overworld_frame(gObjectEventPic_QuillShip, 8, 8, 1),
};

const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_QuillShip = {
    .tileTag = TAG_NONE,
    .paletteTag = OBJ_EVENT_PAL_TAG_QUILL_SHIP,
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
    .anims = sAnimTable_QueenProp,
    .images = sPicTable_QuillShip,
    .affineAnims = gDummySpriteAffineAnimTable,
};

static const struct SpriteFrameImage sPicTable_EgoFace[] = {
    overworld_frame(gObjectEventPic_EgoFace, 8, 8, 0),
    overworld_frame(gObjectEventPic_EgoFace, 8, 8, 1),
};

const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_EgoFace = {
    .tileTag = TAG_NONE,
    .paletteTag = OBJ_EVENT_PAL_TAG_EGO_FACE,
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
    .anims = sAnimTable_QueenProp,
    .images = sPicTable_EgoFace,
    .affineAnims = gDummySpriteAffineAnimTable,
};

// >>> PETER's window
// Drawn by scripts/missions/queen/window_art.py: 0-3 the curtains, 4-9 the spider swings away, 10-13 the thread it left
const u32 gObjectEventPic_SpiderWindow[] = INCGFX_U32("graphics/object_events/pics/people/registones/spider_window.png", ".4bpp", "-mwidth 8 -mheight 4");
const u16 gObjectEventPal_SpiderWindow[] = INCGFX_U16("graphics/object_events/palettes/registones/spider_window.pal", ".gbapal");

static const union AnimCmd sAnim_SpiderWindow[] =
{
    ANIMCMD_FRAME(0, 14),
    ANIMCMD_FRAME(1, 14),
    ANIMCMD_FRAME(2, 14),
    ANIMCMD_FRAME(3, 14),
    ANIMCMD_JUMP(0),
};

static const union AnimCmd *const sAnimTable_SpiderWindow[] =
{
    [ANIM_STD_FACE_SOUTH] = sAnim_SpiderWindow,
    [ANIM_STD_FACE_NORTH] = sAnim_SpiderWindow,
    [ANIM_STD_FACE_WEST] = sAnim_SpiderWindow,
    [ANIM_STD_FACE_EAST] = sAnim_SpiderWindow,
};

static const union AnimCmd sAnim_SpiderWindowEscape[] =
{
    ANIMCMD_FRAME(4, 12),
    ANIMCMD_FRAME(5, 10),
    ANIMCMD_FRAME(6, 10),
    ANIMCMD_FRAME(7, 10),
    ANIMCMD_FRAME(8, 10),
    ANIMCMD_FRAME(9, 12),
    ANIMCMD_FRAME(10, 14),
    ANIMCMD_FRAME(11, 14),
    ANIMCMD_FRAME(12, 14),
    ANIMCMD_FRAME(13, 14),
    ANIMCMD_JUMP(6),
};

static const union AnimCmd *const sAnimTable_SpiderWindowEscape[] =
{
    [ANIM_STD_FACE_SOUTH] = sAnim_SpiderWindowEscape,
    [ANIM_STD_FACE_NORTH] = sAnim_SpiderWindowEscape,
    [ANIM_STD_FACE_WEST] = sAnim_SpiderWindowEscape,
    [ANIM_STD_FACE_EAST] = sAnim_SpiderWindowEscape,
};

static const union AnimCmd sAnim_SpiderWindowThread[] =
{
    ANIMCMD_FRAME(10, 14),
    ANIMCMD_FRAME(11, 14),
    ANIMCMD_FRAME(12, 14),
    ANIMCMD_FRAME(13, 14),
    ANIMCMD_JUMP(0),
};

static const union AnimCmd *const sAnimTable_SpiderWindowThread[] =
{
    [ANIM_STD_FACE_SOUTH] = sAnim_SpiderWindowThread,
    [ANIM_STD_FACE_NORTH] = sAnim_SpiderWindowThread,
    [ANIM_STD_FACE_WEST] = sAnim_SpiderWindowThread,
    [ANIM_STD_FACE_EAST] = sAnim_SpiderWindowThread,
};

static const struct SpriteFrameImage sPicTable_SpiderWindow[] = {
    overworld_frame(gObjectEventPic_SpiderWindow, 8, 4, 0),
    overworld_frame(gObjectEventPic_SpiderWindow, 8, 4, 1),
    overworld_frame(gObjectEventPic_SpiderWindow, 8, 4, 2),
    overworld_frame(gObjectEventPic_SpiderWindow, 8, 4, 3),
    overworld_frame(gObjectEventPic_SpiderWindow, 8, 4, 4),
    overworld_frame(gObjectEventPic_SpiderWindow, 8, 4, 5),
    overworld_frame(gObjectEventPic_SpiderWindow, 8, 4, 6),
    overworld_frame(gObjectEventPic_SpiderWindow, 8, 4, 7),
    overworld_frame(gObjectEventPic_SpiderWindow, 8, 4, 8),
    overworld_frame(gObjectEventPic_SpiderWindow, 8, 4, 9),
    overworld_frame(gObjectEventPic_SpiderWindow, 8, 4, 10),
    overworld_frame(gObjectEventPic_SpiderWindow, 8, 4, 11),
    overworld_frame(gObjectEventPic_SpiderWindow, 8, 4, 12),
    overworld_frame(gObjectEventPic_SpiderWindow, 8, 4, 13),
};

const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_SpiderWindow = {
    .tileTag = TAG_NONE,
    .paletteTag = OBJ_EVENT_PAL_TAG_SPIDER_WINDOW,
    .reflectionPaletteTag = OBJ_EVENT_PAL_TAG_NONE,
    .size = 1024,
    .width = 64,
    .height = 32,
    .paletteSlot = PALSLOT_NPC_SPECIAL,
    .shadowSize = SHADOW_SIZE_NONE,
    .inanimate = TRUE,
    .tracks = TRACKS_NONE,
    .compressionMode = OBJECT_EVENT_COMPRESSION_NONE,
    .oam = &gObjectEventBaseOam_64x32,
    .subspriteTables = sOamTables_64x32,
    .anims = sAnimTable_SpiderWindow,
    .images = sPicTable_SpiderWindow,
    .affineAnims = gDummySpriteAffineAnimTable,
};

const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_SpiderWindowEscape = {
    .tileTag = TAG_NONE,
    .paletteTag = OBJ_EVENT_PAL_TAG_SPIDER_WINDOW,
    .reflectionPaletteTag = OBJ_EVENT_PAL_TAG_NONE,
    .size = 1024,
    .width = 64,
    .height = 32,
    .paletteSlot = PALSLOT_NPC_SPECIAL,
    .shadowSize = SHADOW_SIZE_NONE,
    .inanimate = TRUE,
    .tracks = TRACKS_NONE,
    .compressionMode = OBJECT_EVENT_COMPRESSION_NONE,
    .oam = &gObjectEventBaseOam_64x32,
    .subspriteTables = sOamTables_64x32,
    .anims = sAnimTable_SpiderWindowEscape,
    .images = sPicTable_SpiderWindow,
    .affineAnims = gDummySpriteAffineAnimTable,
};

const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_SpiderWindowThread = {
    .tileTag = TAG_NONE,
    .paletteTag = OBJ_EVENT_PAL_TAG_SPIDER_WINDOW,
    .reflectionPaletteTag = OBJ_EVENT_PAL_TAG_NONE,
    .size = 1024,
    .width = 64,
    .height = 32,
    .paletteSlot = PALSLOT_NPC_SPECIAL,
    .shadowSize = SHADOW_SIZE_NONE,
    .inanimate = TRUE,
    .tracks = TRACKS_NONE,
    .compressionMode = OBJECT_EVENT_COMPRESSION_NONE,
    .oam = &gObjectEventBaseOam_64x32,
    .subspriteTables = sOamTables_64x32,
    .anims = sAnimTable_SpiderWindowThread,
    .images = sPicTable_SpiderWindow,
    .affineAnims = gDummySpriteAffineAnimTable,
};
