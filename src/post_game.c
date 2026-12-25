#include "global.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "fieldmap.h"
#include "follower_npc.h"
#include "post_game.h"
#include "random.h"
#include "sprite.h"
#include "string_util.h"
#include "strings.h"
#include "constants/characters.h"
#include "constants/event_object_movement.h"
#include "constants/field_specials.h"
#include "constants/flags.h"
#include "constants/vars.h"

// Registones: the story goes on after the credits.
// VAR_POST_GAME_STATE:
// 0 = the BROKEN GAUNTLET is still in your BAG
// 1 = DR. RICHARDS has it, and the six REGIS are awake where you first met them
// 2 = all six are in the lab (only while that scene plays)
// 3 = the stones have lent the gauntlet their light, and something is humming under the lab
// 4 = the hatch is open. JAMES comes along whenever you climb down, until 7
// 5 = the lights are on, and somebody knows you are there
// 6 = JAMES has said goodbye to the chair
// 7 = ARNIM is unplugged (only until the scene in the lab)
// 8 = the bunker is yours, and WADE is knocking on a door in SALEM CITY
// 9 = the school is empty
// 10 = KITTY came out of the wall
// 11 = you have been in STRIKE's steel school. WADE comes along whenever you go in, until 12
// 12 = STRIKE has said his last word (only until the scene in the real school)
// 13 = everybody is home

struct RegiHome
{
    u16 flag;
    u8 stone;
    const u8 *name;
    const u8 *place;
};

// In the order you first met them
static const struct RegiHome sRegiHomes[] =
{
    {FLAG_CAUGHT_REGIPOWER, STONE_GLOW_POWER,   COMPOUND_STRING("REGIPOWER: "), COMPOUND_STRING("MORROW CAVE")},
    {FLAG_CAUGHT_REGITIME,  STONE_GLOW_TIME,    COMPOUND_STRING("REGITIME: "),  COMPOUND_STRING("HOURGLASS RUINS")},
    {FLAG_CAUGHT_REGISPACE, STONE_GLOW_SPACE,   COMPOUND_STRING("REGISPACE: "), COMPOUND_STRING("ANCIENT TOMB")},
    {FLAG_CAUGHT_REGIMIND,  STONE_GLOW_MIND,    COMPOUND_STRING("REGIMIND: "),  COMPOUND_STRING("SHOAL CAVE")},
    {FLAG_CAUGHT_REGIREAL,  STONE_GLOW_REALITY, COMPOUND_STRING("REGIREAL: "),  COMPOUND_STRING("SEAFLOOR CAVERN")},
    {FLAG_CAUGHT_REGISOUL,  STONE_GLOW_SOUL,    COMPOUND_STRING("REGISOUL: "),  COMPOUND_STRING("MT. VOR")},
};

// The stones flew home, and the REGIS woke up around them
bool32 IsRegiBackHome(u32 stone)
{
    u32 i;

    if (VarGet(VAR_POST_GAME_STATE) == 0)
        return FALSE;

    for (i = 0; i < ARRAY_COUNT(sRegiHomes); i++)
    {
        if (sRegiHomes[i].stone == stone)
            return !FlagGet(sRegiHomes[i].flag);
    }
    return FALSE;
}

// The level cap for a CHAMPION. It goes up with every part of the post-game
u32 GetPostGameLevelCap(void)
{
    if (VarGet(VAR_POST_GAME_STATE) < 3)
        return 70;
    if (VarGet(VAR_POST_GAME_STATE) < 7)
        return 75;
    if (VarGet(VAR_POST_GAME_STATE) < 12)
        return 80;
    if (VarGet(VAR_POST_GAME_STATE) < 16)
        return 85;
    if (VarGet(VAR_POST_GAME_STATE) < 20)
        return 90;
    if (VarGet(VAR_POST_GAME_STATE) < 21)
        return 92;
    if (VarGet(VAR_POST_GAME_STATE) < 22)
        return 94;
    if (VarGet(VAR_POST_GAME_STATE) < 23)
        return 96;
    if (VarGet(VAR_POST_GAME_STATE) < 25)
        return 98;
    return 100;
}

// Script use: specialvar VAR_RESULT, CountCaughtRegis. STR_VAR_1 = how many came along, STR_VAR_2 = how many are still out there
u16 CountCaughtRegis(void)
{
    u32 i, count = 0;

    for (i = 0; i < ARRAY_COUNT(sRegiHomes); i++)
    {
        if (FlagGet(sRegiHomes[i].flag))
            count++;
    }
    ConvertIntToDecimalStringN(gStringVar1, count, STR_CONV_MODE_LEFT_ALIGN, 1);
    ConvertIntToDecimalStringN(gStringVar2, ARRAY_COUNT(sRegiHomes) - count, STR_CONV_MODE_LEFT_ALIGN, 1);
    return count;
}

bool32 AreAllRegisCaught(void)
{
    for (u32 i = 0; i < ARRAY_COUNT(sRegiHomes); i++)
    {
        if (!FlagGet(sRegiHomes[i].flag))
            return FALSE;
    }
    return TRUE;
}

// One of the six is home again, with everything that comes with it: the glow, the tracker in the lab, the fight.
// STR_VAR_1 = which one, STR_VAR_2 = where
void WakeRandomRegi(void)
{
    const struct RegiHome *home = &sRegiHomes[Random() % ARRAY_COUNT(sRegiHomes)];

    FlagClear(home->flag);
    StringCopy(gStringVar1, home->name);
    gStringVar1[StringLength(gStringVar1) - 2] = EOS; // without the colon
    StringCopy(gStringVar2, home->place);
}

// What the big machine in the lab shows: where each of the six is, two to a page
void BufferRegiTracker(void)
{
    static const u8 sText_WithYou[] = _("with you");
    static const u8 sText_NewLine[] = _("\n");
    static const u8 sText_NewPage[] = _("\p");
    u32 i;
    u8 *text = gStringVar4;

    for (i = 0; i < ARRAY_COUNT(sRegiHomes); i++)
    {
        if (i != 0)
            text = StringCopy(text, (i % 2 == 0) ? sText_NewPage : sText_NewLine);
        text = StringCopy(text, sRegiHomes[i].name);
        text = StringCopy(text, FlagGet(sRegiHomes[i].flag) ? sText_WithYou : sRegiHomes[i].place);
    }
}

// Script use: setvar VAR_0x8004, <how many stones shine>; setvar VAR_0x8005, <the gauntlet's local id>; special SetGauntletStones
void SetGauntletStones(void)
{
    u32 objectId = GetObjectEventIdByLocalId(gSpecialVar_0x8005);

    if (objectId < OBJECT_EVENTS_COUNT)
        StartSpriteAnim(&gSprites[gObjectEvents[objectId].spriteId], ANIM_GAUNTLET_STONES + gSpecialVar_0x8004);
}

struct BunkerBlock
{
    u8 x;
    u8 y;
    u16 metatile; // with the collision bits
};

// The lever is up, and a shutter is in front of the stairs
static const struct BunkerBlock sBlocks_LightsOff[] =
{
    {27, 12, 0x63E}, {28, 12, 0x63F}, {29, 12, 0x640}, {12, 13, 0x641}, {27, 13, 0x642}, {28, 13, 0x643},
    {29, 13, 0x644}, {27, 14, 0x211}, {28, 14, 0x211}, {29, 14, 0x211}, {27, 15, 0x215}, {28, 15, 0x215},
    {29, 15, 0x215}, {27, 16, 0x215}, {28, 16, 0x215},
};

// The mission board
static const struct BunkerBlock sBlocks_MissionBoard[] =
{
    {6, 2, 0x645}, {7, 2, 0x646}, {8, 2, 0x647}, {6, 3, 0x648}, {7, 3, 0x649}, {8, 3, 0x64A},
};

// What is left of the chair
static const struct BunkerBlock sBlocks_BrokenChair[] =
{
    {9, 15, 0x67D}, {10, 15, 0x67E}, {9, 16, 0x67F}, {10, 16, 0x680},
};

// Every tape stands still
static const struct BunkerBlock sBlocks_Unplugged[] =
{
    {8, 3, 0x6CE}, {9, 3, 0x6CF}, {10, 3, 0x6D0}, {11, 3, 0x6D1}, {12, 3, 0x6D2}, {13, 3, 0x6D3},
    {14, 3, 0x6D4}, {3, 4, 0x6D5}, {4, 4, 0x62A}, {5, 4, 0x6D6}, {6, 4, 0x628}, {7, 4, 0x6D5},
    {8, 4, 0x6D7}, {9, 4, 0x6D8}, {10, 4, 0x6D9}, {11, 4, 0x6DA}, {12, 4, 0x6DB}, {13, 4, 0x6DC},
    {14, 4, 0x6DD}, {15, 4, 0x628}, {16, 4, 0x629}, {17, 4, 0x62A}, {18, 4, 0x6DE}, {19, 4, 0x6DF},
    {3, 5, 0x6E0}, {4, 5, 0x62D}, {5, 5, 0x6E1}, {6, 5, 0x62B}, {7, 5, 0x6E0}, {8, 5, 0x6E2},
    {9, 5, 0x6E3}, {10, 5, 0x6E4}, {11, 5, 0x6E5}, {12, 5, 0x6E6}, {13, 5, 0x6E7}, {14, 5, 0x6E8},
    {15, 5, 0x62B}, {16, 5, 0x62C}, {17, 5, 0x62D}, {18, 5, 0x6E9}, {19, 5, 0x6EA}, {8, 6, 0x6EB},
    {9, 6, 0x6EC}, {10, 6, 0x6ED}, {11, 6, 0x6EE}, {12, 6, 0x6EF}, {13, 6, 0x6F0}, {14, 6, 0x6F1},
    {4, 8, 0x6F2}, {5, 8, 0x6F3}, {6, 8, 0x6F4}, {16, 8, 0x6F5}, {17, 8, 0x6F6}, {18, 8, 0x6F3},
    {4, 9, 0x6F7}, {5, 9, 0x6F8}, {6, 9, 0x6F9}, {16, 9, 0x6FA}, {17, 9, 0x6FB}, {18, 9, 0x6F8},
    {4, 12, 0x6F2}, {5, 12, 0x6FC}, {6, 12, 0x6FD}, {16, 12, 0x6FE}, {17, 12, 0x6F2}, {18, 12, 0x6F3},
    {4, 13, 0x6F7}, {5, 13, 0x6FF}, {6, 13, 0x700}, {16, 13, 0x701}, {17, 13, 0x6F7}, {18, 13, 0x6F8},
};

// Script use: setvar VAR_0x8004, <BUNKER_BLOCKS_...>; special SetBunkerBlocks. Needs special DrawWholeMapView after it when the map is on screen
void SetBunkerBlocks(void)
{
    static const struct
    {
        const struct BunkerBlock *blocks;
        u32 count;
    } sChanges[] =
    {
        [BUNKER_BLOCKS_LIGHTS_OFF]    = {sBlocks_LightsOff, ARRAY_COUNT(sBlocks_LightsOff)},
        [BUNKER_BLOCKS_MISSION_BOARD] = {sBlocks_MissionBoard, ARRAY_COUNT(sBlocks_MissionBoard)},
        [BUNKER_BLOCKS_BROKEN_CHAIR]  = {sBlocks_BrokenChair, ARRAY_COUNT(sBlocks_BrokenChair)},
        [BUNKER_BLOCKS_UNPLUGGED]     = {sBlocks_Unplugged, ARRAY_COUNT(sBlocks_Unplugged)},
    };
    u32 i;

    if (gSpecialVar_0x8004 == BUNKER_BLOCKS_LIGHTS_ON)
    {
        // Back to how the room was drawn
        for (i = 0; i < ARRAY_COUNT(sBlocks_LightsOff); i++)
        {
            u32 x = sBlocks_LightsOff[i].x, y = sBlocks_LightsOff[i].y;
            MapGridSetMetatileEntryAt(x + MAP_OFFSET, y + MAP_OFFSET, gMapHeader.mapLayout->map[x + y * gMapHeader.mapLayout->width]);
        }
        return;
    }
    for (i = 0; i < sChanges[gSpecialVar_0x8004].count; i++)
    {
        const struct BunkerBlock *block = &sChanges[gSpecialVar_0x8004].blocks[i];
        MapGridSetMetatileIdAt(block->x + MAP_OFFSET, block->y + MAP_OFFSET, block->metatile);
    }
}

// Script use: setvar VAR_0x8004, <ARNIM_FACE_...>; setvar VAR_0x8005, <the screen's local id>; special SetArnimFace
void SetArnimFace(void)
{
    u32 objectId = GetObjectEventIdByLocalId(gSpecialVar_0x8005);

    if (objectId < OBJECT_EVENTS_COUNT)
    {
        struct Sprite *sprite = &gSprites[gObjectEvents[objectId].spriteId];

        StartSpriteAnim(sprite, ANIM_ARNIM_FACE + gSpecialVar_0x8004);
        sprite->animPaused = FALSE; // he keeps moving while a script has everybody else standing still
    }
}

// Script use, in a map's OnTransition: whoever was walking with you isn't anymore
void LeaveCompanionBehind(void)
{
    ClearFollowerNPCData();
}

// STRIKE's men were here
static const struct BunkerBlock sBlocks_EmptySchool[] =
{
    {29, 2, 0x6A8}, {30, 2, 0x6A9}, {29, 3, 0x6AA}, {30, 3, 0x6AB}, {14, 12, 0x6AC}, {14, 13, 0x6AD},
    {14, 14, 0x2AE}, {4, 18, 0x6AF}, {7, 18, 0x6B0}, {27, 18, 0x6B1}, {28, 18, 0x6B2}, {30, 18, 0x6B3},
    {4, 19, 0x6B4}, {7, 19, 0x6B5}, {7, 20, 0x6B0}, {9, 20, 0x6B0}, {7, 21, 0x6B5}, {9, 21, 0x6B5},
};

// The gate is up
static const struct BunkerBlock sBlocks_GateOpen[] =
{
    {16, 11, 0x2A4}, {17, 11, 0x2A5}, {18, 11, 0x2A6}, {19, 11, 0x2A7}, {16, 12, 0x2A8}, {17, 12, 0x231},
    {18, 12, 0x225}, {19, 12, 0x2A9},
};

// BOBBY had an idea about the steam
static const struct BunkerBlock sBlocks_SteamGone[] =
{
    {17, 6, 0x2AA}, {18, 6, 0x2AB}, {19, 6, 0x2AC}, {17, 7, 0x2AD}, {18, 7, 0x2AE}, {19, 7, 0x2AF},
};

// Somebody said the magic word (the steam is gone here too)
static const struct BunkerBlock sBlocks_VaultOpen[] =
{
    {17, 4, 0x6B0}, {18, 4, 0x6B1}, {19, 4, 0x6B2}, {17, 5, 0x6B3}, {18, 5, 0x2B4}, {19, 5, 0x6B5},
    {17, 6, 0x2AA}, {18, 6, 0x2AB}, {19, 6, 0x2AC}, {17, 7, 0x2AD}, {18, 7, 0x2AE}, {19, 7, 0x2AF},
};

// What is left of the loudspeaker
static const struct BunkerBlock sBlocks_LoudspeakerBroken[] =
{
    {16, 5, 0x6B6},
};

// The freezer is open
static const struct BunkerBlock sBlocks_FreezerOpen[] =
{
    {25, 13, 0x6B7}, {26, 13, 0x6B8}, {25, 14, 0x6B9}, {26, 14, 0x6BA},
};

// LOGAN's door
static const struct BunkerBlock sBlocks_WayOut[] =
{
    {17, 22, 0x2BB}, {18, 22, 0x2BC}, {17, 23, 0x6BD}, {18, 23, 0x6BE},
};

// Every light on the wall is out
static const struct BunkerBlock sBlocks_MachineOff[] =
{
    {7, 1, 0x728}, {11, 1, 0x729}, {6, 2, 0x72A}, {7, 2, 0x72B}, {12, 2, 0x72C}, {13, 2, 0x72D},
    {15, 2, 0x72E}, {4, 3, 0x72F}, {5, 3, 0x730}, {7, 3, 0x731}, {8, 3, 0x732}, {9, 3, 0x733},
    {12, 3, 0x734}, {15, 3, 0x735}, {16, 3, 0x736}, {3, 4, 0x737}, {4, 4, 0x738}, {7, 4, 0x739},
    {14, 4, 0x73A}, {16, 4, 0x73B}, {3, 5, 0x73C}, {14, 5, 0x73D}, {17, 5, 0x73E}, {2, 6, 0x73F},
    {3, 6, 0x740}, {5, 6, 0x741}, {7, 6, 0x742}, {8, 6, 0x743}, {9, 6, 0x744}, {11, 6, 0x745},
    {12, 6, 0x746}, {13, 6, 0x747}, {14, 6, 0x748}, {15, 6, 0x749}, {16, 6, 0x74A}, {17, 6, 0x74B},
    {2, 7, 0x74C}, {3, 7, 0x74D}, {5, 7, 0x74E}, {8, 7, 0x74F}, {9, 7, 0x750}, {10, 7, 0x751},
    {11, 7, 0x752}, {12, 7, 0x753}, {3, 8, 0x754}, {5, 8, 0x755}, {16, 8, 0x756}, {2, 9, 0x757},
    {4, 9, 0x758}, {17, 9, 0x694}, {17, 10, 0x759}, {18, 10, 0x75A}, {3, 11, 0x75B}, {4, 11, 0x75C},
    {17, 11, 0x75D}, {18, 11, 0x75E}, {3, 12, 0x75F}, {4, 12, 0x760}, {16, 12, 0x761}, {17, 12, 0x762},
    {3, 13, 0x763}, {6, 13, 0x764}, {7, 13, 0x765}, {14, 13, 0x766}, {4, 14, 0x767}, {5, 14, 0x768},
    {7, 14, 0x769}, {15, 14, 0x76A}, {6, 15, 0x76B}, {8, 15, 0x76C}, {14, 16, 0x76D},
};

// Script use: setvar VAR_0x8004, <SCHOOL_BLOCKS_...>; special SetSchoolBlocks. Needs special DrawWholeMapView after it when the map is on screen
void SetSchoolBlocks(void)
{
    static const struct
    {
        const struct BunkerBlock *blocks;
        u32 count;
    } sChanges[] =
    {
        [SCHOOL_BLOCKS_EMPTY_SCHOOL]       = {sBlocks_EmptySchool, ARRAY_COUNT(sBlocks_EmptySchool)},
        [SCHOOL_BLOCKS_GATE_OPEN]          = {sBlocks_GateOpen, ARRAY_COUNT(sBlocks_GateOpen)},
        [SCHOOL_BLOCKS_STEAM_GONE]         = {sBlocks_SteamGone, ARRAY_COUNT(sBlocks_SteamGone)},
        [SCHOOL_BLOCKS_VAULT_OPEN]         = {sBlocks_VaultOpen, ARRAY_COUNT(sBlocks_VaultOpen)},
        [SCHOOL_BLOCKS_LOUDSPEAKER_BROKEN] = {sBlocks_LoudspeakerBroken, ARRAY_COUNT(sBlocks_LoudspeakerBroken)},
        [SCHOOL_BLOCKS_FREEZER_OPEN]       = {sBlocks_FreezerOpen, ARRAY_COUNT(sBlocks_FreezerOpen)},
        [SCHOOL_BLOCKS_WAY_OUT]            = {sBlocks_WayOut, ARRAY_COUNT(sBlocks_WayOut)},
        [SCHOOL_BLOCKS_MACHINE_OFF]        = {sBlocks_MachineOff, ARRAY_COUNT(sBlocks_MachineOff)},
    };
    u32 i;

    for (i = 0; i < sChanges[gSpecialVar_0x8004].count; i++)
    {
        const struct BunkerBlock *block = &sChanges[gSpecialVar_0x8004].blocks[i];
        MapGridSetMetatileIdAt(block->x + MAP_OFFSET, block->y + MAP_OFFSET, block->metatile);
    }
}

// Script use: setvar VAR_0x8005, <local id>; special KeepMoving. That object's own animation goes on while a script has everybody else standing still
void KeepMoving(void)
{
    u32 objectId = GetObjectEventIdByLocalId(gSpecialVar_0x8005);

    if (objectId < OBJECT_EVENTS_COUNT)
        gSprites[gObjectEvents[objectId].spriteId].animPaused = FALSE;
}

// Registones: the first POKéMON in the party that could melt something, its name in STR_VAR_1. PARTY_SIZE if nobody can
u16 WhoIsWarm(void)
{
    u32 i, species;

    for (i = 0; i < PARTY_SIZE; i++)
    {
        species = GetMonData(&gParties[B_TRAINER_PLAYER][i], MON_DATA_SPECIES_OR_EGG);
        if (species == SPECIES_NONE || species == SPECIES_EGG || GetMonData(&gParties[B_TRAINER_PLAYER][i], MON_DATA_HP) == 0)
            continue;
        if (GetSpeciesType(species, 0) == TYPE_FIRE || GetSpeciesType(species, 1) == TYPE_FIRE)
        {
            GetMonData(&gParties[B_TRAINER_PLAYER][i], MON_DATA_NICKNAME, gStringVar1);
            StringGet_Nickname(gStringVar1);
            return i;
        }
    }
    return PARTY_SIZE;
}

// Script use: setvar VAR_0x8004, <party slot>; specialvar VAR_RESULT, BringOutHiddenGift
// STR_VAR_1 = the POKeMON, STR_VAR_2 = its ability from now on
u16 BringOutHiddenGift(void)
{
    struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][gSpecialVar_0x8004];
    enum Species species = GetMonData(mon, MON_DATA_SPECIES);
    enum Ability hidden = gSpeciesInfo[species].abilities[NUM_NORMAL_ABILITY_SLOTS];
    u32 abilityNum = NUM_NORMAL_ABILITY_SLOTS;

    if (GetMonData(mon, MON_DATA_IS_EGG))
        return HIDDEN_GIFT_EGG;
    GetMonData(mon, MON_DATA_NICKNAME, gStringVar1);
    StringGet_Nickname(gStringVar1);
    if (hidden == ABILITY_NONE)
        return HIDDEN_GIFT_NONE;
    StringCopy(gStringVar2, gAbilitiesInfo[hidden].name);
    if (GetMonAbility(mon) == hidden)
        return HIDDEN_GIFT_ALREADY;
    SetMonData(mon, MON_DATA_ABILITY_NUM, &abilityNum);
    CalculateMonStats(mon);
    return HIDDEN_GIFT_DONE;
}
