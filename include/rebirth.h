#ifndef GUARD_REBIRTH_H
#define GUARD_REBIRTH_H

#include "constants/moves.h"
#include "constants/species.h"

#define REBIRTH_FORM_COUNT (SPECIES_REGIPRAY - SPECIES_REBIRTH_START + 1)

struct RebirthForm
{
    u16 anchor;       // the REGI that REGIMON became
    u16 partner;      // the one it swallowed
    u16 partnerMove;  // the partner's own signature move
    const u8 *front;
    const u8 *back;
};

const struct RebirthForm *GetRebirthForm(enum Species species);
enum Species GetRebirthSpecies(enum Species anchor, enum Species partner);
void UnpackStripPicture(const u8 *strip, u32 picture, u8 *dest);
void LoadRebirthFirstPicture(enum Species species, bool32 fromBehind, u8 *dest);
void SetRebirthFilm(struct Sprite *sprite, enum Species species, bool32 fromBehind);
void Anim_FilmRebirth(struct Sprite *sprite);
void UpdateRebirthLoops(void);

// What the picture that was just loaded is
#define REBIRTH_LOOP_PICTURES 24
enum
{
    REBIRTH_PICTURE,
    REBIRTH_PICTURE_ROAR,
    REBIRTH_PICTURE_LAST_OF_ENTRANCE,
    REBIRTH_PICTURE_LAST_OF_LOOP,
};
u32 LoadRebirthPicture(enum Species species, u32 picture, u8 *buffer);

bool32 ShouldRegiVisitorCall(void);
bool32 ShouldRegiFeelHungry(void);

#endif // GUARD_REBIRTH_H
