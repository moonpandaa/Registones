#include "global.h"
#include "boss_memory.h"
#include "event_data.h"
#include "overworld.h"
#include "pokemon.h"
#include "pokemon_storage_system.h"
#include "string_util.h"
#include "strings.h"
#include "constants/characters.h"
#include "constants/flags.h"
#include "constants/game_stat.h"
#include "constants/opponents.h"
#include "constants/vars.h"

// Registones: bosses who know something about you
// The VOID keeps the POKéMON that fainted to him until you beat him (where the last three secret bases used to be in the save, see struct SaveBlock1).
// NATHANIEL counts how often you have lost to him, all five of him together (VAR_NATHANIEL_WINS).
// IVORY reads your mind.

STATIC_ASSERT(sizeof(gSaveBlock1Ptr->voidHolds) == 3 * sizeof(struct SecretBase), VoidHoldsAreThreeSecretBases);

static bool32 IsHeld(u32 slot)
{
    return GetBoxMonData(&gSaveBlock1Ptr->voidHolds[slot], MON_DATA_SPECIES) != SPECIES_NONE;
}

u32 HowManyDoesTheVoidHold(void)
{
    u32 i, count = 0;

    for (i = 0; i < PARTY_SIZE; i++)
    {
        if (IsHeld(i))
            count++;
    }
    return count;
}

// He holds yours with the hands he would fight with: for each of them, one of his own stays away. His first ones go first, so his ace always fights
void TheVoidHasHisHandsFull(struct Pokemon *party)
{
    u32 i, count = 0, away;

    for (i = 0; i < PARTY_SIZE; i++)
    {
        if (GetMonData(&party[i], MON_DATA_SPECIES) != SPECIES_NONE)
            count++;
    }
    away = min(HowManyDoesTheVoidHold(), count - 1);
    if (away == 0)
        return;
    for (i = 0; i < PARTY_SIZE; i++)
    {
        if (i + away < count)
            party[i] = party[i + away];
        else
            ZeroMonData(&party[i]);
    }
}

static void TheVoidTakesThem(void)
{
    u32 i, slot = 0;
    struct Pokemon *party = gParties[B_TRAINER_PLAYER];

    // The first one always gets away, so that you are never left with nobody
    for (i = 1; i < PARTY_SIZE; i++)
    {
        if (GetMonData(&party[i], MON_DATA_SPECIES) == SPECIES_NONE || GetMonData(&party[i], MON_DATA_IS_EGG) || GetMonData(&party[i], MON_DATA_HP) != 0)
            continue;
        while (slot < PARTY_SIZE && IsHeld(slot))
            slot++;
        if (slot == PARTY_SIZE)
            break;
        gSaveBlock1Ptr->voidHolds[slot] = party[i].box;
        ZeroMonData(&party[i]);
        FlagSet(FLAG_VOID_TOOK_SOMEBODY);
    }
    CompactPartySlots();
    CalculatePlayerPartyCount();
}

void BossesRememberThisLoss(u16 trainerId)
{
    switch (trainerId)
    {
    case TRAINER_BOBS_SHADOW:
        TheVoidTakesThem();
        break;
    case TRAINER_WALLACE:
    case TRAINER_PHARAOH:
    case TRAINER_IMMORTAL:
    case TRAINER_CENTURION:
    case TRAINER_CONQUEROR:
        if (VarGet(VAR_NATHANIEL_WINS) < 999)
            VarSet(VAR_NATHANIEL_WINS, VarGet(VAR_NATHANIEL_WINS) + 1);
        break;
    }
}

// All the names he holds go to gStringVar1, three to a line, and how many there are to VAR_RESULT
u16 BufferWhoTheVoidHolds(void)
{
    u32 i, said = 0, count = HowManyDoesTheVoidHold();
    u8 *end = gStringVar1;
    u8 name[max(32, POKEMON_NAME_BUFFER_SIZE)];

    *end = EOS;
    for (i = 0; i < PARTY_SIZE; i++)
    {
        if (!IsHeld(i))
            continue;
        if (said != 0)
            end = StringCopy(end, (said + 1 == count) ? COMPOUND_STRING(" and ") : COMPOUND_STRING(", "));
        if (said == 3)
            end = StringCopy(end, COMPOUND_STRING("\n"));
        GetBoxMonData(&gSaveBlock1Ptr->voidHolds[i], MON_DATA_NICKNAME, name);
        StringGet_Nickname(name);
        end = StringCopy(end, name);
        said++;
    }
    return count;
}

// Everybody comes home: into the party while there is room, and then into the boxes. VAR_RESULT: 0 nobody was held, 1 all are with you, 2 some are in a box.
// Whoever fits nowhere stays where they are, and comes along the next time this is called
u16 TheVoidLetsGo(void)
{
    u32 i, j, result = 0;
    struct Pokemon mon;

    for (i = 0; i < PARTY_SIZE; i++)
    {
        if (!IsHeld(i))
            continue;
        BoxMonToMon(&gSaveBlock1Ptr->voidHolds[i], &mon);
        for (j = 0; j < PARTY_SIZE; j++)
        {
            if (GetMonData(&gParties[B_TRAINER_PLAYER][j], MON_DATA_SPECIES) == SPECIES_NONE)
                break;
        }
        if (j < PARTY_SIZE)
        {
            gParties[B_TRAINER_PLAYER][j] = mon;
            result = max(result, 1);
        }
        else
        {
            if (CopyMonToPC(&mon) == MON_CANT_GIVE)
                break;
            result = 2;
        }
        ZeroBoxMonData(&gSaveBlock1Ptr->voidHolds[i]);
    }
    CalculatePlayerPartyCount();
    return result;
}

// IVORY: the name of your first POKéMON (gStringVar1), its species (2), hours played (3). VAR_RESULT is FALSE if it never got a name
u16 IvoryReadsYourPartner(void)
{
    struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][0];
    u32 species = GetMonData(mon, MON_DATA_SPECIES_OR_EGG);

    GetMonData(mon, MON_DATA_NICKNAME, gStringVar1);
    StringGet_Nickname(gStringVar1);
    StringCopy(gStringVar2, GetSpeciesName(species));
    ConvertIntToDecimalStringN(gStringVar3, gSaveBlock2Ptr->playTimeHours, STR_CONV_MODE_LEFT_ALIGN, 3);
    return StringCompare(gStringVar1, gStringVar2) != 0;
}

// IVORY again: how often you have saved (gStringVar1), and how often a nurse has had to put your POKéMON back together (2)
void IvoryReadsYourFears(void)
{
    ConvertIntToDecimalStringN(gStringVar1, GetGameStat(GAME_STAT_SAVED_GAME), STR_CONV_MODE_LEFT_ALIGN, 5);
    ConvertIntToDecimalStringN(gStringVar2, GetGameStat(GAME_STAT_USED_POKECENTER), STR_CONV_MODE_LEFT_ALIGN, 5);
}
