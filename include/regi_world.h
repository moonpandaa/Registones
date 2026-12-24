#ifndef GUARD_REGI_WORLD_H
#define GUARD_REGI_WORLD_H

#define NUM_FALLEN 4 // how many species VAR_FALLEN_MONS remembers

#include "wild_encounter.h"

// Registones: while a REGI is awake, the whole of TITAN feels it. Only one at a time
enum RegiWorldEffect
{
    REGI_WORLD_CALM,
    REGI_WORLD_POWER,   // wild Pokémon start the battle confused
    REGI_WORLD_TIME,    // Pokémon from long ago in the grass, and people repeat themselves
    REGI_WORLD_SPACE,   // Pokémon in the wrong place
    REGI_WORLD_MIND,    // wild Pokémon attack in pairs, and people finish your sentences
    REGI_WORLD_REALITY, // the colours drift, and wild Pokémon look like other Pokémon
    REGI_WORLD_SOUL,    // the colours fade, and the shadows of the fallen stand on MT. VOR
};

enum RegiWorldEffect GetRegiWorldEffect(void);
enum Species GetRegiWorldVisitor(enum Species species, enum WildPokemonArea area, u32 level);
void DisguiseWildMon(const struct WildPokemonInfo *info, enum WildPokemonArea area);
bool32 DoWildMonsAttackInPairs(void);
void AnnounceWildPair(void);
void ForgetWildMonSecret(void);
const u8 *GetRegiWorldBattleScript(void);
struct Pokemon *GetRegiWorldDisguise(enum BattlerId battler);
void RememberFallenMon(struct Pokemon *mon);
bool32 IsShadowOfTheFallen(const struct ObjectEvent *object);
u32 GetRegiWorldFade(void);
u32 GetRegiWorldTwist(void);
void UpdateRegiWorldTwist(void);

#endif // GUARD_REGI_WORLD_H
