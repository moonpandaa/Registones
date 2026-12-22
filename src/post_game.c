#include "global.h"
#include "event_data.h"
#include "event_object_movement.h"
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
    return 75;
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
