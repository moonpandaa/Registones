// Registones: LERNA, the people under the lab. Drawn by scripts/post/bunker
#include "constants/field_specials.h"

const u32 gObjectEventPic_LernaAgent[] = INCGFX_U32("graphics/object_events/pics/people/registones/lerna_agent.png", ".4bpp", "-mwidth 2 -mheight 4");
const u16 gObjectEventPal_LernaAgent[] = INCGFX_U16("graphics/object_events/palettes/registones/lerna_agent.pal", ".gbapal");
const u32 gObjectEventPic_NumberTwo[] = INCGFX_U32("graphics/object_events/pics/people/registones/number_two.png", ".4bpp", "-mwidth 2 -mheight 4");
const u16 gObjectEventPal_NumberTwo[] = INCGFX_U16("graphics/object_events/palettes/registones/number_two.pal", ".gbapal");
const u32 gObjectEventPic_ArnimFace[] = INCGFX_U32("graphics/object_events/pics/people/registones/arnim_face.png", ".4bpp", "-mwidth 8 -mheight 8");
const u16 gObjectEventPal_ArnimFace[] = INCGFX_U16("graphics/object_events/palettes/registones/arnim_face.pal", ".gbapal");

// In the order of the ARNIM_FACE_ numbers in constants/field_specials.h
static const union AnimCmd sAnim_ArnimCalm[] = { ANIMCMD_FRAME(0, 60), ANIMCMD_JUMP(0) };
static const union AnimCmd sAnim_ArnimTalking[] = { ANIMCMD_FRAME(1, 7), ANIMCMD_FRAME(0, 6), ANIMCMD_FRAME(1, 5), ANIMCMD_FRAME(0, 9), ANIMCMD_FRAME(1, 9), ANIMCMD_FRAME(2, 6), ANIMCMD_JUMP(0) };
static const union AnimCmd sAnim_ArnimSmiling[] = { ANIMCMD_FRAME(2, 60), ANIMCMD_JUMP(0) };
static const union AnimCmd sAnim_ArnimAngry[] = { ANIMCMD_FRAME(3, 24), ANIMCMD_FRAME(4, 3), ANIMCMD_JUMP(0) };
static const union AnimCmd sAnim_ArnimGlitch[] = { ANIMCMD_FRAME(4, 4), ANIMCMD_FRAME(0, 7), ANIMCMD_FRAME(4, 3), ANIMCMD_FRAME(5, 3), ANIMCMD_FRAME(3, 6), ANIMCMD_JUMP(0) };
static const union AnimCmd sAnim_ArnimStatic[] = { ANIMCMD_FRAME(5, 3), ANIMCMD_FRAME(5, 3, .hFlip = TRUE), ANIMCMD_FRAME(5, 3, .vFlip = TRUE), ANIMCMD_FRAME(5, 3, .hFlip = TRUE, .vFlip = TRUE), ANIMCMD_JUMP(0) };
static const union AnimCmd sAnim_ArnimOff[] = { ANIMCMD_FRAME(6, 14), ANIMCMD_FRAME(7, 60), ANIMCMD_END };

static const union AnimCmd *const sAnimTable_ArnimFace[] = {
    [ANIM_STD_FACE_SOUTH] = sAnim_ArnimStatic,
    [ANIM_STD_FACE_NORTH] = sAnim_ArnimStatic,
    [ANIM_STD_FACE_WEST] = sAnim_ArnimStatic,
    [ANIM_STD_FACE_EAST] = sAnim_ArnimStatic,
    [ANIM_STD_GO_SOUTH] = sAnim_ArnimStatic,
    [ANIM_STD_GO_NORTH] = sAnim_ArnimStatic,
    [ANIM_STD_GO_WEST] = sAnim_ArnimStatic,
    [ANIM_STD_GO_EAST] = sAnim_ArnimStatic,
    [ANIM_STD_GO_FAST_SOUTH] = sAnim_ArnimStatic,
    [ANIM_STD_GO_FAST_NORTH] = sAnim_ArnimStatic,
    [ANIM_STD_GO_FAST_WEST] = sAnim_ArnimStatic,
    [ANIM_STD_GO_FAST_EAST] = sAnim_ArnimStatic,
    [ANIM_STD_GO_FASTER_SOUTH] = sAnim_ArnimStatic,
    [ANIM_STD_GO_FASTER_NORTH] = sAnim_ArnimStatic,
    [ANIM_STD_GO_FASTER_WEST] = sAnim_ArnimStatic,
    [ANIM_STD_GO_FASTER_EAST] = sAnim_ArnimStatic,
    [ANIM_STD_GO_FASTEST_SOUTH] = sAnim_ArnimStatic,
    [ANIM_STD_GO_FASTEST_NORTH] = sAnim_ArnimStatic,
    [ANIM_STD_GO_FASTEST_WEST] = sAnim_ArnimStatic,
    [ANIM_STD_GO_FASTEST_EAST] = sAnim_ArnimStatic,
    [ANIM_ARNIM_FACE + ARNIM_FACE_CALM] = sAnim_ArnimCalm,
    [ANIM_ARNIM_FACE + ARNIM_FACE_TALKING] = sAnim_ArnimTalking,
    [ANIM_ARNIM_FACE + ARNIM_FACE_SMILING] = sAnim_ArnimSmiling,
    [ANIM_ARNIM_FACE + ARNIM_FACE_ANGRY] = sAnim_ArnimAngry,
    [ANIM_ARNIM_FACE + ARNIM_FACE_GLITCH] = sAnim_ArnimGlitch,
    [ANIM_ARNIM_FACE + ARNIM_FACE_STATIC] = sAnim_ArnimStatic,
    [ANIM_ARNIM_FACE + ARNIM_FACE_OFF] = sAnim_ArnimOff,
};

static const struct SpriteFrameImage sPicTable_LernaAgent[] = {
    overworld_ascending_frames(gObjectEventPic_LernaAgent, 2, 4),
};

const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_LernaAgent = {
    .tileTag = TAG_NONE,
    .paletteTag = OBJ_EVENT_PAL_TAG_LERNA_AGENT,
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
    .images = sPicTable_LernaAgent,
    .affineAnims = gDummySpriteAffineAnimTable,
};

static const struct SpriteFrameImage sPicTable_NumberTwo[] = {
    overworld_ascending_frames(gObjectEventPic_NumberTwo, 2, 4),
};

const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_NumberTwo = {
    .tileTag = TAG_NONE,
    .paletteTag = OBJ_EVENT_PAL_TAG_NUMBER_TWO,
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
    .images = sPicTable_NumberTwo,
    .affineAnims = gDummySpriteAffineAnimTable,
};

static const struct SpriteFrameImage sPicTable_ArnimFace[] = {
    overworld_frame(gObjectEventPic_ArnimFace, 8, 8, 0),
    overworld_frame(gObjectEventPic_ArnimFace, 8, 8, 1),
    overworld_frame(gObjectEventPic_ArnimFace, 8, 8, 2),
    overworld_frame(gObjectEventPic_ArnimFace, 8, 8, 3),
    overworld_frame(gObjectEventPic_ArnimFace, 8, 8, 4),
    overworld_frame(gObjectEventPic_ArnimFace, 8, 8, 5),
    overworld_frame(gObjectEventPic_ArnimFace, 8, 8, 6),
    overworld_frame(gObjectEventPic_ArnimFace, 8, 8, 7),
};

const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_ArnimFace = {
    .tileTag = TAG_NONE,
    .paletteTag = OBJ_EVENT_PAL_TAG_ARNIM_FACE,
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
    .anims = sAnimTable_ArnimFace,
    .images = sPicTable_ArnimFace,
    .affineAnims = gDummySpriteAffineAnimTable,
};
