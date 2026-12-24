#include "global.h"
#include "battle.h"
#include "battle_theme.h"
#include "data.h"
#include "graphics.h"
#include "palette.h"
#include "pokemon.h"
#include "sprite.h"
#include "talk.h"
#include "constants/battle.h"
#include "constants/rgb.h"
#include "constants/species.h"
#include "constants/trainers.h"

// Registones: the battle screen wears the colors of whoever you're facing. People have the colors of their text boxes,
// the REGIS those of their gems, and wild POKeMON those of the place they live in.

// The colors of graphics/battle_interface/textbox.png that change
enum
{
    TEXTBOX_FRAME = 3, // of the menus
    TEXTBOX_FRAME_LIGHT = 4,
    TEXTBOX_SHADOW = 6, // of the letters
    TEXTBOX_FRAME_DARK = 8,
    TEXTBOX_LINE = 9,
    TEXTBOX_BORDER_DARK = 11, // of the messages
    TEXTBOX_BORDER_LIGHT = 12,
    TEXTBOX_BORDER = 13,
    TEXTBOX_BORDER_MIDDLE = 14,
    TEXTBOX_FILL = 15,
};

// The colors of the health boxes that change
enum
{
    HEALTHBOX_PAPER = 2,
    HEALTHBOX_PAPER_SHADE = 3,
    HEALTHBOX_FRAME_LIGHT = 5,
    HEALTHBOX_FRAME = 6,
    HEALTHBOX_LINE = 7,
    HEALTHBOX_FRAME_DARK = 8,
};

extern const struct SpritePalette sSpritePalettes_HealthBoxHealthBar[2];

#define COLOR_HOUSE RGB(8, 13, 22)

static const struct
{
    u16 species;
    u16 color;
} sRegiColors[] =
{
    {SPECIES_REGIPOWER, RGB(20, 7, 27)},
    {SPECIES_REGISPACE, RGB(5, 13, 29)},
    {SPECIES_REGITIME,  RGB(6, 22, 9)},
    {SPECIES_REGIMIND,  RGB(28, 22, 3)},
    {SPECIES_REGISOUL,  RGB(29, 14, 2)},
    {SPECIES_REGIREAL,  RGB(26, 3, 6)},
};

static const struct
{
    u8 environment;
    u16 color;
} sPlaceColors[] =
{
    {BATTLE_ENVIRONMENT_GRASS,         RGB(9, 20, 8)},
    {BATTLE_ENVIRONMENT_LONG_GRASS,    RGB(5, 17, 8)},
    {BATTLE_ENVIRONMENT_FOREST,        RGB(5, 17, 8)},
    {BATTLE_ENVIRONMENT_ROUTE,         RGB(9, 20, 8)},
    {BATTLE_ENVIRONMENT_SAND,          RGB(24, 17, 7)},
    {BATTLE_ENVIRONMENT_BEACH,         RGB(6, 19, 23)},
    {BATTLE_ENVIRONMENT_UNDERWATER,    RGB(3, 10, 22)},
    {BATTLE_ENVIRONMENT_WATER,         RGB(6, 15, 27)},
    {BATTLE_ENVIRONMENT_POND,          RGB(6, 17, 25)},
    {BATTLE_ENVIRONMENT_MOUNTAIN,      RGB(20, 13, 7)},
    {BATTLE_ENVIRONMENT_CAVE,          RGB(16, 12, 10)},
    {BATTLE_ENVIRONMENT_ASH,           RGB(14, 13, 15)},
    {BATTLE_ENVIRONMENT_FIRE_MOUNTAIN, RGB(26, 9, 3)},
    {BATTLE_ENVIRONMENT_VOLCANO,       RGB(26, 9, 3)},
    {BATTLE_ENVIRONMENT_SPACE,         RGB(12, 8, 26)},
    {BATTLE_ENVIRONMENT_SILVAS_SPACE,  RGB(12, 8, 26)},
};

// Teams wear one color, whoever is in them
static const struct
{
    u16 trainerClass;
    u16 color;
} sTeamColors[] =
{
    {TRAINER_CLASS_TEAM_AQUA,   RGB(11, 8, 17)}, // all four are the BLACK HAND
    {TRAINER_CLASS_AQUA_ADMIN,  RGB(11, 8, 17)},
    {TRAINER_CLASS_TEAM_MAGMA,  RGB(11, 8, 17)},
    {TRAINER_CLASS_MAGMA_ADMIN, RGB(11, 8, 17)},
    {TRAINER_CLASS_LERNA,         RGB(4, 18, 17)}, // ABYSS
    {TRAINER_CLASS_ABYSS_OFFICER, RGB(4, 18, 17)},
};

// The color of today's battle
static u16 GetBattleColor(void)
{
    u32 i;
    enum Species species;

    if (HasAnyBattleFlags(BATTLE_TYPE_LINK | BATTLE_TYPE_RECORDED_LINK))
        return COLOR_HOUSE;
    if (HasAnyBattleFlags(BATTLE_TYPE_TRAINER))
    {
        for (i = 0; i < ARRAY_COUNT(sTeamColors); i++)
        {
            if (sTeamColors[i].trainerClass == GetTrainerClassFromId(TRAINER_BATTLE_PARAM.opponentA))
                return sTeamColors[i].color;
        }
        return *GetColorsOfPerson(GetTrainerNameFromId(TRAINER_BATTLE_PARAM.opponentA));
    }

    species = GetMonData(&gParties[B_TRAINER_OPPONENT_A][0], MON_DATA_SPECIES);
    for (i = 0; i < ARRAY_COUNT(sRegiColors); i++)
    {
        if (sRegiColors[i].species == species)
            return sRegiColors[i].color;
    }
    for (i = 0; i < ARRAY_COUNT(sPlaceColors); i++)
    {
        if (sPlaceColors[i].environment == gBattleEnvironment)
            return sPlaceColors[i].color;
    }
    return COLOR_HOUSE;
}

u32 GetLightOfColor(u16 color)
{
    return (GET_R(color) * 5 + GET_G(color) * 9 + GET_B(color) * 2) / 16;
}

static u16 Mix(u16 from, u16 to, s32 share) // out of 16
{
    s32 r = GET_R(from), g = GET_G(from), b = GET_B(from);

    return RGB2(r + ((s32)GET_R(to) - r) * share / 16, g + ((s32)GET_G(to) - g) * share / 16, b + ((s32)GET_B(to) - b) * share / 16);
}

// White letters have to stay easy to read on it
static u16 GetFill(u16 color)
{
    s32 light = GetLightOfColor(color);

    return light > 7 ? Mix(color, RGB_BLACK, 16 - 7 * 16 / light) : color;
}

static void LoadTextboxPaletteInColor(u16 color)
{
    u32 i;
    u16 palette[32];
    u16 fill = GetFill(color);

    // Somebody dark still needs a border that can be seen
    if (GetLightOfColor(color) < 8)
        color = Mix(color, RGB(24, 24, 26), 5);

    CpuCopy16(gBattleTextboxPalette, palette, sizeof(palette));
    for (i = 0; i < ARRAY_COUNT(palette); i += 16)
    {
        palette[i + TEXTBOX_FRAME] = Mix(color, RGB_BLACK, 3);
        palette[i + TEXTBOX_FRAME_LIGHT] = Mix(color, RGB_WHITE, 5);
        palette[i + TEXTBOX_FRAME_DARK] = Mix(color, RGB_BLACK, 7);
        palette[i + TEXTBOX_LINE] = Mix(color, RGB_BLACK, 11);
        palette[i + TEXTBOX_BORDER_DARK] = Mix(color, RGB_BLACK, 10);
        palette[i + TEXTBOX_BORDER_LIGHT] = Mix(color, RGB_WHITE, 5);
        palette[i + TEXTBOX_BORDER] = color;
        palette[i + TEXTBOX_BORDER_MIDDLE] = Mix(color, RGB_BLACK, 5);
    }
    palette[TEXTBOX_FILL] = fill;
    palette[TEXTBOX_SHADOW] = Mix(fill, RGB_BLACK, 9);
    LoadPalette(palette, BG_PLTT_ID(0), sizeof(palette));
}

void LoadBattleTextboxPalette(void)
{
    LoadTextboxPaletteInColor(GetBattleColor());
}

// For the same text box where there's no opponent
void LoadHouseTextboxPalette(void)
{
    LoadTextboxPaletteInColor(COLOR_HOUSE);
}

// The same color, but this light or dark
u16 GetShadeOfColor(u16 color, s32 goal)
{
    s32 light = max(1, GetLightOfColor(color));

    if (goal <= light)
        return Mix(RGB_BLACK, color, goal * 16 / light);
    return Mix(color, RGB_WHITE, (goal - light) * 16 / max(1, 31 - light));
}

// The frame around the menus is the one the player chose, but in the color of the battle
void TintBattleMenuFrame(u32 offset)
{
    u32 i;
    u16 palette[16];
    u16 color = GetBattleColor();

    CpuCopy16(&gPlttBufferUnfaded[offset], palette, sizeof(palette));
    for (i = 1; i < ARRAY_COUNT(palette); i++)
    {
        // The inside stays white
        if (GetLightOfColor(palette[i]) < 26)
            palette[i] = GetShadeOfColor(color, GetLightOfColor(palette[i]));
    }
    LoadPalette(palette, offset, sizeof(palette));
}

// Called instead of loading the health boxes' own palette
void LoadThemedHealthboxPalette(void)
{
    u16 colors[16];
    struct SpritePalette palette = {colors, sSpritePalettes_HealthBoxHealthBar[0].tag};
    u16 color = GetBattleColor();

    CpuCopy16(sSpritePalettes_HealthBoxHealthBar[0].data, colors, sizeof(colors));
    colors[HEALTHBOX_PAPER] = Mix(RGB(31, 31, 29), color, 1);
    colors[HEALTHBOX_PAPER_SHADE] = Mix(RGB(28, 28, 26), color, 3);
    colors[HEALTHBOX_FRAME_LIGHT] = Mix(color, RGB_WHITE, 4);
    colors[HEALTHBOX_FRAME] = Mix(color, RGB_BLACK, 3);
    colors[HEALTHBOX_FRAME_DARK] = Mix(color, RGB_BLACK, 6);
    colors[HEALTHBOX_LINE] = Mix(color, RGB_BLACK, 11);
    LoadSpritePalette(&palette);
}
