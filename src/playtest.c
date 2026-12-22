#include "global.h"
#include "constants/characters.h"
#include "string_util.h"

// Script use. A new game under the name BOOST gets a strong team in the lab, so that somebody
// can play the whole story to test it without having to train.
bool16 IsPlayerNamedBoost(void)
{
    static const u8 sBoost[] = _("BOOST");
    u32 i;

    for (i = 0; i < ARRAY_COUNT(sBoost); i++)
    {
        u32 letter = gSaveBlock2Ptr->playerName[i];

        if (letter >= CHAR_a && letter <= CHAR_z)
            letter += CHAR_A - CHAR_a;
        if (letter != sBoost[i])
            return FALSE;
    }
    return TRUE;
}
