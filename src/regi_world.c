#include "global.h"
#include "battle.h"
#include "battle_scripts.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "m4a.h"
#include "main.h"
#include "overworld.h"
#include "pokemon.h"
#include "random.h"
#include "regi_world.h"
#include "script.h"
#include "sound.h"
#include "string_util.h"
#include "wild_encounter.h"
#include "constants/event_objects.h"
#include "constants/flags.h"
#include "constants/layouts.h"
#include "constants/map_event_ids.h"
#include "constants/maps.h"
#include "constants/species.h"
#include "constants/vars.h"

// Registones: each sleeping REGI changes the world until somebody deals with it. One begins when the one before it is beaten.
// POWER is in AreWildMonsRestless (battle_main.c), the colours are drawn in westville.c.

#define VISITOR_CHANCE  25 // out of 100
#define DISGUISE_CHANCE 35
#define PAIR_CHANCE     30
#define PERSON_CHANCE   25

#define FADE_STRENGTH       6 // out of 16
#define TWIST_CALM_TIME     (22 * 60)
#define TWIST_STRANGE_TIME  (9 * 60)
#define TWIST_STEP_TIME     8

#define QUIET_VOLUME 130 // out of 256

#define NUM_FALLEN 4

enum WildMonSecret
{
    WILD_MON_IS_ITSELF,
    WILD_MON_FROM_LONG_AGO,
    WILD_MON_FROM_FAR_AWAY,
    WILD_MONS_THINK_AS_ONE,
    WILD_MON_IN_DISGUISE,
};

struct Visitor
{
    u16 species;
    u8 minLevel;
};

struct VisitorGroup
{
    u16 beforeBadge; // these come until the badge is won. 0 = after that
    u8 landCount;
    u8 waterCount;
    const struct Visitor *land;
    const struct Visitor *water;
};

static EWRAM_DATA u8 sSecret = 0;
static EWRAM_DATA bool8 sSecretIsNew = FALSE; // nobody has said anything about it yet
static EWRAM_DATA struct Pokemon sDisguise = {0};
static EWRAM_DATA u8 sTwist = 0;
static EWRAM_DATA u16 sTwistTimer = 0;
static EWRAM_DATA bool8 sIsQuiet = FALSE;

// Most of what lives here still lives here. Whoever turns up by mistake is somebody who can help against the next leader (Noah's rule)
// FLINT: Ground
static const struct Visitor sLongAgo_Land_Flint[] =
{
    {SPECIES_LILEEP, 1}, {SPECIES_AMAURA, 1}, {SPECIES_ARCHEN, 1}, {SPECIES_OMANYTE, 1}, {SPECIES_KABUTO, 1}, {SPECIES_TIRTOUGA, 1},
};

// EDDY: Poison
static const struct Visitor sLongAgo_Land_Eddy[] =
{
    {SPECIES_BALTOY, 1}, {SPECIES_SHIELDON, 1}, {SPECIES_BRONZOR, 1}, {SPECIES_GOLETT, 1}, {SPECIES_ANORITH, 1}, {SPECIES_AERODACTYL, 24},
};

static const struct Visitor sLongAgo_Water[] =
{
    {SPECIES_OMANYTE, 1}, {SPECIES_KABUTO, 1}, {SPECIES_TIRTOUGA, 1}, {SPECIES_RELICANTH, 20},
};

// OTTO: Water
static const struct Visitor sFarAway_Land_Otto[] =
{
    {SPECIES_CHINCHOU, 1}, {SPECIES_VOLTORB_HISUI, 1}, {SPECIES_PINCURCHIN, 1}, {SPECIES_GEODUDE_ALOLA, 1}, {SPECIES_BELLSPROUT, 1}, {SPECIES_FERROSEED, 1},
};

// SCHMIDT: Fire and Ghost
static const struct Visitor sFarAway_Land_Schmidt[] =
{
    {SPECIES_STARYU, 1}, {SPECIES_CORPHISH, 1}, {SPECIES_WAILMER, 1}, {SPECIES_BINACLE, 1}, {SPECIES_CARVANHA, 1}, {SPECIES_FINIZEN, 1}, {SPECIES_GROWLITHE_HISUI, 1},
};

static const struct Visitor sFarAway_Water[] =
{
    {SPECIES_CHINCHOU, 1}, {SPECIES_VOLTORB_HISUI, 1}, {SPECIES_BINACLE, 1}, {SPECIES_GEODUDE_ALOLA, 1}, {SPECIES_FRILLISH, 1},
};

#define VISITORS(badge, landMons, waterMons) {badge, ARRAY_COUNT(landMons), ARRAY_COUNT(waterMons), landMons, waterMons}

static const struct VisitorGroup sLongAgo[] =
{
    VISITORS(FLAG_BADGE03_GET, sLongAgo_Land_Flint, sLongAgo_Water),
    VISITORS(0, sLongAgo_Land_Eddy, sLongAgo_Water),
};

static const struct VisitorGroup sFarAway[] =
{
    VISITORS(FLAG_BADGE05_GET, sFarAway_Land_Otto, sFarAway_Water),
    VISITORS(0, sFarAway_Land_Schmidt, sFarAway_Water),
};

enum RegiWorldEffect GetRegiWorldEffect(void)
{
    if (FlagGet(FLAG_SYS_GAME_CLEAR) || VarGet(VAR_POST_GAME_STATE) != 0 || !FlagGet(FLAG_SYS_POKEMON_GET))
        return REGI_WORLD_CALM;
    if (VarGet(VAR_SEAFLOOR_CAVERN_STATE) >= 2)
        return VarGet(VAR_MT_VOR_STATE) < 6 ? REGI_WORLD_SOUL : REGI_WORLD_CALM;
    if (VarGet(VAR_MIND_STONE_STATE) >= 2)
        return REGI_WORLD_REALITY;
    if (VarGet(VAR_UNUSED_0x4091) >= 2)
        return REGI_WORLD_MIND;
    if (VarGet(VAR_UNUSED_0x40B8) >= 2)
        return REGI_WORLD_SPACE;
    if (VarGet(VAR_UNUSED_0x408B) >= 2)
        return REGI_WORLD_TIME;
    return REGI_WORLD_POWER;
}

static enum Species PickVisitor(const struct VisitorGroup *group, enum WildPokemonArea area, u32 level)
{
    const struct Visitor *visitors;
    u32 i, count;

    if (group->beforeBadge != 0 && FlagGet(group->beforeBadge))
        group++;
    visitors = area == WILD_AREA_LAND ? group->land : group->water;
    count = area == WILD_AREA_LAND ? group->landCount : group->waterCount;

    i = Random() % count;
    // the grown ones only come when the others here are big enough too
    while (visitors[i].minLevel > level)
        i = (i + 1) % count;
    return visitors[i].species;
}

// Called for every wild Pokémon in grass, caves and water. Sometimes it isn't the one that lives there
static enum Species PickVisitorForLevel(enum Species species, enum WildPokemonArea area, u32 level)
{
    enum RegiWorldEffect effect = GetRegiWorldEffect();

    sSecret = WILD_MON_IS_ITSELF;
    sSecretIsNew = FALSE;
    if (area != WILD_AREA_LAND && area != WILD_AREA_WATER)
        return species;
    if ((effect != REGI_WORLD_TIME && effect != REGI_WORLD_SPACE) || Random() % 100 >= VISITOR_CHANCE)
        return species;

    sSecretIsNew = TRUE;
    sSecret = effect == REGI_WORLD_TIME ? WILD_MON_FROM_LONG_AGO : WILD_MON_FROM_FAR_AWAY;
    return PickVisitor(effect == REGI_WORLD_TIME ? sLongAgo : sFarAway, area, level);
}

enum Species GetRegiWorldVisitor(enum Species species, enum WildPokemonArea area, u32 level)
{
    // The BATTLE FRONTIER's rooms have wild Pokémon of their own
    if (GetCurrentMapWildMonHeaderId() == HEADER_NONE)
        return species;
    return PickVisitorForLevel(species, area, level);
}

// REALITY: it looks like something else that lives here, until you hit it
void DisguiseWildMon(const struct WildPokemonInfo *info, enum WildPokemonArea area)
{
    struct Pokemon *mon = &gParties[B_TRAINER_OPPONENT_A][0];
    enum Species species = GetMonData(mon, MON_DATA_SPECIES);
    u32 i, count = 0, slots;
    u16 others[12];

    if (GetRegiWorldEffect() != REGI_WORLD_REALITY || Random() % 100 >= DISGUISE_CHANCE)
        return;

    if (area == WILD_AREA_LAND)
        slots = 12;
    else if (area == WILD_AREA_WATER)
        slots = 5;
    else
        return;

    for (i = 0; i < slots; i++)
    {
        if (info->wildPokemon[i].species != species && info->wildPokemon[i].species != SPECIES_NONE)
            others[count++] = info->wildPokemon[i].species;
    }
    if (count == 0)
        return;

    CreateMonWithIVs(&sDisguise, others[Random() % count], GetMonData(mon, MON_DATA_LEVEL), Random32(), OTID_STRUCT_PLAYER_ID, USE_RANDOM_IVS);
    sSecret = WILD_MON_IN_DISGUISE;
}

struct Pokemon *GetRegiWorldDisguise(enum BattlerId battler)
{
    if (sSecret != WILD_MON_IN_DISGUISE || battler != B_BATTLER_1)
        return NULL;
    if (HasAnyBattleFlags(BATTLE_TYPE_TRAINER | BATTLE_TYPE_LINK | BATTLE_TYPE_LEGENDARY | BATTLE_TYPE_DOUBLE | BATTLE_TYPE_FRONTIER))
        return NULL;
    return &sDisguise;
}

// MIND
bool32 DoWildMonsAttackInPairs(void)
{
    if (GetRegiWorldEffect() != REGI_WORLD_MIND || GetMonsStateToDoubles() != PLAYER_HAS_TWO_USABLE_MONS || Random() % 100 >= PAIR_CHANCE)
        return FALSE;
    return TRUE;
}

// What there is to say about it at the start of the battle, once
const u8 *GetRegiWorldBattleScript(void)
{
    if (HasAnyBattleFlags(BATTLE_TYPE_TRAINER | BATTLE_TYPE_LINK | BATTLE_TYPE_LEGENDARY) || !sSecretIsNew)
        return NULL;

    sSecretIsNew = FALSE;
    switch (sSecret)
    {
    case WILD_MON_FROM_LONG_AGO:
        return BattleScript_WildMonFromLongAgo;
    case WILD_MON_FROM_FAR_AWAY:
        return BattleScript_WildMonFromFarAway;
    case WILD_MONS_THINK_AS_ONE:
        return BattleScript_WildMonsThinkAsOne;
    default:
        return NULL;
    }
}

// Every battle ends here, so nothing is left over for a battle that wasn't in the grass
void ForgetWildMonSecret(void)
{
    sSecret = WILD_MON_IS_ITSELF;
    sSecretIsNew = FALSE;
}

// The second one of the pair has been made
void AnnounceWildPair(void)
{
    sSecret = WILD_MONS_THINK_AS_ONE;
    sSecretIsNew = TRUE;
}

// After somebody in the street has said their piece. Leaves 1 = they say it again, 2 = they knew what you'd say, 0 = nothing
void Script_RegiWorldPerson(struct ScriptContext *ctx)
{
    const struct ObjectEvent *object = &gObjectEvents[gSelectedObjectEvent];

    ctx->comparisonResult = 0;
    if (gSelectedObjectEvent >= OBJECT_EVENTS_COUNT || !object->active || IS_OW_MON_OBJ(object) || Random() % 100 >= PERSON_CHANCE)
        return;
    if (GetRegiWorldEffect() == REGI_WORLD_TIME)
        ctx->comparisonResult = 1;
    else if (GetRegiWorldEffect() == REGI_WORLD_MIND)
        ctx->comparisonResult = 2;
}

// SOUL: MT. VOR remembers everybody who fell. The last four are kept, newest first
void RememberFallenMon(struct Pokemon *mon)
{
    u32 i;
    enum Species species = GetMonData(mon, MON_DATA_SPECIES);

    if (HasAnyBattleFlags(BATTLE_TYPE_LINK | BATTLE_TYPE_RECORDED | BATTLE_TYPE_FRONTIER | BATTLE_TYPE_SAFARI))
        return;
    for (i = 0; i < NUM_FALLEN - 1; i++)
    {
        if (VarGet(VAR_FALLEN_MONS + i) == species)
            break;
    }
    for (; i > 0; i--)
        VarSet(VAR_FALLEN_MONS + i, VarGet(VAR_FALLEN_MONS + i - 1));
    VarSet(VAR_FALLEN_MONS, species);
}

static bool32 IsStandingInParty(enum Species species)
{
    u32 i;

    for (i = 0; i < PARTY_SIZE; i++)
    {
        struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][i];

        if (GetMonData(mon, MON_DATA_SPECIES) == species && GetMonData(mon, MON_DATA_HP) != 0)
            return TRUE;
    }
    return FALSE;
}

// Script use, before the map is drawn: whose shadows are here today
void SetUpShadowsOfTheFallen(void)
{
    u32 i;

    for (i = 0; i < NUM_FALLEN; i++)
    {
        enum Species species = VarGet(VAR_FALLEN_MONS + i);

        if (GetRegiWorldEffect() != REGI_WORLD_SOUL || species == SPECIES_NONE || IsStandingInParty(species))
        {
            FlagSet(FLAG_TEMP_14 + i);
            continue;
        }
        FlagClear(FLAG_TEMP_14 + i);
        VarSet(VAR_OBJ_GFX_ID_0 + i, species + OBJ_EVENT_MON);
    }
}

// Script use: gStringVar1 = the name of the shadow you talk to
void BufferShadowName(void)
{
    u32 graphicsId = gObjectEvents[gSelectedObjectEvent].graphicsId;

    StringCopy(gStringVar1, GetSpeciesName(graphicsId & (OBJ_EVENT_MON - 1)));
}

bool32 IsShadowOfTheFallen(const struct ObjectEvent *object)
{
    return object->active && object->mapGroup == MAP_GROUP(MAP_MT_PYRE_EXTERIOR) && object->mapNum == MAP_NUM(MAP_MT_PYRE_EXTERIOR) && IS_OW_MON_OBJ(object)
        && object->localId >= LOCALID_MT_VOR_SHADOW_1 && object->localId <= LOCALID_MT_VOR_SHADOW_4;
}

static bool32 IsUnderTheSky(void)
{
    return IsMapTypeOutdoors(gMapHeader.mapType);
}

// How grey the world is, out of 16. The top of MT. VOR has a light of its own
u32 GetRegiWorldFade(void)
{
    if (GetRegiWorldEffect() != REGI_WORLD_SOUL || !IsUnderTheSky() || gMapHeader.mapLayoutId == LAYOUT_MT_PYRE_SUMMIT)
        return 0;
    return FADE_STRENGTH;
}

// How wrong the colours are, out of 16
u32 GetRegiWorldTwist(void)
{
    return sTwist;
}

// REGISOUL makes the music sound far away
static void UpdateMusicInTheDistance(void)
{
    bool32 quiet = GetRegiWorldFade() != 0;

    if (!quiet && !sIsQuiet)
        return;
    if (quiet && (gMain.vblankCounter1 % 32 != 0 || IsCryPlaying()))
        return;
    m4aMPlayVolumeControl(&gMPlayInfo_BGM, TRACKS_ALL, quiet ? QUIET_VOLUME : 0x100);
    sIsQuiet = quiet;
}

// Every frame in the overworld: long calm, then red is green and green is blue for a while
void UpdateRegiWorldTwist(void)
{
    bool32 strange;

    UpdateMusicInTheDistance();
    if (GetRegiWorldEffect() != REGI_WORLD_REALITY || !IsUnderTheSky())
    {
        sTwist = 0;
        sTwistTimer = 0;
        return;
    }
    if (++sTwistTimer >= TWIST_CALM_TIME + TWIST_STRANGE_TIME)
        sTwistTimer = 0;
    strange = sTwistTimer >= TWIST_CALM_TIME;
    if (sTwistTimer % TWIST_STEP_TIME != 0)
        return;
    if (strange && sTwist < 16)
        sTwist++;
    else if (!strange && sTwist > 0)
        sTwist--;
}
