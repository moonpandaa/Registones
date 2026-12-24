#include "global.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "evolution_scene.h"
#include "field_player_avatar.h"
#include "item.h"
#include "mail.h"
#include "main.h"
#include "malloc.h"
#include "mt_vor.h"
#include "overworld.h"
#include "palette.h"
#include "party_menu.h"
#include "pokemon.h"
#include "pokemon_storage_system.h"
#include "reload_save.h"
#include "script.h"
#include "string_util.h"
#include "constants/characters.h"
#include "constants/field_specials.h"
#include "constants/item.h"
#include "constants/maps.h"
#include "constants/rgb.h"
#include "constants/species.h"
#include "constants/vars.h"

// Registones: MT. VOR. The stone at the top asks what you would give up. It takes one POKéMON, for good.

// It has to be somebody you'd miss
#define GIFT_MIN_FRIENDSHIP 130

// The last battle is fought with three
#define GIFT_MIN_LEFT_BEHIND 3

extern const u8 LittlerootTown_ProfessorBirchsLab_EventScript_AfterCredits[];

static bool32 IsRegimon(enum Species species)
{
    return species >= SPECIES_REGIMON && species <= SPECIES_REGIREAL;
}

// Script use: special ChoosePartyMon; waitstate; special CheckGiftForTheStone
// VAR_RESULT is GIFT_*, STR_VAR_1 is the POKéMON's name
void CheckGiftForTheStone(void)
{
    u32 i, left = 0;
    struct Pokemon *mon;

    if (gSpecialVar_0x8004 >= PARTY_SIZE)
    {
        gSpecialVar_Result = GIFT_CANCELLED;
        return;
    }

    mon = &gParties[B_TRAINER_PLAYER][gSpecialVar_0x8004];
    GetMonNickname(mon, gStringVar1);

    for (i = 0; i < PARTY_SIZE; i++)
    {
        struct Pokemon *other = &gParties[B_TRAINER_PLAYER][i];

        if (i != gSpecialVar_0x8004 && GetMonData(other, MON_DATA_SANITY_HAS_SPECIES) && !GetMonData(other, MON_DATA_IS_EGG))
            left++;
    }

    if (GetMonData(mon, MON_DATA_IS_EGG))
        gSpecialVar_Result = GIFT_EGG;
    else if (IsRegimon(GetMonData(mon, MON_DATA_SPECIES)))
        gSpecialVar_Result = GIFT_REGIMON;
    else if (left < GIFT_MIN_LEFT_BEHIND)
        gSpecialVar_Result = GIFT_TOO_FEW_LEFT;
    else if (GetMonData(mon, MON_DATA_FRIENDSHIP) < GIFT_MIN_FRIENDSHIP)
        gSpecialVar_Result = GIFT_NOT_MISSED;
    else
        gSpecialVar_Result = GIFT_ACCEPTED;
}

static u32 GetUnevolvedRegimonSlot(void)
{
    u32 i;

    for (i = 0; i < PARTY_SIZE; i++)
    {
        struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][i];

        if (GetMonData(mon, MON_DATA_SPECIES) == SPECIES_REGIMON && !GetMonData(mon, MON_DATA_IS_EGG))
            return i;
    }
    return PARTY_SIZE;
}

// VAR_RESULT is LONELY_REGIMON_*: is there a REGIMON that never became anything, and is it here? STR_VAR_1 is its name
void FindUnevolvedRegimon(void)
{
    u32 box, slot = GetUnevolvedRegimonSlot();

    if (slot != PARTY_SIZE)
    {
        GetMonNickname(&gParties[B_TRAINER_PLAYER][slot], gStringVar1);
        gSpecialVar_Result = LONELY_REGIMON_HERE;
        return;
    }

    gSpecialVar_Result = LONELY_REGIMON_NONE;
    for (box = 0; box < TOTAL_BOXES_COUNT; box++)
    {
        for (slot = 0; slot < IN_BOX_COUNT; slot++)
        {
            if (GetBoxMonDataAt(box, slot, MON_DATA_SPECIES) == SPECIES_REGIMON)
            {
                GetBoxMonData(GetBoxedMonPtr(box, slot), MON_DATA_NICKNAME, gStringVar1);
                StringGet_Nickname(gStringVar1);
                gSpecialVar_Result = LONELY_REGIMON_IN_PC;
                return;
            }
        }
    }
}

// Script use: special RegimonBecomesRegisoul; waitstate. It comes back awake, whatever state it was in
void RegimonBecomesRegisoul(void)
{
    u32 hp, slot = GetUnevolvedRegimonSlot();
    struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][slot];

    if (slot == PARTY_SIZE)
    {
        ScriptContext_Enable();
        return;
    }

    hp = GetMonData(mon, MON_DATA_MAX_HP);
    SetMonData(mon, MON_DATA_HP, &hp);
    CleanupOverworldWindowsAndTilemaps();
    gCB2_AfterEvolution = CB2_ReturnToFieldContinueScript;
    BeginEvolutionSceneAtItsEnd(mon, SPECIES_REGISOUL, slot);
}

// The POKéMON in slot VAR_0x8004 is gone. Its name stays in the save file, and whatever it held goes back to the player.
void GiveUpChosenMon(void)
{
    struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][gSpecialVar_0x8004];
    enum Item item = GetMonData(mon, MON_DATA_HELD_ITEM);

    GetMonNickname(mon, gStringVar1);
    StringCopyN(gSaveBlock3Ptr->givenUpName, gStringVar1, POKEMON_NAME_LENGTH);
    gSaveBlock3Ptr->givenUpName[POKEMON_NAME_LENGTH] = EOS;
    gSaveBlock3Ptr->givenUpSpecies = GetMonData(mon, MON_DATA_SPECIES);

    if (ItemIsMail(item))
        TakeMailFromMon(mon);
    if (item != ITEM_NONE && !AddBagItem(item, 1))
        AddPCItem(item, 1);

    ZeroMonData(mon);
    CompactPartySlots();
    CalculatePlayerPartyCount();
}

// STR_VAR_1 is its name, VAR_RESULT is its species
void BufferGivenUpMon(void)
{
    if (gSaveBlock3Ptr->givenUpSpecies == SPECIES_NONE) // nobody was given up, so there is no name in the save
        gStringVar1[0] = EOS;
    else
        StringCopy(gStringVar1, gSaveBlock3Ptr->givenUpName);
    gSpecialVar_Result = gSaveBlock3Ptr->givenUpSpecies;
}

static void FieldCB_AfterCreditsScene(void)
{
    LockPlayerFieldControls();
    gObjectEvents[gPlayerAvatar.objectEventId].invisible = TRUE;
    BeginNormalPaletteFade(PALETTES_ALL, 0, 16, 16, RGB_BLACK);
    ScriptContext_SetupScript(LittlerootTown_ProfessorBirchsLab_EventScript_AfterCredits);
}

// The game was already saved in the HALL OF FAME, so nothing that happens in here is kept
void CB2_AfterCreditsScene(void)
{
    SetVBlankCallback(NULL);
    SetHBlankCallback(NULL);
    InitHeap(gHeap, HEAP_SIZE);
    VarSet(VAR_AFTER_CREDITS, 1);
    SetWarpDestination(MAP_GROUP(MAP_LITTLEROOT_TOWN_PROFESSOR_BIRCHS_LAB), MAP_NUM(MAP_LITTLEROOT_TOWN_PROFESSOR_BIRCHS_LAB), WARP_ID_NONE, 6, 7);
    WarpIntoMap();
    gFieldCallback = FieldCB_AfterCreditsScene;
    gFieldCallback2 = NULL;
    SetMainCallback2(CB2_LoadMap);
}

void EndAfterCreditsScene(void)
{
    SoftReset(RESET_ALL);
}
