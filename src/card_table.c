#include "global.h"
#include "bg.h"
#include "card_table.h"
#include "coins.h"
#include "decompress.h"
#include "event_data.h"
#include "gpu_regs.h"
#include "international_string_util.h"
#include "main.h"
#include "malloc.h"
#include "menu.h"
#include "overworld.h"
#include "palette.h"
#include "random.h"
#include "scanline_effect.h"
#include "sound.h"
#include "sprite.h"
#include "string_util.h"
#include "strings.h"
#include "task.h"
#include "text.h"
#include "text_window.h"
#include "window.h"
#include "constants/coins.h"
#include "constants/rgb.h"
#include "constants/songs.h"

// Registones: the other tables of the GAME CORNER. VAR_0x8004: 0 blackjack, 1 craps, 2 higher or lower.
// The pictures are painted by scripts/casino/art.py

enum
{
    TABLE_BLACKJACK,
    TABLE_CRAPS,
    TABLE_HIGH_LOW,
};

enum
{
    WIN_MESSAGE,
    WIN_COINS,
    WIN_DEALER,
    WIN_PLAYER,
};

enum
{
    HAND_DEALER,
    HAND_PLAYER,
};

#define TAG_CARD_PAL   0x2F00
#define TAG_DICE_PAL   0x2F01
#define TAG_CHIPS      0x2F02
#define TAG_DIE_1      0x2F03
#define TAG_DIE_2      0x2F04
#define TAG_SHADOW     0x2F05
#define TAG_PUCK       0x2F06
#define TAG_DECK       0x2F07
#define TAG_CARDS      0x2F10 // one for each card on the table

#define CARD_BACK      52
#define CARD_EDGE      53
#define CARD_SIZE      (32 * 64 / 2)
#define DICE_SIZE      (32 * 32 / 2)
#define DICE_TUMBLE    6
#define DICE_SHADOW    10
#define DICE_PUCK_ON   11
#define DICE_PUCK_OFF  12

#define MAX_CARDS      24
#define MAX_HAND       12
#define ROW_CARDS      11 // the longest row of higher or lower
#define DECK_X         214
#define DECK_Y         38
#define DEAL_FRAMES    14
#define THROW_FRAMES   44
#define NO_CHOICE      0xFF

#define FRAME_TILE     1
#define FRAME_PALETTE  14
#define TEXT_PALETTE   15

struct CardTable
{
    void (*step)(void);
    u8 game;
    u8 state;
    u8 betId;
    u8 choice;
    u8 choices;
    u8 choicesOff;     // bits
    u8 deckPos;
    u8 cardCount;      // sprites
    u8 moving;         // sprites on their way
    u8 dice[2];
    u8 point;
    u8 chipsSprite;
    u8 puckSprite;
    u8 diceSprites[2];
    u8 shadowSprites[2];
    u8 count[2];
    u8 hands[2][MAX_HAND];
    u8 handSprites[2][MAX_HAND];
    u8 deck[52];
    u16 timer;
    u16 bet;
    u16 pot;
    u16 shownCoins;
    bool8 hidden;      // the dealer's second card is still face down
    const u8 *choiceText[3];
    u8 choiceBuffer[3][20];
    u8 text[200];
};

static EWRAM_DATA struct CardTable *sTable = NULL;
static EWRAM_DATA u8 sLastBet = 0;

static const u32 sFeltBlackjack_Gfx[] = INCGFX_U32("graphics/card_table/felt_blackjack.png", ".4bpp.smol");
static const u16 sFeltBlackjack_Pal[] = INCGFX_U16("graphics/card_table/felt_blackjack.png", ".gbapal");
static const u32 sFeltCraps_Gfx[] = INCGFX_U32("graphics/card_table/felt_craps.png", ".4bpp.smol");
static const u16 sFeltCraps_Pal[] = INCGFX_U16("graphics/card_table/felt_craps.png", ".gbapal");
static const u32 sFeltHighLow_Gfx[] = INCGFX_U32("graphics/card_table/felt_high_low.png", ".4bpp.smol");
static const u16 sFeltHighLow_Pal[] = INCGFX_U16("graphics/card_table/felt_high_low.png", ".gbapal");
static const u32 sCards_Gfx[] = INCGFX_U32("graphics/card_table/cards.png", ".4bpp");
static const u16 sCards_Pal[] = INCGFX_U16("graphics/card_table/cards.png", ".gbapal");
static const u32 sDice_Gfx[] = INCGFX_U32("graphics/card_table/dice.png", ".4bpp");
static const u16 sDice_Pal[] = INCGFX_U16("graphics/card_table/dice.png", ".gbapal");
static const u32 sChips_Gfx[] = INCGFX_U32("graphics/card_table/chips.png", ".4bpp");

static const struct
{
    const u32 *gfx;
    const u16 *palette;
} sFelts[] =
{
    [TABLE_BLACKJACK] = {sFeltBlackjack_Gfx, sFeltBlackjack_Pal},
    [TABLE_CRAPS]     = {sFeltCraps_Gfx, sFeltCraps_Pal},
    [TABLE_HIGH_LOW]  = {sFeltHighLow_Gfx, sFeltHighLow_Pal},
};

static const u16 sBets[] = {10, 20, 50, 100, 200, 500};

static const u8 sTextDark[] = {TEXT_COLOR_WHITE, TEXT_COLOR_DARK_GRAY, TEXT_COLOR_LIGHT_GRAY};
static const u8 sTextOff[] = {TEXT_COLOR_WHITE, TEXT_COLOR_LIGHT_GRAY, TEXT_COLOR_WHITE};
static const u8 sTextLight[] = {TEXT_COLOR_TRANSPARENT, TEXT_COLOR_WHITE, TEXT_COLOR_DARK_GRAY};

static const struct BgTemplate sBgTemplates[] =
{
    {
        .bg = 0,
        .charBaseIndex = 0,
        .mapBaseIndex = 30,
        .priority = 0,
    },
    {
        .bg = 1,
        .charBaseIndex = 2,
        .mapBaseIndex = 31,
        .priority = 3,
    },
};

static const struct WindowTemplate sWindowTemplates[] =
{
    [WIN_MESSAGE] =
    {
        .bg = 0,
        .tilemapLeft = 1,
        .tilemapTop = 15,
        .width = 28,
        .height = 4,
        .paletteNum = TEXT_PALETTE,
        .baseBlock = 10,
    },
    [WIN_COINS] =
    {
        .bg = 0,
        .tilemapLeft = 21,
        .tilemapTop = 9,
        .width = 8,
        .height = 4,
        .paletteNum = TEXT_PALETTE,
        .baseBlock = 122,
    },
    [WIN_DEALER] =
    {
        .bg = 0,
        .tilemapLeft = 1,
        .tilemapTop = 2,
        .width = 3,
        .height = 2,
        .paletteNum = TEXT_PALETTE,
        .baseBlock = 154,
    },
    [WIN_PLAYER] =
    {
        .bg = 0,
        .tilemapLeft = 1,
        .tilemapTop = 11,
        .width = 3,
        .height = 2,
        .paletteNum = TEXT_PALETTE,
        .baseBlock = 160,
    },
    DUMMY_WIN_TEMPLATE,
};

static const struct OamData sOam_Card =
{
    .shape = SPRITE_SHAPE(32x64),
    .size = SPRITE_SIZE(32x64),
    .priority = 1,
};

static const struct OamData sOam_32x32 =
{
    .shape = SPRITE_SHAPE(32x32),
    .size = SPRITE_SIZE(32x32),
    .priority = 1,
};

static void CB2_SetUpTable(void);
static void Step_StartBet(void);
static void Step_ChooseBet(void);
static void Step_Leave(void);
static void Step_Blackjack(void);
static void Step_Craps(void);
static void Step_HighLow(void);
static void Step_Clear(void);

static void (*const sGameSteps[])(void) =
{
    [TABLE_BLACKJACK] = Step_Blackjack,
    [TABLE_CRAPS]     = Step_Craps,
    [TABLE_HIGH_LOW]  = Step_HighLow,
};

void PlayCardTable(void)
{
    sTable = AllocZeroed(sizeof(*sTable));
    sTable->game = gSpecialVar_0x8004;
    SetVBlankCallback(NULL);
    CleanupOverworldWindowsAndTilemaps();
    SetMainCallback2(CB2_SetUpTable);
}

static void VBlankCB_Table(void)
{
    LoadOam();
    ProcessSpriteCopyRequests();
    TransferPlttBuffer();
}

// Words

static void Print(u32 windowId, u32 x, u32 y, const u8 *colors, const u8 *str)
{
    AddTextPrinterParameterized3(windowId, FONT_NORMAL, x, y, colors, TEXT_SKIP_DRAW, str);
}

static void PrintRight(u32 windowId, u32 right, u32 y, const u8 *colors, const u8 *str)
{
    Print(windowId, right - GetStringWidth(FONT_NORMAL, str, 0), y, colors, str);
}

static void Say(const u8 *str)
{
    StringExpandPlaceholders(sTable->text, str);
    FillWindowPixelBuffer(WIN_MESSAGE, PIXEL_FILL(TEXT_COLOR_WHITE));
    Print(WIN_MESSAGE, 4, 0, sTextDark, sTable->text);
    CopyWindowToVram(WIN_MESSAGE, COPYWIN_GFX);
}

static void PrintCoins(void)
{
    u8 number[8];

    FillWindowPixelBuffer(WIN_COINS, PIXEL_FILL(TEXT_COLOR_TRANSPARENT));
    Print(WIN_COINS, 1, 0, sTextLight, COMPOUND_STRING("COINS"));
    ConvertIntToDecimalStringN(number, sTable->shownCoins, STR_CONV_MODE_LEFT_ALIGN, MAX_COIN_DIGITS);
    PrintRight(WIN_COINS, 63, 0, sTextLight, number);
    Print(WIN_COINS, 1, 16, sTextLight, sTable->game == TABLE_HIGH_LOW ? COMPOUND_STRING("POT") : COMPOUND_STRING("BET"));
    ConvertIntToDecimalStringN(number, sTable->pot, STR_CONV_MODE_LEFT_ALIGN, MAX_COIN_DIGITS);
    PrintRight(WIN_COINS, 63, 16, sTextLight, number);
    CopyWindowToVram(WIN_COINS, COPYWIN_GFX);
}

// The number in the corner runs after the real one
static void UpdateCoins(void)
{
    u32 coins = GetCoins();
    s32 difference = coins - sTable->shownCoins;

    if (difference == 0)
        return;
    if (difference > 8 || difference < -8)
        difference /= 8;
    else
        difference = difference > 0 ? 1 : -1;
    sTable->shownCoins += difference;
    PrintCoins();
}

static void SetPot(u32 pot)
{
    sTable->pot = pot;
    PrintCoins();
}

static void PrintChoices(void)
{
    static const u8 sColumns[] = {4, 82, 160};

    FillWindowPixelRect(WIN_MESSAGE, PIXEL_FILL(TEXT_COLOR_WHITE), 0, 16, 28 * 8, 16);
    for (u32 i = 0; i < sTable->choices; i++)
    {
        if (i == sTable->choice)
            Print(WIN_MESSAGE, sColumns[i], 16, sTextDark, gText_SelectorArrow2);
        Print(WIN_MESSAGE, sColumns[i] + 8, 16, (sTable->choicesOff & (1 << i)) ? sTextOff : sTextDark, sTable->choiceText[i]);
    }
    CopyWindowToVram(WIN_MESSAGE, COPYWIN_GFX);
}

static void MoveChoice(s32 by)
{
    s32 choice = sTable->choice;

    do
    {
        choice = (choice + by + sTable->choices) % sTable->choices;
    } while (sTable->choicesOff & (1 << choice));
    if (choice == sTable->choice)
        return;
    sTable->choice = choice;
    PlaySE(SE_SELECT);
    PrintChoices();
}

static void StartChoice(u32 count, u32 off)
{
    sTable->choices = count;
    sTable->choicesOff = off;
    sTable->choice = 0;
    while (off & (1 << sTable->choice))
        sTable->choice++;
    PrintChoices();
}

// What was picked, or NO_CHOICE while the player is still thinking
static u32 HandleChoice(void)
{
    if (JOY_NEW(DPAD_LEFT))
        MoveChoice(-1);
    else if (JOY_NEW(DPAD_RIGHT))
        MoveChoice(1);
    else if (JOY_NEW(A_BUTTON))
    {
        PlaySE(SE_SELECT);
        return sTable->choice;
    }
    return NO_CHOICE;
}

// Sprites

#define sToX     data[0]
#define sToY     data[1]
#define sFromX   data[2]
#define sFromY   data[3]
#define sTime    data[4]
#define sCard    data[5]
#define sFlip    data[6]
#define sTag     data[7]

static u32 CreateTableSprite(u32 tag, u32 paletteTag, const void *gfx, u32 size, const struct OamData *oam, s32 x, s32 y, u32 subpriority)
{
    struct SpriteSheet sheet = {gfx, size, tag};
    struct SpriteTemplate template =
    {
        .tileTag = tag,
        .paletteTag = paletteTag,
        .oam = oam,
        .anims = gDummySpriteAnimTable,
        .affineAnims = gDummySpriteAffineAnimTable,
        .callback = SpriteCallbackDummy,
    };
    u32 spriteId;

    if (GetSpriteTileStartByTag(tag) == TAG_NONE)
        LoadSpriteSheet(&sheet);
    spriteId = CreateSprite(&template, x, y, subpriority);
    gSprites[spriteId].sTag = tag;
    return spriteId;
}

static const void *CardPicture(u32 card)
{
    return (const u8 *)sCards_Gfx + card * CARD_SIZE;
}

static const void *DicePicture(u32 picture)
{
    return (const u8 *)sDice_Gfx + picture * DICE_SIZE;
}

static void SetPicture(struct Sprite *sprite, const void *picture, u32 size)
{
    RequestSpriteCopy(picture, (u8 *)OBJ_VRAM0 + sprite->oam.tileNum * TILE_SIZE_4BPP, size, FALSE, 0);
}

static void SpriteCB_FlipCard(struct Sprite *sprite)
{
    switch (sprite->sTime++)
    {
    case 0:
        PlaySE(SE_RG_CARD_FLIP);
        SetPicture(sprite, CardPicture(CARD_EDGE), CARD_SIZE);
        break;
    case 4:
        SetPicture(sprite, CardPicture(sprite->sCard), CARD_SIZE);
        break;
    case 8:
        sTable->moving--;
        sprite->callback = SpriteCallbackDummy;
        break;
    }
}

static void SpriteCB_DealCard(struct Sprite *sprite)
{
    s32 time = ++sprite->sTime;

    sprite->x = sprite->sFromX + (sprite->sToX - sprite->sFromX) * time / DEAL_FRAMES;
    sprite->y = sprite->sFromY + (sprite->sToY - sprite->sFromY) * time / DEAL_FRAMES;
    if (time < DEAL_FRAMES)
        return;
    sprite->sTime = 0;
    if (sprite->sFlip)
    {
        sprite->callback = SpriteCB_FlipCard;
    }
    else
    {
        sTable->moving--;
        sprite->callback = SpriteCallbackDummy;
    }
}

static void SpriteCB_CardAway(struct Sprite *sprite)
{
    sprite->y -= 10;
    if (sprite->y < -40)
    {
        sTable->moving--;
        sprite->invisible = TRUE;
        sprite->callback = SpriteCallbackDummy;
    }
}

static void ShuffleDeck(void)
{
    for (u32 i = 0; i < ARRAY_COUNT(sTable->deck); i++)
        sTable->deck[i] = i;
    for (u32 i = ARRAY_COUNT(sTable->deck) - 1; i > 0; i--)
    {
        u32 other = Random() % (i + 1);
        u32 card = sTable->deck[i];

        sTable->deck[i] = sTable->deck[other];
        sTable->deck[other] = card;
    }
    sTable->deckPos = 0;
}

static u32 GetRank(u32 card) // 0 is an ace, 12 a king
{
    return card % 13;
}

static void DealTo(u32 hand, u32 card, s32 x, s32 y, bool32 faceUp)
{
    u32 id = sTable->cardCount++;
    u32 position = sTable->count[hand]++;
    bool32 fromDeck = sTable->game == TABLE_BLACKJACK;
    u32 spriteId = CreateTableSprite(TAG_CARDS + id, TAG_CARD_PAL, CardPicture(CARD_BACK), CARD_SIZE, &sOam_Card,
                                     fromDeck ? DECK_X : 250, fromDeck ? DECK_Y : -20, 60 - id);
    struct Sprite *sprite = &gSprites[spriteId];

    sTable->hands[hand][position] = card;
    sTable->handSprites[hand][position] = spriteId;
    sprite->sFromX = sprite->x;
    sprite->sFromY = sprite->y;
    sprite->sToX = x + 16;
    sprite->sToY = y + 32;
    sprite->sCard = card;
    sprite->sFlip = faceUp;
    sprite->callback = SpriteCB_DealCard;
    sTable->moving++;
    PlaySE(SE_RG_CARD_FLIPPING);
}

static void PutChips(void)
{
    static const s16 sPlaces[][2] = {[TABLE_BLACKJACK] = {20, 72}, [TABLE_CRAPS] = {28, 90}, [TABLE_HIGH_LOW] = {58, 88}};

    sTable->chipsSprite = CreateTableSprite(TAG_CHIPS, TAG_DICE_PAL, (const u8 *)sChips_Gfx + sTable->betId * DICE_SIZE, DICE_SIZE, &sOam_32x32,
                                            sPlaces[sTable->game][0], sPlaces[sTable->game][1], 70);
    PlaySE(SE_ROULETTE_BALL2);
}

// The palettes stay, other things on the table use them too
static void DestroyTableSprite(u32 spriteId)
{
    FreeSpriteTilesByTag(gSprites[spriteId].sTag);
    DestroySprite(&gSprites[spriteId]);
}

static void RemoveTableSprite(u8 *spriteId)
{
    if (*spriteId == MAX_SPRITES)
        return;
    DestroyTableSprite(*spriteId);
    *spriteId = MAX_SPRITES;
}

// The deck on the blackjack table is a few card backs in a pile
static void PutDeck(void)
{
    for (u32 i = 0; i < 3; i++)
        CreateTableSprite(TAG_DECK, TAG_CARD_PAL, CardPicture(CARD_BACK), CARD_SIZE, &sOam_Card, DECK_X - i, DECK_Y - i, 80 - i);
}

// Setting up and leaving

static void Task_Table(u8 taskId)
{
    UpdateCoins();
    if (!gPaletteFade.active)
        sTable->step();
}

static void CB2_Table(void)
{
    RunTasks();
    AnimateSprites();
    BuildOamBuffer();
    UpdatePaletteFade();
}

static void LoadFelt(void)
{
    u16 *map = AllocZeroed(BG_SCREEN_SIZE);

    DecompressDataWithHeaderVram(sFelts[sTable->game].gfx, (void *)BG_CHAR_ADDR(2));
    for (u32 i = 0; i < DISPLAY_TILE_WIDTH * DISPLAY_TILE_HEIGHT; i++)
        map[i / DISPLAY_TILE_WIDTH * 32 + i % DISPLAY_TILE_WIDTH] = i;
    CpuCopy16(map, (void *)BG_SCREEN_ADDR(31), BG_SCREEN_SIZE);
    Free(map);
    LoadPalette(sFelts[sTable->game].palette, BG_PLTT_ID(0), PLTT_SIZE_4BPP);
}

static void CB2_SetUpTable(void)
{
    static const struct SpritePalette sPalettes[] = {{sCards_Pal, TAG_CARD_PAL}, {sDice_Pal, TAG_DICE_PAL}};

    switch (gMain.state)
    {
    case 0:
        SetGpuReg(REG_OFFSET_DISPCNT, 0);
        SetHBlankCallback(NULL);
        ScanlineEffect_Stop();
        DmaClearLarge16(3, (void *)VRAM, VRAM_SIZE, 0x1000);
        DmaClear32(3, (void *)OAM, OAM_SIZE);
        DmaClear16(3, (void *)PLTT, PLTT_SIZE);
        ResetTasks();
        ResetSpriteData();
        ResetPaletteFade();
        FreeAllSpritePalettes();
        gMain.state++;
        break;
    case 1:
        ResetBgsAndClearDma3BusyFlags(0);
        InitBgsFromTemplates(0, sBgTemplates, ARRAY_COUNT(sBgTemplates));
        SetBgTilemapBuffer(0, AllocZeroed(BG_SCREEN_SIZE));
        for (u32 i = 0; i < 2; i++)
        {
            ChangeBgX(i, 0, BG_COORD_SET);
            ChangeBgY(i, 0, BG_COORD_SET);
        }
        InitWindows(sWindowTemplates);
        DeactivateAllTextPrinters();
        LoadFelt();
        gMain.state++;
        break;
    case 2:
        LoadUserWindowBorderGfx(WIN_MESSAGE, FRAME_TILE, BG_PLTT_ID(FRAME_PALETTE));
        LoadPalette(gStandardMenuPalette, BG_PLTT_ID(TEXT_PALETTE), PLTT_SIZE_4BPP);
        LoadSpritePalettes(sPalettes);
        for (u32 i = 0; i < ARRAY_COUNT(sWindowTemplates) - 1; i++)
        {
            FillWindowPixelBuffer(i, PIXEL_FILL(TEXT_COLOR_TRANSPARENT));
            PutWindowTilemap(i);
            CopyWindowToVram(i, COPYWIN_GFX);
        }
        DrawStdFrameWithCustomTileAndPalette(WIN_MESSAGE, FALSE, FRAME_TILE, FRAME_PALETTE);
        CopyBgTilemapBufferToVram(0);
        sTable->shownCoins = GetCoins();
        sTable->chipsSprite = sTable->puckSprite = MAX_SPRITES;
        sTable->betId = sLastBet;
        for (u32 i = 0; i < 2; i++)
            sTable->diceSprites[i] = sTable->shadowSprites[i] = MAX_SPRITES;
        PrintCoins();
        if (sTable->game == TABLE_BLACKJACK)
            PutDeck();
        gMain.state++;
        break;
    case 3:
        SetGpuReg(REG_OFFSET_BLDCNT, 0);
        SetGpuReg(REG_OFFSET_WINOUT, 0);
        SetGpuReg(REG_OFFSET_DISPCNT, DISPCNT_OBJ_ON | DISPCNT_OBJ_1D_MAP);
        ShowBg(0);
        ShowBg(1);
        SetVBlankCallback(VBlankCB_Table);
        BeginNormalPaletteFade(PALETTES_ALL, 0, 16, 0, RGB_BLACK);
        sTable->step = Step_StartBet;
        CreateTask(Task_Table, 0);
        SetMainCallback2(CB2_Table);
        break;
    }
}

static void Step_Leave(void)
{
    if (sTable->state == 0)
    {
        BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
        sTable->state++;
        return;
    }
    SetVBlankCallback(NULL);
    ResetSpriteData();
    FreeAllSpritePalettes();
    FreeAllWindowBuffers();
    Free(GetBgTilemapBuffer(0));
    UnsetBgTilemapBuffer(0);
    ResetTasks();
    FREE_AND_SET_NULL(sTable);
    SetMainCallback2(CB2_ReturnToFieldContinueScript);
}

static void GoTo(void (*step)(void))
{
    sTable->state = 0;
    sTable->timer = 0;
    sTable->step = step;
}

// Betting

static void PrintBet(void)
{
    ConvertIntToDecimalStringN(gStringVar1, sBets[sTable->betId], STR_CONV_MODE_LEFT_ALIGN, 3);
    Say(COMPOUND_STRING("How many COINS? {LEFT_ARROW} {STR_VAR_1} {RIGHT_ARROW}\n{A_BUTTON} Bet   {B_BUTTON} Leave"));
}

static void Step_StartBet(void)
{
    if (GetCoins() < sBets[0])
    {
        if (sTable->state == 0)
        {
            Say(COMPOUND_STRING("You don't have enough COINS for\nanother bet."));
            sTable->state++;
        }
        else if (JOY_NEW(A_BUTTON | B_BUTTON))
        {
            GoTo(Step_Leave);
        }
        return;
    }
    while (sBets[sTable->betId] > GetCoins())
        sTable->betId--;
    PrintBet();
    GoTo(Step_ChooseBet);
}

static void Step_ChooseBet(void)
{
    u32 bet = sTable->betId;

    if (JOY_NEW(B_BUTTON))
    {
        PlaySE(SE_SELECT);
        GoTo(Step_Leave);
        return;
    }
    if (JOY_NEW(A_BUTTON))
    {
        sLastBet = bet;
        sTable->bet = sBets[bet];
        RemoveCoins(sTable->bet);
        SetPot(sTable->bet);
        PutChips();
        GoTo(sGameSteps[sTable->game]);
        return;
    }
    if (JOY_NEW(DPAD_RIGHT | DPAD_UP) && bet + 1 < ARRAY_COUNT(sBets) && sBets[bet + 1] <= GetCoins())
        bet++;
    else if (JOY_NEW(DPAD_LEFT | DPAD_DOWN) && bet > 0)
        bet--;
    if (bet != sTable->betId)
    {
        sTable->betId = bet;
        PlaySE(SE_SELECT);
        PrintBet();
    }
}

// Pays (0 for a loss) and says how it went. The table is cleared at the next button
static void Finish(u32 pays, const u8 *str)
{
    ConvertIntToDecimalStringN(gStringVar1, pays, STR_CONV_MODE_LEFT_ALIGN, 5);
    Say(str);
    if (pays > sTable->bet)
        PlayFanfare(pays >= sTable->bet * 5 / 2 ? MUS_SLOTS_JACKPOT : MUS_SLOTS_WIN);
    else if (pays == 0)
        PlaySE(SE_FAILURE);
    if (pays != 0)
        AddCoins(pays);
    GoTo(Step_Clear);
}

static void Step_Clear(void)
{
    switch (sTable->state)
    {
    case 0:
        if (!JOY_NEW(A_BUTTON | B_BUTTON) || !IsFanfareTaskInactive())
            break;
        for (u32 hand = 0; hand < 2; hand++)
        {
            for (u32 i = 0; i < sTable->count[hand]; i++)
            {
                sTable->moving++;
                gSprites[sTable->handSprites[hand][i]].callback = SpriteCB_CardAway;
            }
        }
        if (sTable->cardCount != 0)
            PlaySE(SE_RG_CARD_FLIPPING);
        RemoveTableSprite(&sTable->chipsSprite);
        RemoveTableSprite(&sTable->puckSprite);
        for (u32 i = 0; i < 2; i++)
        {
            RemoveTableSprite(&sTable->diceSprites[i]);
            RemoveTableSprite(&sTable->shadowSprites[i]);
        }
        FillWindowPixelBuffer(WIN_DEALER, PIXEL_FILL(TEXT_COLOR_TRANSPARENT));
        CopyWindowToVram(WIN_DEALER, COPYWIN_GFX);
        FillWindowPixelBuffer(WIN_PLAYER, PIXEL_FILL(TEXT_COLOR_TRANSPARENT));
        CopyWindowToVram(WIN_PLAYER, COPYWIN_GFX);
        SetPot(0);
        sTable->state++;
        break;
    case 1:
        if (sTable->moving != 0)
            break;
        for (u32 hand = 0; hand < 2; hand++)
        {
            for (u32 i = 0; i < sTable->count[hand]; i++)
                DestroyTableSprite(sTable->handSprites[hand][i]);
            sTable->count[hand] = 0;
        }
        sTable->cardCount = 0;
        GoTo(Step_StartBet);
        break;
    }
}

// Blackjack. The dealer stops at 17. A new deck for every hand

static u32 GetTotal(u32 hand, bool32 *soft)
{
    u32 total = 0, aces = 0;

    for (u32 i = 0; i < sTable->count[hand]; i++)
    {
        u32 rank = GetRank(sTable->hands[hand][i]);

        if (hand == HAND_DEALER && i == 1 && sTable->hidden)
            continue;
        total += min(rank + 1, 10);
        aces += (rank == 0);
    }
    *soft = (aces != 0 && total <= 11);
    return *soft ? total + 10 : total;
}

static void PrintTotals(void)
{
    for (u32 hand = 0; hand < 2; hand++)
    {
        bool32 soft;
        u8 number[4];
        u32 windowId = hand == HAND_DEALER ? WIN_DEALER : WIN_PLAYER;

        ConvertIntToDecimalStringN(number, GetTotal(hand, &soft), STR_CONV_MODE_LEFT_ALIGN, 2);
        FillWindowPixelBuffer(windowId, PIXEL_FILL(TEXT_COLOR_TRANSPARENT));
        if (sTable->count[hand] != 0)
            Print(windowId, GetStringCenterAlignXOffset(FONT_NORMAL, number, 24), 0, sTextLight, number);
        CopyWindowToVram(windowId, COPYWIN_GFX);
    }
}

static void Hit(u32 hand, bool32 faceUp)
{
    u32 position = sTable->count[hand];
    u32 step = position < 6 ? 18 : 9;
    s32 y = hand == HAND_DEALER ? 6 : 64;

    // a long hand moves together
    if (position == 6)
    {
        for (u32 i = 0; i < position; i++)
            gSprites[sTable->handSprites[hand][i]].x = 38 + i * step + 16;
    }
    DealTo(hand, sTable->deck[sTable->deckPos++], 38 + position * step, y, faceUp);
}

enum
{
    BJ_SHUFFLE,
    BJ_DEAL,
    BJ_CHECK,
    BJ_ASK,
    BJ_CHOOSE,
    BJ_HIT,
    BJ_DOUBLE,
    BJ_DEALER,
    BJ_DEALER_DRAWS,
    BJ_SETTLE,
};

static void Step_Blackjack(void)
{
    bool32 soft;
    u32 mine, dealers;

    if (sTable->moving != 0)
        return;
    switch (sTable->state)
    {
    case BJ_SHUFFLE:
        ShuffleDeck();
        sTable->hidden = TRUE;
        Say(COMPOUND_STRING("Good luck!"));
        sTable->state++;
        break;
    case BJ_DEAL:
        if (sTable->cardCount != 0)
            PrintTotals();
        if (sTable->cardCount == 4)
            sTable->state++;
        else
            Hit(sTable->cardCount % 2 ? HAND_DEALER : HAND_PLAYER, sTable->cardCount != 3);
        break;
    case BJ_CHECK:
        mine = GetTotal(HAND_PLAYER, &soft);
        sTable->hidden = FALSE;
        dealers = GetTotal(HAND_DEALER, &soft);
        sTable->hidden = TRUE;
        sTable->state = (mine == 21 || dealers == 21) ? BJ_DEALER : BJ_ASK;
        break;
    case BJ_ASK:
        mine = GetTotal(HAND_PLAYER, &soft);
        ConvertIntToDecimalStringN(gStringVar1, mine, STR_CONV_MODE_LEFT_ALIGN, 2);
        Say(soft ? COMPOUND_STRING("You have a soft {STR_VAR_1}.") : COMPOUND_STRING("You have {STR_VAR_1}."));
        sTable->choiceText[0] = COMPOUND_STRING("HIT");
        sTable->choiceText[1] = COMPOUND_STRING("STAND");
        sTable->choiceText[2] = COMPOUND_STRING("DOUBLE");
        StartChoice(sTable->count[HAND_PLAYER] == 2 ? 3 : 2, GetCoins() < sTable->bet ? 1 << 2 : 0);
        sTable->state++;
        break;
    case BJ_CHOOSE:
        switch (HandleChoice())
        {
        case 0:
            Hit(HAND_PLAYER, TRUE);
            sTable->state = BJ_HIT;
            break;
        case 1:
            sTable->state = BJ_DEALER;
            break;
        case 2:
            RemoveCoins(sTable->bet);
            sTable->bet *= 2;
            SetPot(sTable->bet);
            PlaySE(SE_ROULETTE_BALL2);
            Hit(HAND_PLAYER, TRUE);
            sTable->state = BJ_DOUBLE;
            break;
        }
        break;
    case BJ_HIT:
    case BJ_DOUBLE:
        PrintTotals();
        mine = GetTotal(HAND_PLAYER, &soft);
        if (mine > 21)
        {
            ConvertIntToDecimalStringN(gStringVar2, mine, STR_CONV_MODE_LEFT_ALIGN, 2);
            Finish(0, COMPOUND_STRING("{STR_VAR_2}. That's too many!\nYou're out."));
        }
        else if (mine == 21 || sTable->state == BJ_DOUBLE)
        {
            sTable->state = BJ_DEALER;
        }
        else
        {
            sTable->state = BJ_ASK;
        }
        break;
    case BJ_DEALER:
    {
        struct Sprite *sprite = &gSprites[sTable->handSprites[HAND_DEALER][1]];

        Say(COMPOUND_STRING("The dealer turns over a card…"));
        sTable->hidden = FALSE;
        sprite->sTime = 0;
        sprite->callback = SpriteCB_FlipCard;
        sTable->moving++;
        sTable->timer = 0;
        sTable->state++;
        break;
    }
    case BJ_DEALER_DRAWS:
        if (sTable->timer == 0)
            PrintTotals();
        if (++sTable->timer < 30)
            break;
        sTable->timer = 0;
        mine = GetTotal(HAND_PLAYER, &soft);
        dealers = GetTotal(HAND_DEALER, &soft);
        // nobody draws against a blackjack
        if (dealers < 17 && !(mine == 21 && sTable->count[HAND_PLAYER] == 2))
            Hit(HAND_DEALER, TRUE);
        else
            sTable->state++;
        break;
    case BJ_SETTLE:
    {
        bool32 myBlackjack, theirBlackjack;

        mine = GetTotal(HAND_PLAYER, &soft);
        dealers = GetTotal(HAND_DEALER, &soft);
        myBlackjack = (mine == 21 && sTable->count[HAND_PLAYER] == 2);
        theirBlackjack = (dealers == 21 && sTable->count[HAND_DEALER] == 2);
        ConvertIntToDecimalStringN(gStringVar2, mine, STR_CONV_MODE_LEFT_ALIGN, 2);
        ConvertIntToDecimalStringN(gStringVar3, dealers, STR_CONV_MODE_LEFT_ALIGN, 2);
        if (myBlackjack && !theirBlackjack)
            Finish(sTable->bet * 5 / 2, COMPOUND_STRING("BLACKJACK!\nYou get {STR_VAR_1} COINS!"));
        else if (theirBlackjack && !myBlackjack)
            Finish(0, COMPOUND_STRING("The dealer has a BLACKJACK.\nOuch."));
        else if (dealers > 21)
            Finish(sTable->bet * 2, COMPOUND_STRING("The dealer goes over with {STR_VAR_3}!\nYou get {STR_VAR_1} COINS!"));
        else if (mine > dealers)
            Finish(sTable->bet * 2, COMPOUND_STRING("{STR_VAR_2} beats {STR_VAR_3}!\nYou get {STR_VAR_1} COINS!"));
        else if (mine == dealers)
            Finish(sTable->bet, COMPOUND_STRING("It's a tie.\nYou get your COINS back."));
        else
            Finish(0, COMPOUND_STRING("{STR_VAR_3} beats {STR_VAR_2}.\nThe dealer wins."));
        break;
    }
    }
}

// Craps, only the pass line: 7 and 11 win on the first roll, 2, 3 and 12 lose.
// Any other number has to come up again before a 7 does

static void SpriteCB_ThrowDie(struct Sprite *sprite)
{
    static const s8 sBounce[] = {0, 9, 16, 21, 24, 25, 24, 21, 16, 9};
    struct Sprite *shadow = &gSprites[sTable->shadowSprites[sprite->sCard]];
    s32 time = ++sprite->sTime, height;

    sprite->x = sprite->sFromX + (sprite->sToX - sprite->sFromX) * time / THROW_FRAMES;
    sprite->y = sprite->sFromY + (sprite->sToY - sprite->sFromY) * time / THROW_FRAMES;
    if (time < 20)
        height = sBounce[time / 2];
    else if (time < 36)
        height = sBounce[(time - 20) * 10 / 16] / 2;
    else
        height = 0;
    sprite->y2 = -height;
    shadow->x = sprite->x + 2;
    shadow->y = sprite->y + 1;
    shadow->invisible = FALSE;
    if (time == 20 || time == 36)
        PlaySE(SE_ROULETTE_BALL2);
    if (time == THROW_FRAMES - 6)
    {
        SetPicture(sprite, DicePicture(sTable->dice[sprite->sCard] - 1), DICE_SIZE);
    }
    else if (time < THROW_FRAMES - 6 && time % 4 == 0)
    {
        SetPicture(sprite, DicePicture((time / 4 + sprite->sCard) % 5 < 4 ? DICE_TUMBLE + (time / 4 + sprite->sCard) % 4 : time % 6), DICE_SIZE);
    }
    if (time == THROW_FRAMES)
    {
        sTable->moving--;
        sprite->callback = SpriteCallbackDummy;
    }
}

static void ThrowDice(void)
{
    for (u32 i = 0; i < 2; i++)
    {
        struct Sprite *sprite;

        if (sTable->diceSprites[i] == MAX_SPRITES)
        {
            sTable->diceSprites[i] = CreateTableSprite(TAG_DIE_1 + i, TAG_DICE_PAL, DicePicture(DICE_TUMBLE + i), DICE_SIZE, &sOam_32x32, 260, 90, 20 + i);
            sTable->shadowSprites[i] = CreateTableSprite(TAG_SHADOW, TAG_DICE_PAL, DicePicture(DICE_SHADOW), DICE_SIZE, &sOam_32x32, 260, 90, 30);
        }
        sprite = &gSprites[sTable->diceSprites[i]];
        sTable->dice[i] = Random() % 6 + 1;
        sprite->sCard = i;
        sprite->sFromX = 262 + i * 14;
        sprite->sFromY = 78 - i * 16;
        sprite->sToX = 62 + i * 34 + Random() % 8;
        sprite->sToY = 58 + Random() % 6;
        sprite->sTime = 0;
        sprite->callback = SpriteCB_ThrowDie;
        sTable->moving++;
    }
}

static void PutPuck(u32 point)
{
    u32 box = point < 7 ? point - 4 : point - 5;

    sTable->puckSprite = CreateTableSprite(TAG_PUCK, TAG_DICE_PAL, DicePicture(DICE_PUCK_ON), DICE_SIZE, &sOam_32x32, 28 + box * 37, 42, 10);
    PlaySE(SE_ROULETTE_BALL);
}

enum
{
    CRAPS_START,
    CRAPS_ASK,
    CRAPS_WAIT,
    CRAPS_LANDED,
};

static void Step_Craps(void)
{
    u32 total;

    if (sTable->moving != 0)
        return;
    switch (sTable->state)
    {
    case CRAPS_START:
        sTable->point = 0;
        Say(COMPOUND_STRING("7 or 11 wins. 2, 3 or 12 loses.\n{A_BUTTON} Roll the dice!"));
        sTable->state = CRAPS_WAIT;
        break;
    case CRAPS_ASK:
        ConvertIntToDecimalStringN(gStringVar1, sTable->point, STR_CONV_MODE_LEFT_ALIGN, 2);
        ConvertIntToDecimalStringN(gStringVar2, sTable->dice[0] + sTable->dice[1], STR_CONV_MODE_LEFT_ALIGN, 2);
        Say(COMPOUND_STRING("It's {STR_VAR_2}. Get a {STR_VAR_1} before a 7!\n{A_BUTTON} Roll again!"));
        sTable->state = CRAPS_WAIT;
        break;
    case CRAPS_WAIT:
        if (!JOY_NEW(A_BUTTON))
            break;
        Say(COMPOUND_STRING("Come on…"));
        ThrowDice();
        sTable->state = CRAPS_LANDED;
        break;
    case CRAPS_LANDED:
        if (++sTable->timer < 16)
            break;
        sTable->timer = 0;
        total = sTable->dice[0] + sTable->dice[1];
        ConvertIntToDecimalStringN(gStringVar2, total, STR_CONV_MODE_LEFT_ALIGN, 2);
        if (sTable->point == 0)
        {
            if (total == 7 || total == 11)
            {
                Finish(sTable->bet * 2, COMPOUND_STRING("{STR_VAR_2}! That's a winner!\nYou get {STR_VAR_1} COINS!"));
            }
            else if (total == 2 || total == 3 || total == 12)
            {
                Finish(0, COMPOUND_STRING("{STR_VAR_2}. That's craps.\nThe house wins."));
            }
            else
            {
                sTable->point = total;
                PutPuck(total);
                sTable->state = CRAPS_ASK;
            }
        }
        else if (total == sTable->point)
        {
            Finish(sTable->bet * 2, COMPOUND_STRING("{STR_VAR_2}! You did it!\nYou get {STR_VAR_1} COINS!"));
        }
        else if (total == 7)
        {
            Finish(0, COMPOUND_STRING("7. Of course it's a 7.\nThe house wins."));
        }
        else
        {
            sTable->state = CRAPS_ASK;
        }
        break;
    }
}

// Higher or lower. What a guess pays comes from how likely it is. The same rank twice changes nothing

static u32 GetOdds(u32 ranks) // in hundredths
{
    return max(100, 97 * 12 / ranks);
}

static void PrintOdds(u32 choice, const u8 *name, u32 ranks)
{
    u8 *str = StringCopy(sTable->choiceBuffer[choice], name);

    if (ranks != 0)
    {
        u32 odds = GetOdds(ranks);

        str = StringCopy(str, COMPOUND_STRING(" ×"));
        str = ConvertIntToDecimalStringN(str, odds / 100, STR_CONV_MODE_LEFT_ALIGN, 2);
        if (odds < 1000)
        {
            str = StringCopy(str, COMPOUND_STRING("."));
            ConvertIntToDecimalStringN(str, odds % 100 / 10, STR_CONV_MODE_LEFT_ALIGN, 1);
        }
    }
    sTable->choiceText[choice] = sTable->choiceBuffer[choice];
}

static void DealToRow(void)
{
    u32 position = sTable->count[HAND_PLAYER];

    DealTo(HAND_PLAYER, Random() % 52, 13 + position * 18, 19, TRUE);
}

enum
{
    HL_FIRST,
    HL_ASK,
    HL_CHOOSE,
    HL_HIGHER,
    HL_LOWER,
};

static void Step_HighLow(void)
{
    u32 count = sTable->count[HAND_PLAYER];
    u32 rank = count != 0 ? GetRank(sTable->hands[HAND_PLAYER][count - 1]) : 0;

    if (sTable->moving != 0)
        return;
    switch (sTable->state)
    {
    case HL_FIRST:
        sTable->point = 0; // right guesses
        Say(COMPOUND_STRING("Here's the first card."));
        DealToRow();
        sTable->state++;
        break;
    case HL_ASK:
        if (count == ROW_CARDS)
        {
            Finish(sTable->pot, COMPOUND_STRING("That's the whole row!\nYou get {STR_VAR_1} COINS!"));
            break;
        }
        if (count > 1 && rank == GetRank(sTable->hands[HAND_PLAYER][count - 2]))
            Say(COMPOUND_STRING("The same again! Nobody wins that one."));
        else if (sTable->point == 0)
            Say(COMPOUND_STRING("Is the next one higher or lower?"));
        else
            Say(COMPOUND_STRING("That's right! Go on, or take the POT?"));
        PrintOdds(0, COMPOUND_STRING("HIGHER"), 12 - rank);
        PrintOdds(1, COMPOUND_STRING("LOWER"), rank);
        sTable->choiceText[2] = COMPOUND_STRING("TAKE IT");
        StartChoice(sTable->point != 0 ? 3 : 2, rank == 12 ? 1 << 0 : rank == 0 ? 1 << 1 : 0);
        sTable->state++;
        break;
    case HL_CHOOSE:
        switch (HandleChoice())
        {
        case 0:
            DealToRow();
            sTable->state = HL_HIGHER;
            break;
        case 1:
            DealToRow();
            sTable->state = HL_LOWER;
            break;
        case 2:
            Finish(sTable->pot, COMPOUND_STRING("Smart. Or are you scared?\nYou get {STR_VAR_1} COINS!"));
            break;
        }
        break;
    case HL_HIGHER:
    case HL_LOWER:
    {
        u32 before = GetRank(sTable->hands[HAND_PLAYER][count - 2]);
        bool32 higher = sTable->state == HL_HIGHER;

        if (rank != before)
        {
            if ((rank > before) != higher)
            {
                SetPot(0);
                Finish(0, higher ? COMPOUND_STRING("It's lower. The POT's gone.\nThe house wins.")
                                 : COMPOUND_STRING("It's higher. The POT's gone.\nThe house wins."));
                break;
            }
            sTable->point++;
            PlaySE(SE_SUCCESS);
            SetPot(min(MAX_COINS, sTable->pot * GetOdds(higher ? 12 - before : before) / 100));
        }
        sTable->state = HL_ASK;
        break;
    }
    }
}
