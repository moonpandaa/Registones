#include "global.h"
#include "daycare.h"
#include "event_data.h"
#include "mail.h"
#include "party_menu.h"
#include "pokemon.h"
#include "pokemon_storage_system.h"
#include "signature_lessons.h"
#include "string_util.h"
#include "constants/field_specials.h"
#include "constants/party_menu.h"

// After the story, the HEADMASTER keeps a POKéMON for a while and teaches it the ability
// that until then only a boss's POKéMON had. See src/data/signature_abilities.h

#define LESSON_STEPS 1000

static const struct
{
    enum Ability ability;
    const u8 *boss;
} sLessons[] =
{
    {ABILITY_PHOTO_REFLEX, COMPOUND_STRING("MASTERS")},
    {ABILITY_KINETIC_FUR,  COMPOUND_STRING("ERIK")},
    {ABILITY_SAND_BODY,    COMPOUND_STRING("FLINT")},
    {ABILITY_SYMBIOTE,     COMPOUND_STRING("EDDY")},
    {ABILITY_EXTRA_ARMS,   COMPOUND_STRING("OTTO")},
    {ABILITY_SKULL_TERROR, COMPOUND_STRING("SCHMIDT")},
    {ABILITY_CHAOS_HEX,    COMPOUND_STRING("SCARLET")},
    {ABILITY_POLARITY,     COMPOUND_STRING("MAGNUS")},
    {ABILITY_UNSTOPPABLE,  COMPOUND_STRING("CAIN")},
    {ABILITY_DEATHS_DUE,   COMPOUND_STRING("HELA")},
    {ABILITY_FITTEST,      COMPOUND_STRING("ARMAGEDDON")},
    {ABILITY_ADAPTIVE,     COMPOUND_STRING("ROTRON")},
    {ABILITY_BEDROCK,      COMPOUND_STRING("ONYX")},
    {ABILITY_GLAIVE_EDGE,  COMPOUND_STRING("CORBYS")},
    {ABILITY_TRUE_SPEAR,   COMPOUND_STRING("PROXY")},
    {ABILITY_REBUILD,      COMPOUND_STRING("NUCLEA")},
    {ABILITY_TELEKINETIC,  COMPOUND_STRING("IVORY")},
    {ABILITY_ADAMANTIUM,   COMPOUND_STRING("STRIKE")},
};

// STR_VAR_1 = the POKéMON, STR_VAR_2 = the ability, STR_VAR_3 = whose ability it is
static bool32 BufferLesson(struct BoxPokemon *mon)
{
    enum Ability ability = GetSignatureAbility(GetBoxMonData(mon, MON_DATA_SPECIES));

    GetBoxMonNickname(mon, gStringVar1);
    for (u32 i = 0; i < ARRAY_COUNT(sLessons); i++)
    {
        if (sLessons[i].ability == ability)
        {
            StringCopy(gStringVar2, gAbilitiesInfo[ability].name);
            StringCopy(gStringVar3, sLessons[i].boss);
            return TRUE;
        }
    }
    return FALSE;
}

// Script use, after special ChoosePartyMon: can the POKéMON in VAR_0x8004 stay for a lesson?
u16 CheckPupil(void)
{
    struct Pokemon *mon;

    if (gSpecialVar_0x8004 >= PARTY_SIZE)
        return PUPIL_CANCELLED;
    mon = &gParties[B_TRAINER_PLAYER][gSpecialVar_0x8004];
    if (GetMonData(mon, MON_DATA_IS_EGG))
        return PUPIL_EGG;
    if (!BufferLesson(&mon->box))
        return GetSignatureAbility(GetMonData(mon, MON_DATA_SPECIES)) == ABILITY_NONE ? PUPIL_NO_LESSON : PUPIL_FORBIDDEN;
    if (GetMonData(mon, MON_DATA_ABILITY_NUM) == SIGNATURE_ABILITY_SLOT)
        return PUPIL_ALREADY_KNOWS;
    if (MonHasMail(mon))
        return PUPIL_MAIL;
    if (CountPartyAliveNonEggMonsExcept(gSpecialVar_0x8004) == 0)
        return PUPIL_LAST_ONE;
    return PUPIL_ACCEPTED;
}

void LeavePupil(void)
{
    struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][gSpecialVar_0x8004];

    gSaveBlock3Ptr->pupil = mon->box;
    gSaveBlock3Ptr->pupilSteps = 0;
    ZeroMonData(mon);
    CompactPartySlots();
    CalculatePlayerPartyCount();
}

void CountLessonStep(void)
{
    if (gSaveBlock3Ptr->pupilSteps < LESSON_STEPS)
        gSaveBlock3Ptr->pupilSteps++;
}

u16 GetLessonState(void)
{
    if (!GetBoxMonData(&gSaveBlock3Ptr->pupil, MON_DATA_SANITY_HAS_SPECIES))
        return LESSON_NOBODY;
    BufferLesson(&gSaveBlock3Ptr->pupil);
    if (gSaveBlock3Ptr->pupilSteps >= LESSON_STEPS)
        return LESSON_FINISHED;
    return gSaveBlock3Ptr->pupilSteps >= LESSON_STEPS / 2 ? LESSON_HALFWAY : LESSON_STARTED;
}

// The party must have room. Before the lesson is over, the POKéMON comes back as it was
void TakePupilBack(void)
{
    struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][PARTY_SIZE - 1];
    u32 abilityNum = SIGNATURE_ABILITY_SLOT;

    BoxMonToMon(&gSaveBlock3Ptr->pupil, mon);
    if (gSaveBlock3Ptr->pupilSteps >= LESSON_STEPS)
        SetMonData(mon, MON_DATA_ABILITY_NUM, &abilityNum);
    CalculateMonStats(mon);
    ResetPupil();
    CompactPartySlots();
    CalculatePlayerPartyCount();
}

void ResetPupil(void)
{
    ZeroBoxMonData(&gSaveBlock3Ptr->pupil);
    gSaveBlock3Ptr->pupilSteps = 0;
}
