#ifndef GUARD_REGIMON_H
#define GUARD_REGIMON_H

#include "constants/regimon.h"

void Regimon_NoteDamage(enum BattlerId battlerAtk, enum BattlerId battlerDef, enum Move move, u32 hpBefore, u32 hpAfter);
void Regimon_NoteFaint(enum BattlerId battler);
void Regimon_NoteDestinyBond(enum BattlerId battler);
void Regimon_NoteBattleWon(void);
bool32 Regimon_IsChallengeDone(enum RegimonChallenge challenge);
u32 Regimon_GetChallengeProgress(enum RegimonChallenge challenge);
u32 Regimon_GetChallengeGoal(enum RegimonChallenge challenge);
void Regimon_CancelledEvolution(struct Pokemon *mon, enum Species targetSpecies);
void Regimon_Evolved(struct Pokemon *mon, enum Species oldSpecies, enum Species newSpecies);

#endif // GUARD_REGIMON_H
