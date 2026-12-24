#include "global.h"
#include "event_data.h"
#include "field_name_box.h"
#include "m4a.h"
#include "main.h"
#include "match_call.h"
#include "menu.h"
#include "menu_theme.h"
#include "palette.h"
#include "sound.h"
#include "string_util.h"
#include "talk.h"
#include "text_window.h"
#include "text.h"
#include "constants/rgb.h"
#include "constants/songs.h"
#include "constants/speaker_names.h"

// People talking in the field and on the phone. The scripts write "NAME: words";
// here the name comes off the page and goes on a tag above the box, the outline takes
// that person's color, and the letters make a faint sound.
// A page without a name belongs to whoever was talking. {NARRATOR} takes the tag away.

#define TALK_NAME_MAX    16
#define TALK_LETTER_GAP  5  // frames between two letter sounds

struct TalkColor
{
    const u8 *name;
    u16 colors[3]; // outline, inner line, name tag
};

#include "data/talk_colors.h"

static EWRAM_DATA u8 sTalkName[TALK_NAME_MAX + 1] = {0};
static EWRAM_DATA bool8 sTalkOn = FALSE;
static EWRAM_DATA bool8 sTalkHasSpeaker = FALSE;
static EWRAM_DATA s8 sTalkPitch = 0;
static EWRAM_DATA u32 sTalkLastSound = 0;

// "NAME: " in capitals that aren't a person
static const u8 *const sNotPeople[] =
{
    COMPOUND_STRING("YOUR PC STATUS"),
    COMPOUND_STRING("ERROR 404"),
    COMPOUND_STRING("ROOFTOP SQUARE"),
    COMPOUND_STRING("ROOFTOP"),
    COMPOUND_STRING("POWDER QTY"),
    COMPOUND_STRING("WINNING TRAINERS"),
    COMPOUND_STRING("TO"),
    COMPOUND_STRING("P.S."),
};

static bool32 IsNameCharacter(u32 c)
{
    return (c >= CHAR_A && c <= CHAR_Z) || (c >= CHAR_0 && c <= CHAR_9)
        || c == CHAR_SPACE || c == CHAR_PERIOD || c == CHAR_QUESTION_MARK || c == CHAR_HYPHEN
        || c == CHAR_SGL_QUOTE_RIGHT || c == CHAR_E_ACUTE;
}

// How long "NAME:" is at the start of a page, with the space or new line behind it. 0 if nobody is named.
static u32 GetNameLength(const u8 *str, u8 *name)
{
    u32 i;
    u32 playerLength = StringLength(gSaveBlock2Ptr->playerName);
    bool32 isPlayer = playerLength != 0 && str[playerLength] == CHAR_COLON
                   && !StringCompareN(str, gSaveBlock2Ptr->playerName, playerLength);

    for (i = 0; str[i] != CHAR_COLON; i++)
    {
        if (i >= TALK_NAME_MAX || (!IsNameCharacter(str[i]) && !(isPlayer && i < playerLength)))
            return 0;
        name[i] = str[i];
    }
    if (i == 0 || (str[i + 1] != CHAR_SPACE && str[i + 1] != CHAR_NEWLINE))
        return 0;
    name[i] = EOS;

    for (u32 j = 0; j < ARRAY_COUNT(sNotPeople); j++)
    {
        if (!StringCompare(name, sNotPeople[j]))
            return 0;
    }
    return i + 2;
}

static u32 HashName(const u8 *name)
{
    u32 hash = 0;

    while (*name != EOS)
        hash = hash * 31 + *name++;
    return hash ^ (hash >> 7);
}

const u16 *GetColorsOfPerson(const u8 *name)
{
    for (u32 i = 0; i < ARRAY_COUNT(sTalkColors); i++)
    {
        if (!StringCompare(name, sTalkColors[i].name))
            return sTalkColors[i].colors;
    }
    return sTalkColorsOther[HashName(name) % ARRAY_COUNT(sTalkColorsOther)];
}

// The name tag and other windows are printed by the same printer
static bool32 Talk_IsPage(const u8 *str)
{
    return sTalkOn && str >= gStringVar4 && str < gStringVar4 + 0x3E8;
}

void Talk_EndPage(const u8 *str)
{
    if (Talk_IsPage(str))
        sTalkOn = FALSE;
}

void Talk_End(void)
{
    sTalkOn = FALSE;
}

// Before anybody says who they are
void LoadPhoneColors(void)
{
    u16 colors[] = {GetMenuColor(13), GetMenuColor(19)};

    LoadPalette(colors, BG_PLTT_ID(14) + 4, sizeof(colors));
}

// The outline is the only part of the box's palette that changes
void Talk_LoadColors(void)
{
    bool32 onPhone = IsMatchCallTaskActive();
    const u16 *colors;

    if (!sTalkHasSpeaker)
    {
        if (onPhone)
            LoadPhoneColors();
        else
            LoadPalette(GetOverworldTextboxPalettePtr() + 13, BG_PLTT_ID(DLG_WINDOW_PALETTE_NUM) + 13, PLTT_SIZEOF(3));
        return;
    }

    colors = GetColorsOfPerson(sTalkName);
    if (onPhone)
        LoadPalette(colors, BG_PLTT_ID(14) + 4, PLTT_SIZEOF(2));
    else
        LoadPalette(colors, BG_PLTT_ID(DLG_WINDOW_PALETTE_NUM) + 13, PLTT_SIZEOF(3));
}

static void SetName(const u8 *name)
{
    sTalkHasSpeaker = (name != NULL);
    if (name == NULL)
        return;
    if (name != sTalkName)
        StringCopyN(sTalkName, name, TALK_NAME_MAX);
    sTalkName[TALK_NAME_MAX] = EOS;
    sTalkPitch = (HashName(sTalkName) % 5) - 1;
}

// Reads who is talking off the front of a page and returns where the words start
static const u8 *ReadSpeaker(const u8 *str, bool32 *changed)
{
    u8 name[TALK_NAME_MAX + 1];
    u32 length;

    *changed = FALSE;
    if (str[0] == EXT_CTRL_CODE_BEGIN && str[1] == EXT_CTRL_CODE_SPEAKER)
    {
        *changed = sTalkHasSpeaker || str[2] != 0;
        SetName(str[2] < SP_NAME_COUNT ? gSpeakerNamesTable[str[2]] : NULL);
        return str + 3;
    }

    length = GetNameLength(str, name);
    if (length != 0)
    {
        *changed = !sTalkHasSpeaker || StringCompare(name, sTalkName);
        SetName(name);
    }
    return str + length;
}

// A new message, already in gStringVar4 with everything filled in
void Talk_Begin(u8 *str)
{
    bool32 changed;
    const u8 *words;

    sTalkOn = TRUE;
    sTalkHasSpeaker = FALSE;
    words = ReadSpeaker(str, &changed);
    if (words != str)
        StringCopy(str, words);
    gSpeakerName = sTalkHasSpeaker ? sTalkName : NULL;
}

static void ShowSpeaker(void)
{
    Talk_LoadColors();
    TrySpawnAndShowNamebox(sTalkHasSpeaker ? sTalkName : NULL, NAME_BOX_BASE_TILE_NUM);
}

void Talk_SetSpeaker(const u8 *name)
{
    SetName(name);
    ShowSpeaker();
}

const u8 *Talk_NextPage(const u8 *str)
{
    bool32 changed;

    if (!Talk_IsPage(str))
        return str;
    str = ReadSpeaker(str, &changed);
    if (changed)
        ShowSpeaker();
    return str;
}

void Talk_Letter(const u8 *str, u32 character)
{
    // Each letter hops to one of a few notes that go well together, so people babble instead of tick
    static const s16 sKeys[] = {0, 2 * 256, -3 * 256, 4 * 256, 0, 2 * 256, -3 * 256};

    if (!Talk_IsPage(str) || character == CHAR_SPACE || character == CHAR_ELLIPSIS || IsPlayerTextSpeedInstant())
        return;
    if (gMain.vblankCounter1 - sTalkLastSound < TALK_LETTER_GAP)
        return;
    // Rain and thunder use the same player, and they were there first
    if ((gMPlayInfo_SE3.status & MUSICPLAYER_STATUS_TRACK) && !(gMPlayInfo_SE3.status & MUSICPLAYER_STATUS_PAUSE)
     && gMPlayInfo_SE3.songHeader != gSongTable[MUS_RS_TALK].header)
        return;

    sTalkLastSound = gMain.vblankCounter1;
    m4aSongNumStart(MUS_RS_TALK);
    m4aMPlayImmInit(&gMPlayInfo_SE3);
    m4aMPlayPitchControl(&gMPlayInfo_SE3, TRACKS_ALL, (sTalkHasSpeaker ? sTalkPitch : 0) * 256 + sKeys[character % ARRAY_COUNT(sKeys)]);
}
