#include "global.h"
#include "battle_theme.h"
#include "event_data.h"
#include "menu_theme.h"
#include "palette.h"
#include "constants/rgb.h"
#include "constants/vars.h"
#include "data/menu_colors.h"

// Registones: the menus wear the color of the theme you picked for your trainer card.
// Only what's listed here changes, so HP bars, types and the like keep the colors everybody knows.

#define C(i) (1 << (i))
#define C2(first, last) ((0xFFFF >> (15 - (last))) & (0xFFFF << (first)))

struct TintedColors
{
    u8 palette;
    u8 light; // out of 16, how much of its brightness is left
    u16 colors;
};

static const struct TintedColors sParty[] =
{
    {1, 10, C2(3, 5) | C2(11, 12)},
    {2, 10, C2(3, 5)},
    {3, 13, C2(4, 8)},
    {7, 14, C(0) | C2(4, 6)},
    {8, 14, C(0)},
    {9, 14, C(0)},
    {10, 14, C(0)},
};

static const struct TintedColors sBag[] =
{
    {0, 10, C2(6, 8) | C2(12, 13)},
    {1, 10, C2(12, 13)},
};

static const struct TintedColors sSummary[] =
{
    {0, 13, C2(7, 15)},
    {1, 13, C2(7, 11) | C2(14, 15)},
    {2, 13, C2(7, 9) | C2(11, 15)},
    {3, 13, C2(7, 15)},
    {4, 14, C2(2, 9)},
    {5, 14, C2(7, 15)},
};

static const struct TintedColors sPokedex[] =
{
    {0, 12, C2(12, 13)},
    {1, 12, C2(12, 13)},
    {3, 12, C2(12, 13)},
    {0, 16, C2(10, 11)},
    {1, 16, C2(10, 11)},
    {2, 16, C2(10, 11)},
    {3, 16, C2(10, 11)},
    {4, 16, C(10)},
    {5, 16, C2(10, 11)},
};

static const struct TintedColors sPokedexSearch[] =
{
    {0, 12, C2(8, 9) | C2(12, 13)},
    {1, 12, C2(8, 9) | C2(12, 13)},
    {2, 12, C(8) | C2(12, 13)},
    {3, 12, C(8) | C2(12, 13)},
};

static const struct TintedColors sPokenavHeader[] =
{
    {0, 11, C2(4, 6)},
};

static const struct TintedColors sPokenavOption[] =
{
    {0, 14, C2(4, 6)},
};

static const struct TintedColors sShop[] =
{
    {0, 14, C2(7, 8)},
};

static const struct TintedColors sStorage[] =
{
    {0, 13, C2(4, 5)},
    {0, 15, C2(8, 10)},
};

static const struct TintedColors sNaming[] =
{
    {0, 10, C2(12, 15)},
};

static const struct TintedColors sTopBar[] =
{
    {0, 14, C(15)},
};

static const struct TintedColors sWholeColor[] =
{
    {0, 12, C(0)},
};

#define TINT(list) {list, ARRAY_COUNT(list)}

static const struct
{
    const struct TintedColors *list;
    u32 count;
} sTints[MENU_TINT_COUNT] =
{
    [MENU_TINT_PARTY]          = TINT(sParty),
    [MENU_TINT_BAG]            = TINT(sBag),
    [MENU_TINT_SUMMARY]        = TINT(sSummary),
    [MENU_TINT_POKEDEX]        = TINT(sPokedex),
    [MENU_TINT_POKEDEX_SEARCH] = TINT(sPokedexSearch),
    [MENU_TINT_POKENAV_HEADER] = TINT(sPokenavHeader),
    [MENU_TINT_POKENAV_OPTION] = TINT(sPokenavOption),
    [MENU_TINT_SHOP]           = TINT(sShop),
    [MENU_TINT_STORAGE]        = TINT(sStorage),
    [MENU_TINT_NAMING]         = TINT(sNaming),
    [MENU_TINT_TOP_BAR]        = TINT(sTopBar),
    [MENU_TINT_WHOLE_COLOR]    = TINT(sWholeColor),
};

// The color of the menus, as light as you want it (0 to 31)
u16 GetMenuColor(u32 light)
{
    u32 theme = VarGet(VAR_CARD_THEME);

    return GetShadeOfColor(sMenuColors[theme < ARRAY_COUNT(sMenuColors) ? theme : 0], light);
}

// Call it right after the palettes of the menu were loaded, with the index of the first color
void TintMenu(enum MenuTint menu, u32 offset)
{
    u32 i, j;

    for (i = 0; i < sTints[menu].count; i++)
    {
        const struct TintedColors *tinted = &sTints[menu].list[i];

        for (j = 0; j < 16; j++)
        {
            u32 index = offset + tinted->palette * 16 + j;
            u16 before = gPlttBufferUnfaded[index];

            if (!(tinted->colors & C(j)))
                continue;
            gPlttBufferUnfaded[index] = GetMenuColor(GetLightOfColor(before) * tinted->light / 16);
            if (gPlttBufferFaded[index] == before)
                gPlttBufferFaded[index] = gPlttBufferUnfaded[index];
        }
    }
}
