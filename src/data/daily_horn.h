// Written by scripts/missions/horn/install.py (words in words.py)
extern const u8 DailyHorn_Text_Dizzy[];
extern const u8 DailyHorn_Text_Gloves[];
extern const u8 DailyHorn_Text_Menace[];
extern const u8 DailyHorn_Text_Tames[];
extern const u8 DailyHorn_Text_Laundry[];
extern const u8 DailyHorn_Text_Sky[];
extern const u8 DailyHorn_Text_Eight[];
extern const u8 DailyHorn_Text_Champion[];
extern const u8 DailyHorn_Text_World[];
extern const u8 DailyHorn_Text_Captain[];
extern const u8 DailyHorn_Text_Lock[];
extern const u8 DailyHorn_Text_Hole[];
extern const u8 DailyHorn_Text_Sunday[];
extern const u8 DailyHorn_Text_Purple[];
extern const u8 DailyHorn_Text_Kaiser[];
extern const u8 DailyHorn_Text_Quits[];
extern const u8 DailyHorn_Text_OldMan[];
extern const u8 DailyHorn_Text_Loki1[];
extern const u8 DailyHorn_Text_Loki2[];
extern const u8 DailyHorn_Text_Loki3[];
extern const u8 DailyHorn_Text_Lunch[];
extern const u8 DailyHorn_Text_Bob[];
extern const u8 DailyHorn_Text_Ben[];
extern const u8 DailyHorn_Text_Kids[];
extern const u8 DailyHorn_Text_Jonny[];
extern const u8 DailyHorn_Text_Susan[];
extern const u8 DailyHorn_Text_Dinner[];
extern const u8 DailyHorn_Text_Spider[];
extern const u8 DailyHorn_Text_Cape[];
extern const u8 DailyHorn_Text_Gala[];
extern const u8 DailyHorn_Text_Pimm[];
extern const u8 DailyHorn_Text_Clint[];
extern const u8 DailyHorn_Text_School[];
extern const u8 DailyHorn_Text_Wade[];
extern const u8 DailyHorn_Text_Ego[];
extern const u8 DailyHorn_Text_Six[];
extern const u8 DailyHorn_Text_Bronzor[];
extern const u8 DailyHorn_Text_Hemorage[];
extern const u8 DailyHorn_Text_Silva[];
extern const u8 DailyHorn_Text_Namoor[];
extern const u8 DailyHorn_Text_HeroBob[];
extern const u8 DailyHorn_Text_Zandahr[];
extern const u8 DailyHorn_Text_Rocks[];
extern const u8 DailyHorn_Text_Green[];
extern const u8 DailyHorn_Text_Piper[];
extern const u8 DailyHorn_Text_Ring[];
extern const u8 DailyHorn_Text_Nothing[];

// Which of the front pages in front_page.c are up, and what is under them
struct HornPage
{
    bool32 (*isTrue)(void);
    const u8 *text;
    u8 page;
};

static bool32 IsDizzy(void) { return TRUE; }
static bool32 IsGloves(void) { return FlagGet(FLAG_BADGE02_GET); }
static bool32 IsMenace(void) { return FlagGet(FLAG_SPIDER_PRINTED); }
static bool32 IsTames(void) { return FlagGet(FLAG_SPIDER_CAUGHT); }
static bool32 IsLaundry(void) { return FlagGet(FLAG_SIX_NORMAN); }
static bool32 IsSky(void) { return VarGet(VAR_EISEN_CITY_STATE) >= 4 && !FlagGet(FLAG_BADGE08_GET); }
static bool32 IsEight(void) { return FlagGet(FLAG_BADGE08_GET); }
static bool32 IsChampion(void) { return FlagGet(FLAG_BEAT_NATHANIEL); }
static bool32 IsWorld(void) { return FlagGet(FLAG_SYS_GAME_CLEAR); }
static bool32 IsCaptain(void) { return VarGet(VAR_POST_GAME_STATE) >= 15; }
static bool32 IsLock(void) { return VarGet(VAR_POST_GAME_STATE) >= 18; }
static bool32 IsHole(void) { return VarGet(VAR_POST_GAME_STATE) >= 23; }
static bool32 IsSunday(void) { return VarGet(VAR_POST_GAME_STATE) >= 25; }
static bool32 IsPurple(void) { return VarGet(VAR_POST_GAME_STATE) >= 28; }
static bool32 IsKaiser(void) { return VarGet(VAR_POST_GAME_STATE) >= 35 && VarGet(VAR_POST_GAME_STATE) < 40; }
static bool32 IsQuits(void) { return VarGet(VAR_POST_GAME_STATE) >= 40; }
static bool32 IsOldMan(void) { return !FlagGet(FLAG_GOT_LEGEND_OUTFIT); }
static bool32 IsLoki1(void) { return FlagGet(FLAG_BADGE02_GET) && !FlagGet(FLAG_LOKI_BATH); }
static bool32 IsLoki2(void) { return FlagGet(FLAG_LOKI_BATH) && FlagGet(FLAG_BADGE04_GET) && !FlagGet(FLAG_LOKI_MIRROR); }
static bool32 IsLoki3(void) { return FlagGet(FLAG_LOKI_MIRROR) && FlagGet(FLAG_BADGE06_GET) && !FlagGet(FLAG_LOKI_DONE); }
static bool32 IsLunch(void) { return FlagGet(FLAG_VISITED_MAUVILLE_CITY) && !FlagGet(FLAG_DELIVERY_RUN_DONE); }
static bool32 IsBob(void) { return FlagGet(FLAG_VISITED_MAUVILLE_CITY) && !FlagGet(FLAG_MET_BOB) && VarGet(VAR_SALEM_STATE) < 1; }
static bool32 IsBen(void) { return FlagGet(FLAG_VISITED_SLATEPORT_CITY) && !FlagGet(FLAG_DINNER_MET_BEN); }
static bool32 IsKids(void) { return FlagGet(FLAG_DINNER_MET_BEN) && !FlagGet(FLAG_DINNER_BEN_SAID_YES); }
static bool32 IsJonny(void) { return FlagGet(FLAG_DINNER_MET_BEN) && FlagGet(FLAG_BADGE04_GET) && !FlagGet(FLAG_DINNER_JONNY_SAID_YES); }
static bool32 IsSusan(void) { return FlagGet(FLAG_DINNER_MET_BEN) && FlagGet(FLAG_VISITED_FORTREE_CITY) && !FlagGet(FLAG_DINNER_SUSAN_SAID_YES); }
static bool32 IsDinner(void) { return FlagGet(FLAG_DINNER_BEN_SAID_YES) && FlagGet(FLAG_DINNER_JONNY_SAID_YES) && FlagGet(FLAG_DINNER_SUSAN_SAID_YES) && !FlagGet(FLAG_DINNER_DONE); }
static bool32 IsSpider(void) { return FlagGet(FLAG_BADGE03_GET) && !FlagGet(FLAG_SPIDER_CAUGHT); }
static bool32 IsCape(void) { return FlagGet(FLAG_BADGE03_GET) && !FlagGet(FLAG_CAPE_CHOSE_YOU); }
static bool32 IsGala(void) { return FlagGet(FLAG_BADGE04_GET) && !FlagGet(FLAG_GALA_OVER); }
static bool32 IsPimm(void) { return FlagGet(FLAG_BADGE04_GET) && !FlagGet(FLAG_ANTON_JOINED); }
static bool32 IsClint(void) { return FlagGet(FLAG_VISITED_FORTREE_CITY) && !FlagGet(FLAG_GOT_ROWLET); }
static bool32 IsSchool(void) { return FlagGet(FLAG_VISITED_LILYCOVE_CITY) && !FlagGet(FLAG_SCHOOL_GIFT_USED); }
static bool32 IsWade(void) { return VarGet(VAR_STRIKES_LAB_STATE) >= 2 && !FlagGet(FLAG_GOT_MERC_OUTFIT); }
static bool32 IsEgo(void) { return FlagGet(FLAG_BADGE06_GET) && !FlagGet(FLAG_EGO_GONE); }
static bool32 IsSix(void) { return FlagGet(FLAG_BADGE06_GET) && FlagGet(FLAG_SPIDER_CAUGHT) && !FlagGet(FLAG_SIX_NORMAN); }
static bool32 IsBronzor(void) { return FlagGet(FLAG_BADGE07_GET) && !FlagGet(FLAG_CAUGHT_SHIELD_BRONZOR); }
static bool32 IsHemorage(void) { return FlagGet(FLAG_BADGE07_GET) && FlagGet(FLAG_SIX_NORMAN) && !FlagGet(FLAG_CARNAGE_BEATEN); }
static bool32 IsSilva(void) { return FlagGet(FLAG_BADGE08_GET) && !FlagGet(FLAG_SILVA_BEATEN); }
static bool32 IsNamoor(void) { return FlagGet(FLAG_BADGE08_GET) && !FlagGet(FLAG_NAMOOR_DONE); }
static bool32 IsHeroBob(void) { return FlagGet(FLAG_BADGE08_GET) && !FlagGet(FLAG_BOB_WAS_THE_HERO) && VarGet(VAR_MT_VOR_STATE) < 7; }
static bool32 IsZandahr(void) { return VarGet(VAR_MT_VOR_STATE) >= 7 && VarGet(VAR_UNUSED_0x40A8) < 3; }
static bool32 IsRocks(void) { return FlagGet(FLAG_BADGE08_GET) && VarGet(VAR_THE_SERPENT) < 1; }
static bool32 IsGreen(void) { return FlagGet(FLAG_SYS_GAME_CLEAR) && VarGet(VAR_POST_GAME_STATE) >= 12 && !(VarGet(VAR_POST_GAME_STATE) >= 28 && VarGet(VAR_POST_GAME_STATE) <= 39) && VarGet(VAR_THE_LEADER) < 4; }
static bool32 IsPiper(void) { return VarGet(VAR_SAVE_PIPER) >= 2 && VarGet(VAR_SAVE_PIPER) < 5; }
static bool32 IsRing(void) { return FlagGet(FLAG_SYS_GAME_CLEAR) && VarGet(VAR_RING_BEST) < 10; }

static const struct HornPage sHornNews[] =
{
    {IsDizzy, DailyHorn_Text_Dizzy, 15},
    {IsGloves, DailyHorn_Text_Gloves, 16},
    {IsMenace, DailyHorn_Text_Menace, 0},
    {IsTames, DailyHorn_Text_Tames, 3},
    {IsLaundry, DailyHorn_Text_Laundry, 13},
    {IsSky, DailyHorn_Text_Sky, 17},
    {IsEight, DailyHorn_Text_Eight, 18},
    {IsChampion, DailyHorn_Text_Champion, 19},
    {IsWorld, DailyHorn_Text_World, 20},
    {IsCaptain, DailyHorn_Text_Captain, 21},
    {IsLock, DailyHorn_Text_Lock, 14},
    {IsHole, DailyHorn_Text_Hole, 22},
    {IsSunday, DailyHorn_Text_Sunday, 23},
    {IsPurple, DailyHorn_Text_Purple, 24},
    {IsKaiser, DailyHorn_Text_Kaiser, 25},
    {IsQuits, DailyHorn_Text_Quits, 26},
};

static const struct HornPage sHornQuests[] =
{
    {IsOldMan, DailyHorn_Text_OldMan, 27},
    {IsLoki1, DailyHorn_Text_Loki1, 28},
    {IsLoki2, DailyHorn_Text_Loki2, 29},
    {IsLoki3, DailyHorn_Text_Loki3, 30},
    {IsLunch, DailyHorn_Text_Lunch, 31},
    {IsBob, DailyHorn_Text_Bob, 32},
    {IsBen, DailyHorn_Text_Ben, 33},
    {IsKids, DailyHorn_Text_Kids, 34},
    {IsJonny, DailyHorn_Text_Jonny, 35},
    {IsSusan, DailyHorn_Text_Susan, 36},
    {IsDinner, DailyHorn_Text_Dinner, 37},
    {IsSpider, DailyHorn_Text_Spider, 38},
    {IsCape, DailyHorn_Text_Cape, 39},
    {IsGala, DailyHorn_Text_Gala, 40},
    {IsPimm, DailyHorn_Text_Pimm, 41},
    {IsClint, DailyHorn_Text_Clint, 42},
    {IsSchool, DailyHorn_Text_School, 43},
    {IsWade, DailyHorn_Text_Wade, 44},
    {IsEgo, DailyHorn_Text_Ego, 45},
    {IsSix, DailyHorn_Text_Six, 46},
    {IsBronzor, DailyHorn_Text_Bronzor, 47},
    {IsHemorage, DailyHorn_Text_Hemorage, 48},
    {IsSilva, DailyHorn_Text_Silva, 49},
    {IsNamoor, DailyHorn_Text_Namoor, 50},
    {IsHeroBob, DailyHorn_Text_HeroBob, 51},
    {IsZandahr, DailyHorn_Text_Zandahr, 52},
    {IsRocks, DailyHorn_Text_Rocks, 53},
    {IsGreen, DailyHorn_Text_Green, 54},
    {IsPiper, DailyHorn_Text_Piper, 55},
    {IsRing, DailyHorn_Text_Ring, 56},
};

#define HORN_PAGE_NOTHING 57
