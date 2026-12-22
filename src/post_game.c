#include "global.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "fieldmap.h"
#include "follower_npc.h"
#include "post_game.h"
#include "sprite.h"
#include "string_util.h"
#include "strings.h"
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
// 8 = the bunker is yours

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
    return 80;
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
