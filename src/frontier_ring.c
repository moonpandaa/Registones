#include "global.h"
#include "battle.h"
#include "battle_setup.h"
#include "data.h"
#include "event_data.h"
#include "frontier_ring.h"
#include "load_save.h"
#include "pokemon.h"
#include "random.h"
#include "rtc.h"
#include "script_pokemon_util.h"
#include "string_util.h"
#include "constants/event_objects.h"
#include "constants/flags.h"
#include "constants/opponents.h"
#include "constants/vars.h"

// Registones: the ring of the BATTLE FRONTIER. One boss after another, against one party that is never healed.
// VAR_RING_ROUND is the round you are in. While it isn't 0 nobody earns experience, bosses don't use items, and their teams follow the round.
// The party you walked in with was put away with SavePlayerParty, and comes back at the end. Bosses, their lines and the rules: scripts/missions/frontier/install.py

struct RingBoss
{
    u16 trainerId;
    u16 graphicsId;
    u8 tier; // 0 gyms and early fights, 1 late game, 2 final bosses and the post-game
    u16 beatenFlag; // the optional ones only come once you have beaten them. 0 = everybody has met them by now
    u8 postGameState; // and the ones of the post-game not before this VAR_POST_GAME_STATE
    const u8 *line;
};

#include "data/frontier_ring.h"

#define ROUND_FULL_TEAMS    10 // from here on bosses bring everybody
#define ROUND_TOP_LEVEL     12 // here they have caught up with your best POKéMON
#define ROUND_TRAINED       13 // and from here on they are trained as well

static EWRAM_DATA u32 sBossesSeen[(ARRAY_COUNT(sRingBosses) + 31) / 32] = {0};

bool32 IsInFrontierRing(void)
{
    return VarGet(VAR_RING_ROUND) != 0;
}

static u32 GetRingRule(void)
{
    RtcCalcLocalTime();
    return (u32)max(gLocalTime.days, 0) / 7 % NUM_RING_RULES;
}

void ThisWeeksRingRule(void)
{
    StringExpandPlaceholders(gStringVar4, sRingRuleTexts[GetRingRule()]);
}

void StartFrontierRing(void)
{
    u32 i;

    for (i = 0; i < ARRAY_COUNT(sBossesSeen); i++)
        sBossesSeen[i] = 0;
    VarSet(VAR_RING_ROUND, 0);
    if (GetRingRule() == RING_RULE_INVERSE)
        FlagSet(FLAG_INVERSE_BATTLE);
}

static bool32 CanBossCome(u32 i, u32 lowest, u32 highest, bool32 again)
{
    const struct RingBoss *boss = &sRingBosses[i];

    return boss->tier >= lowest && boss->tier <= highest
        && (boss->beatenFlag == 0 || FlagGet(boss->beatenFlag))
        && VarGet(VAR_POST_GAME_STATE) >= boss->postGameState
        && (again || !(sBossesSeen[i / 32] & (1u << (i % 32))));
}

static u32 PickBoss(u32 lowest, u32 highest, bool32 again)
{
    u32 i, count = 0, pick;

    for (i = 0; i < ARRAY_COUNT(sRingBosses); i++)
    {
        if (CanBossCome(i, lowest, highest, again))
            count++;
    }
    if (count == 0)
        return ARRAY_COUNT(sRingBosses);
    pick = Random() % count;
    for (i = 0; i < ARRAY_COUNT(sRingBosses); i++)
    {
        if (CanBossCome(i, lowest, highest, again) && pick-- == 0)
            break;
    }
    return i;
}

// The next round starts. gStringVar1 is who it is and gStringVar2 the round. Returns the number of the fight in the script
u16 NextRingBoss(void)
{
    u32 boss, lowest, highest, round = VarGet(VAR_RING_ROUND) + 1;

    VarSet(VAR_RING_ROUND, round);
    lowest = (round <= 5) ? 0 : (round <= 14) ? 1 : 2;
    highest = (round <= 3) ? 0 : (round <= 9) ? 1 : 2;
    boss = PickBoss(lowest, highest, FALSE);
    if (boss == ARRAY_COUNT(sRingBosses)) // you have seen all of those. Anybody hard will do, and then anybody hard again
        boss = PickBoss(1, 2, FALSE);
    if (boss == ARRAY_COUNT(sRingBosses))
        boss = PickBoss(1, 2, TRUE);
    sBossesSeen[boss / 32] |= 1u << (boss % 32);
    VarSet(VAR_OBJ_GFX_ID_0, sRingBosses[boss].graphicsId);
    StringCopy(gStringVar1, GetTrainerNameFromId(sRingBosses[boss].trainerId));
    ConvertIntToDecimalStringN(gStringVar2, round, STR_CONV_MODE_LEFT_ALIGN, 3);
    return boss;
}

// What the boss says goes to gStringVar4 only now, because the box that announces the round needs it too
void BufferRingBossLine(void)
{
    StringExpandPlaceholders(gStringVar4, sRingBosses[VarGet(VAR_TEMP_2)].line);
}

void WonRingRound(void)
{
    if (VarGet(VAR_RING_ROUND) > VarGet(VAR_RING_BEST))
        VarSet(VAR_RING_BEST, VarGet(VAR_RING_ROUND));
}

// Your party comes back as it was when you walked in. Returns how many bosses you beat
u16 EndFrontierRing(void)
{
    u32 won = VarGet(VAR_RING_ROUND);

    if (gBattleOutcome != B_OUTCOME_WON)
        won--;
    VarSet(VAR_RING_ROUND, 0);
    FlagClear(FLAG_INVERSE_BATTLE);
    LoadPlayerParty();
    HealPlayerParty();
    return won;
}

// Three POKéMON at first, and one more every third round. Their levels start below your best one, and pass it
void MakeRingParty(struct Pokemon *party)
{
    u32 i, j, count = 0, best = 1, round = VarGet(VAR_RING_ROUND);
    u32 size = min(3 + (round - 1) / 3, PARTY_SIZE);
    s32 level;

    if (round == 0)
        return;
    for (i = 0; i < PARTY_SIZE; i++)
    {
        if (GetMonData(&party[i], MON_DATA_SPECIES) != SPECIES_NONE)
            count++;
        if (GetMonData(&gParties[B_TRAINER_PLAYER][i], MON_DATA_SPECIES) != SPECIES_NONE)
            best = max(best, GetMonData(&gParties[B_TRAINER_PLAYER][i], MON_DATA_LEVEL));
    }
    if (count > size) // the first ones stay home, so the ace always comes
    {
        for (i = 0; i < PARTY_SIZE; i++)
        {
            if (i < size)
                party[i] = party[i + count - size];
            else
                ZeroMonData(&party[i]);
        }
        count = size;
    }
    level = min(max((s32)(best + round) - ROUND_TOP_LEVEL, 5), MAX_LEVEL);
    for (i = 0; i < count; i++)
    {
        enum Species species = GetMonData(&party[i], MON_DATA_SPECIES);
        u32 exp = gExperienceTables[gSpeciesInfo[species].growthRate][level];
        u32 iv = (round >= ROUND_FULL_TEAMS) ? MAX_PER_STAT_IVS : 15;
        u32 ev = (round >= ROUND_TRAINED) ? MAX_TOTAL_EVS / NUM_STATS : 0;

        SetMonData(&party[i], MON_DATA_EXP, &exp);
        for (j = 0; j < NUM_STATS; j++)
        {
            SetMonData(&party[i], MON_DATA_HP_IV + j, &iv);
            SetMonData(&party[i], MON_DATA_HP_EV + j, &ev);
        }
        CalculateMonStats(&party[i]);
        HealPokemon(&party[i]);
    }
}

void ApplyRingRule(void)
{
    if (!IsInFrontierRing())
        return;
    switch (GetRingRule())
    {
    case RING_RULE_TRICK_ROOM:
        gStartingStatuses.trickRoom = TRUE;
        break;
    case RING_RULE_ELECTRIC:
        gStartingStatuses.electricTerrain = TRUE;
        break;
    case RING_RULE_GRASSY:
        gStartingStatuses.grassyTerrain = TRUE;
        break;
    case RING_RULE_TAILWIND:
        gStartingStatuses.tailwindPlayer = TRUE;
        break;
    }
}
