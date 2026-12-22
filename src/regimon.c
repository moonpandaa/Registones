#include "global.h"
#include "battle.h"
#include "battle_util.h"
#include "battle_script_commands.h"
#include "event_data.h"
#include "move.h"
#include "pokemon.h"
#include "regimon.h"
#include "rtc.h"
#include "constants/battle.h"
#include "constants/species.h"
#include "constants/vars.h"

// Regimon's six evolution challenges. The player only ever gets one Regimon, so one save variable counts everything.
#define GOAL_POWER    5
#define GOAL_SPACE   10
#define GOAL_MIND    10
#define GOAL_REALITY  3

struct RegimonProgress
{
    u16 critKnockouts:3;
    u16 firstStrikes:4;
    u16 specialHits:4;
    u16 destinyBond:1;
    u16 weathers:4; // one bit per kind of weather
} PACKED ALIGNED(2);

STATIC_ASSERT(sizeof(struct RegimonProgress) == sizeof(u16), RegimonProgressFitsInOneVar);

#define WEATHER_BIT_SUN       (1 << 0)
#define WEATHER_BIT_RAIN      (1 << 1)
#define WEATHER_BIT_SANDSTORM (1 << 2)
#define WEATHER_BIT_ICY       (1 << 3)

static struct RegimonProgress *GetProgress(void)
{
    return (struct RegimonProgress *)GetVarPointer(VAR_REGIMON_PROGRESS);
}

static bool32 IsPlayersRegimon(enum BattlerId battler)
{
    if (!IsOnPlayerSide(battler) || HasAnyBattleFlags(BATTLE_TYPE_LINK | BATTLE_TYPE_RECORDED_LINK | BATTLE_TYPE_FRONTIER))
        return FALSE;
    // The real Pokémon is checked, so Transform doesn't matter
    return GetMonData(GetBattlerMon(battler), MON_DATA_SPECIES) == SPECIES_REGIMON;
}

// Called every time a move takes HP off a battler
void Regimon_NoteDamage(enum BattlerId battlerAtk, enum BattlerId battlerDef, enum Move move, u32 hpBefore, u32 hpAfter)
{
    struct RegimonProgress *progress = GetProgress();

    if (hpBefore == hpAfter || IsOnPlayerSide(battlerAtk) == IsOnPlayerSide(battlerDef))
        return;

    if (hpAfter == 0 && IsPlayersRegimon(battlerAtk))
    {
        if (gSpecialStatuses[battlerDef].criticalHit && progress->critKnockouts < GOAL_POWER)
            progress->critKnockouts++;

        if (hpBefore == gBattleMons[battlerDef].maxHP && !HasBattlerActedThisTurn(battlerDef) && progress->firstStrikes < GOAL_SPACE)
            progress->firstStrikes++;
    }

    if (hpAfter != 0 && IsPlayersRegimon(battlerDef) && IsBattleMoveSpecial(move) && progress->specialHits < GOAL_MIND)
        progress->specialHits++;
}

void Regimon_NoteFaint(enum BattlerId battler)
{
    if (IsPlayersRegimon(battler))
        GetProgress()->specialHits = 0;
}

// Called when a battler that used Destiny Bond takes the attacker down with it
void Regimon_NoteDestinyBond(enum BattlerId battler)
{
    if (IsPlayersRegimon(battler))
        GetProgress()->destinyBond = TRUE;
}

void Regimon_NoteBattleWon(void)
{
    struct RegimonProgress *progress = GetProgress();

    for (enum BattlerId battler = 0; battler < gBattlersCount; battler++)
    {
        if (!IsPlayersRegimon(battler) || !IsBattlerAlive(battler))
            continue;

        if (gBattleWeather & B_WEATHER_SUN)
            progress->weathers |= WEATHER_BIT_SUN;
        else if (gBattleWeather & B_WEATHER_RAIN)
            progress->weathers |= WEATHER_BIT_RAIN;
        else if (gBattleWeather & B_WEATHER_SANDSTORM)
            progress->weathers |= WEATHER_BIT_SANDSTORM;
        else if (gBattleWeather & (B_WEATHER_HAIL | B_WEATHER_SNOW))
            progress->weathers |= WEATHER_BIT_ICY;
    }
}

u32 Regimon_GetChallengeProgress(enum RegimonChallenge challenge)
{
    struct RegimonProgress *progress = GetProgress();

    switch (challenge)
    {
    case REGIMON_CHALLENGE_POWER:
        return progress->critKnockouts;
    case REGIMON_CHALLENGE_SPACE:
        return progress->firstStrikes;
    case REGIMON_CHALLENGE_TIME:
        RtcCalcLocalTime();
        return gLocalTime.hours == 0;
    case REGIMON_CHALLENGE_MIND:
        return progress->specialHits;
    case REGIMON_CHALLENGE_SOUL:
        return progress->destinyBond;
    case REGIMON_CHALLENGE_REALITY:
        return !!(progress->weathers & WEATHER_BIT_SUN) + !!(progress->weathers & WEATHER_BIT_RAIN)
             + !!(progress->weathers & WEATHER_BIT_SANDSTORM) + !!(progress->weathers & WEATHER_BIT_ICY);
    }
    return 0;
}

u32 Regimon_GetChallengeGoal(enum RegimonChallenge challenge)
{
    switch (challenge)
    {
    case REGIMON_CHALLENGE_POWER:
        return GOAL_POWER;
    case REGIMON_CHALLENGE_SPACE:
        return GOAL_SPACE;
    case REGIMON_CHALLENGE_MIND:
        return GOAL_MIND;
    case REGIMON_CHALLENGE_REALITY:
        return GOAL_REALITY;
    case REGIMON_CHALLENGE_TIME:
    case REGIMON_CHALLENGE_SOUL:
        break;
    }
    return 1;
}

bool32 Regimon_IsChallengeDone(enum RegimonChallenge challenge)
{
    return Regimon_GetChallengeProgress(challenge) >= Regimon_GetChallengeGoal(challenge);
}

// Pressing B says no to that form: its challenge starts over, so the player can go for another one
void Regimon_CancelledEvolution(struct Pokemon *mon, enum Species targetSpecies)
{
    struct RegimonProgress *progress = GetProgress();

    if (GetMonData(mon, MON_DATA_SPECIES) != SPECIES_REGIMON)
        return;

    switch (targetSpecies)
    {
    case SPECIES_REGIPOWER:
        progress->critKnockouts = 0;
        break;
    case SPECIES_REGISPACE:
        progress->firstStrikes = 0;
        break;
    case SPECIES_REGIMIND:
        progress->specialHits = 0;
        break;
    case SPECIES_REGISOUL:
        progress->destinyBond = FALSE;
        break;
    case SPECIES_REGIREAL:
        progress->weathers = 0;
        break;
    default:
        break;
    }
}

void Regimon_Evolved(struct Pokemon *mon, enum Species oldSpecies, enum Species newSpecies)
{
    if (oldSpecies != SPECIES_REGIMON)
        return;

    VarSet(VAR_REGIMON_PROGRESS, 0);

    // Regimon gave its life to take a foe with it. Its soul comes back at full health
    if (newSpecies == SPECIES_REGISOUL && GetMonData(mon, MON_DATA_HP) == 0)
    {
        u32 maxHP = GetMonData(mon, MON_DATA_MAX_HP);
        SetMonData(mon, MON_DATA_HP, &maxHP);
    }
}
