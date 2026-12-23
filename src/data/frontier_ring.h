// Written by scripts/missions/frontier/install.py
extern const u8 FrontierRing_Text_Boss0[];
extern const u8 FrontierRing_Text_Boss1[];
extern const u8 FrontierRing_Text_Boss2[];
extern const u8 FrontierRing_Text_Boss3[];
extern const u8 FrontierRing_Text_Boss4[];
extern const u8 FrontierRing_Text_Boss5[];
extern const u8 FrontierRing_Text_Boss6[];
extern const u8 FrontierRing_Text_Boss7[];
extern const u8 FrontierRing_Text_Boss8[];
extern const u8 FrontierRing_Text_Boss9[];
extern const u8 FrontierRing_Text_Boss10[];
extern const u8 FrontierRing_Text_Boss11[];
extern const u8 FrontierRing_Text_Boss12[];
extern const u8 FrontierRing_Text_Boss13[];
extern const u8 FrontierRing_Text_Boss14[];
extern const u8 FrontierRing_Text_Boss15[];
extern const u8 FrontierRing_Text_Boss16[];
extern const u8 FrontierRing_Text_Boss17[];
extern const u8 FrontierRing_Text_Boss18[];
extern const u8 FrontierRing_Text_Boss19[];
extern const u8 FrontierRing_Text_Boss20[];
extern const u8 FrontierRing_Text_Boss21[];
extern const u8 FrontierRing_Text_Boss22[];
extern const u8 FrontierRing_Text_Boss23[];
extern const u8 FrontierRing_Text_Boss24[];
extern const u8 FrontierRing_Text_Boss25[];
extern const u8 FrontierRing_Text_Boss26[];
extern const u8 FrontierRing_Text_Boss27[];
extern const u8 FrontierRing_Text_Boss28[];
extern const u8 FrontierRing_Text_Boss29[];
extern const u8 FrontierRing_Text_Boss30[];
extern const u8 FrontierRing_Text_Boss31[];
extern const u8 FrontierRing_Text_Boss32[];
extern const u8 FrontierRing_Text_Boss33[];
extern const u8 FrontierRing_Text_Boss34[];
extern const u8 FrontierRing_Text_Boss35[];
extern const u8 FrontierRing_Text_Boss36[];
extern const u8 FrontierRing_Text_Boss37[];
extern const u8 FrontierRing_Text_Boss38[];
extern const u8 FrontierRing_Text_Boss39[];
extern const u8 FrontierRing_Text_RuleNone[];
extern const u8 FrontierRing_Text_RuleTrickRoom[];
extern const u8 FrontierRing_Text_RuleElectric[];
extern const u8 FrontierRing_Text_RuleInverse[];
extern const u8 FrontierRing_Text_RuleGrassy[];
extern const u8 FrontierRing_Text_RuleTailwind[];

static const struct RingBoss sRingBosses[] =
{
    {TRAINER_ROXANNE_1, OBJ_EVENT_GFX_MASTERS, 0, 0, 0, FrontierRing_Text_Boss0},
    {TRAINER_BRAWLY_1, OBJ_EVENT_GFX_ERIK, 0, 0, 0, FrontierRing_Text_Boss1},
    {TRAINER_WATTSON_1, OBJ_EVENT_GFX_FLINT, 0, 0, 0, FrontierRing_Text_Boss2},
    {TRAINER_FLANNERY_1, OBJ_EVENT_GFX_EDDY, 0, 0, 0, FrontierRing_Text_Boss3},
    {TRAINER_NORMAN_1, OBJ_EVENT_GFX_OTTO, 0, 0, 0, FrontierRing_Text_Boss4},
    {TRAINER_GRUNT_UNUSED, OBJ_EVENT_GFX_ONYX, 0, 0, 0, FrontierRing_Text_Boss5},
    {TRAINER_MAXIE_MT_CHIMNEY, OBJ_EVENT_GFX_PROXY, 0, 0, 0, FrontierRing_Text_Boss6},
    {TRAINER_TERRY, OBJ_EVENT_GFX_CORBYS, 0, 0, 0, FrontierRing_Text_Boss7},
    {TRAINER_KAYLEE, OBJ_EVENT_GFX_NUCLEA, 0, 0, 0, FrontierRing_Text_Boss8},
    {TRAINER_LOKI_1, OBJ_EVENT_GFX_LOKI, 0, FLAG_LOKI_BATH, 0, FrontierRing_Text_Boss9},
    {TRAINER_JONNY, OBJ_EVENT_GFX_JONNY, 0, TRAINER_FLAGS_START + TRAINER_JONNY, 0, FrontierRing_Text_Boss10},
    {TRAINER_WINONA_1, OBJ_EVENT_GFX_SCHMIDT, 1, 0, 0, FrontierRing_Text_Boss11},
    {TRAINER_TATE_AND_LIZA_1, OBJ_EVENT_GFX_SCARLET, 1, 0, 0, FrontierRing_Text_Boss12},
    {TRAINER_JUAN_1, OBJ_EVENT_GFX_MAGNUS, 1, 0, 0, FrontierRing_Text_Boss13},
    {TRAINER_MAXIE_MOSSDEEP, OBJ_EVENT_GFX_IVORY, 1, 0, 0, FrontierRing_Text_Boss14},
    {TRAINER_MATT, OBJ_EVENT_GFX_STRIKE, 1, 0, 0, FrontierRing_Text_Boss15},
    {TRAINER_SIDNEY, OBJ_EVENT_GFX_CAIN, 1, 0, 0, FrontierRing_Text_Boss16},
    {TRAINER_PHOEBE, OBJ_EVENT_GFX_HELA, 1, 0, 0, FrontierRing_Text_Boss17},
    {TRAINER_GLACIA, OBJ_EVENT_GFX_ARMAGEDDON, 1, 0, 0, FrontierRing_Text_Boss18},
    {TRAINER_DRAKE, OBJ_EVENT_GFX_ROTRON, 1, 0, 0, FrontierRing_Text_Boss19},
    {TRAINER_WALLACE, OBJ_EVENT_GFX_NATHANIEL, 1, 0, 0, FrontierRing_Text_Boss20},
    {TRAINER_SILVA, OBJ_EVENT_GFX_SILVA, 1, FLAG_SILVA_BEATEN, 0, FrontierRing_Text_Boss21},
    {TRAINER_NAMOOR, OBJ_EVENT_GFX_NAMOOR, 1, FLAG_NAMOOR_BEATEN, 0, FrontierRing_Text_Boss22},
    {TRAINER_SIX_HUNTER, OBJ_EVENT_GFX_HUNTER, 1, FLAG_SIX_HUNTER, 0, FrontierRing_Text_Boss23},
    {TRAINER_SIX_HAWK, OBJ_EVENT_GFX_HAWK, 1, FLAG_SIX_HAWK, 0, FrontierRing_Text_Boss24},
    {TRAINER_VENOM_ALONE, OBJ_EVENT_GFX_VENOM, 1, FLAG_SIX_VENOM, 0, FrontierRing_Text_Boss25},
    {TRAINER_GRUNT_MAGMA_HIDEOUT_15, OBJ_EVENT_GFX_THANATOS, 2, 0, 0, FrontierRing_Text_Boss26},
    {TRAINER_CAPTAIN_GRANT, OBJ_EVENT_GFX_CAPTAIN, 2, FLAG_BEAT_THE_CAPTAIN, 0, FrontierRing_Text_Boss27},
    {TRAINER_WILSON, OBJ_EVENT_GFX_WILSON, 2, 0, 18, FrontierRing_Text_Boss28},
    {TRAINER_NUMBER_TWO, OBJ_EVENT_GFX_NUMBER_TWO, 2, TRAINER_FLAGS_START + TRAINER_NUMBER_TWO, 0, FrontierRing_Text_Boss29},
    {TRAINER_COLONEL_STRIKE, OBJ_EVENT_GFX_STRIKE, 2, TRAINER_FLAGS_START + TRAINER_COLONEL_STRIKE, 0, FrontierRing_Text_Boss30},
    {TRAINER_DR_STERN, OBJ_EVENT_GFX_STERN, 2, FLAG_GOT_STERNS_REUNICLUS, 0, FrontierRing_Text_Boss31},
    {TRAINER_PHARAOH, OBJ_EVENT_GFX_PHARAOH, 2, 0, 20, FrontierRing_Text_Boss32},
    {TRAINER_IMMORTAL, OBJ_EVENT_GFX_IMMORTAL, 2, 0, 21, FrontierRing_Text_Boss33},
    {TRAINER_CENTURION, OBJ_EVENT_GFX_CENTURION, 2, 0, 22, FrontierRing_Text_Boss34},
    {TRAINER_BOBS_SHADOW, OBJ_EVENT_GFX_THE_VOID, 2, 0, 25, FrontierRing_Text_Boss35},
    {TRAINER_CONQUEROR, OBJ_EVENT_GFX_CONQUEROR, 2, 0, 28, FrontierRing_Text_Boss36},
    {TRAINER_KAISERS_SCARLET, OBJ_EVENT_GFX_SCARLET, 2, 0, 37, FrontierRing_Text_Boss37},
    {TRAINER_KING_VICTOR, OBJ_EVENT_GFX_VICTOR, 2, 0, 33, FrontierRing_Text_Boss38},
    {TRAINER_KAISER_VICTOR, OBJ_EVENT_GFX_KAISER, 2, 0, 39, FrontierRing_Text_Boss39},
};

enum RingRule
{
    RING_RULE_NONE,
    RING_RULE_TRICK_ROOM,
    RING_RULE_ELECTRIC,
    RING_RULE_INVERSE,
    RING_RULE_GRASSY,
    RING_RULE_TAILWIND,
    NUM_RING_RULES,
};

static const u8 *const sRingRuleTexts[NUM_RING_RULES] =
{
    FrontierRing_Text_RuleNone,
    FrontierRing_Text_RuleTrickRoom,
    FrontierRing_Text_RuleElectric,
    FrontierRing_Text_RuleInverse,
    FrontierRing_Text_RuleGrassy,
    FrontierRing_Text_RuleTailwind,
};
