#include "global.h"
#include "event_data.h"
#include "field_name_box.h"
#include "event_object_movement.h"
#include "main.h"
#include "overworld.h"
#include "palette.h"
#include "regi_world.h"
#include "script.h"
#include "shop.h"
#include "sprite.h"
#include "task.h"
#include "westville.h"
#include "constants/event_objects.h"
#include "constants/flags.h"
#include "constants/maps.h"
#include "constants/region_map_sections.h"
#include "constants/rgb.h"
#include "constants/vars.h"

// Registones: Westville is stuck in SCARLET's old black and white TV show until she is beaten.
// Everything the overworld draws is greyed out on its way to the screen, so no palette in memory is ever changed.

#define BW_STRENGTH_MAX 16
#define ZANDAHR_STRENGTH 9
#define BW_STEP_TIME 2  // frames per step when walking over the town's border
#define BW_STEP_TIME_SLOW 6 // frames per step when SCARLET lets go of the town

// The arrows, the switches and the warp pads in SCARLET's gym keep their colours, because the puzzle is all about them
#define GYM_PUZZLE_PALETTES ((1 << 7) | (1 << 8) | (1 << 9))

static EWRAM_DATA u8 sStrength = 0;
static EWRAM_DATA u8 sStepTimer = 0;
static EWRAM_DATA u32 sPalettesInColor = 0; // one bit per hardware palette

static void Task_BringColorsBack(u8 taskId);

static bool32 IsCurrentMap(u32 map)
{
    return gSaveBlock1Ptr->location.mapGroup == MAP_GROUP(map) && gSaveBlock1Ptr->location.mapNum == MAP_NUM(map);
}

// How grey this place should be: WESTVILLE is a black and white film, and while REGISOUL is awake everything fades a little
static u32 GetTargetStrength(void)
{
    if (IsWestvilleBlackAndWhite())
        return BW_STRENGTH_MAX;
    // ZANDAHR lies under ash until everybody comes back
    if (IsCurrentMap(MAP_FALLARBOR_TOWN) && VarGet(VAR_MT_VOR_STATE) < 7)
        return max(ZANDAHR_STRENGTH, GetRegiWorldFade());
    return GetRegiWorldFade();
}

// Registones: VICTOR's own TITAN, under a purple sky. The two towns that remember get their colours back first
bool32 IsKaisersTitan(void)
{
    u32 state = VarGet(VAR_POST_GAME_STATE);

    if (state < KAISERS_TITAN_BEGINS || state >= KAISERS_TITAN_ENDS)
        return FALSE;
    if (gMapHeader.regionMapSectionId == MAPSEC_MOSSDEEP_CITY && state >= WESTVILLE_GETS_SCARLET_BACK)
        return FALSE;
    if (gMapHeader.regionMapSectionId == MAPSEC_RUSTBORO_CITY && state >= EXPO_CITY_GETS_RICHARDS_BACK)
        return FALSE;
    return IsMapTypeOutdoors(gMapHeader.mapType) || IsCurrentMap(MAP_VICTORS_CASTLE);
}

// ALPENWALD, while DR. STERN is on the telephone
bool32 IsEverybodyHumming(void)
{
    u32 state = VarGet(VAR_THE_LEADER);

    return state >= 1 && state <= 3 && IsCurrentMap(MAP_FORTREE_CITY) && !IsKaisersTitan();
}

// On top of SKY PILLAR: VAR_RESULT is TRUE if nobody touches a button for VAR_0x8004 frames
#define tFrames   data[0]
#define tDuration data[1]

static void Task_StandVeryStill(u8 taskId)
{
    s16 *data = gTasks[taskId].data;

    tFrames++;
    if (tFrames > 20 && JOY_HELD(KEYS_MASK)) // the button that closed the message has 20 frames to come up again
        gSpecialVar_Result = FALSE;
    else if (tFrames >= tDuration)
        gSpecialVar_Result = TRUE;
    else
        return;
    DestroyTask(taskId);
    ScriptContext_Enable();
}

void StandVeryStill(void)
{
    u8 taskId = CreateTask(Task_StandVeryStill, 80);

    gTasks[taskId].data[0] = 0;
    gTasks[taskId].data[1] = gSpecialVar_0x8004;
}

#undef tFrames
#undef tDuration

bool32 IsWestvilleBlackAndWhite(void)
{
    u32 state = VarGet(VAR_POST_GAME_STATE);

    if (gMapHeader.regionMapSectionId != MAPSEC_MOSSDEEP_CITY)
        return FALSE;
    return !FlagGet(FLAG_BADGE07_GET) || (state >= WESTVILLE_LOSES_SCARLET && state < WESTVILLE_GETS_SCARLET_BACK);
}

// Called while the screen is black, when a map is loaded or a menu is closed
void SnapBlackAndWhiteStrength(void)
{
    sStrength = GetTargetStrength();
    sStepTimer = 0;
    sPalettesInColor = IsCurrentMap(MAP_MOSSDEEP_CITY_GYM) ? GYM_PUZZLE_PALETTES : 0;
}

// Called every frame in the overworld. The colours fade out as you cross the town's border, and come back as you leave
void UpdateBlackAndWhiteStrength(void)
{
    u32 target = GetTargetStrength();

    UpdateRegiWorldTwist();
    if (sStrength == target || FuncIsActiveTask(Task_BringColorsBack))
        return;
    if (++sStepTimer < BW_STEP_TIME)
        return;

    sStepTimer = 0;
    if (sStrength < target)
        sStrength++;
    else
        sStrength--;
}

// VICTOR's iron men and his green marks were never part of her show
static u32 GetVictorsPalettes(void)
{
    u32 i, palettes = 0;

    for (i = 0; i < OBJECT_EVENTS_COUNT; i++)
    {
        if (gObjectEvents[i].active && (gObjectEvents[i].graphicsId == OBJ_EVENT_GFX_SENTINEL_BIG || gObjectEvents[i].graphicsId == OBJ_EVENT_GFX_GREEN_MARK))
            palettes |= 1u << (16 + gSprites[gObjectEvents[i].spriteId].oam.paletteNum);
    }
    return palettes;
}

// Runs from IWRAM because it goes over the whole palette during every VBlank
ARM_FUNC __attribute__((section(".iwram.code"))) __attribute__((noinline)) static void CopyPaletteGreyed(const u16 *src, vu16 *dst, u32 strength)
{
    u32 i;

    for (i = 0; i < 16; i++)
    {
        u32 color = *src++;
        u32 light = ((color & 0x1F) * 5 + ((color >> 5) & 0x1F) * 9 + ((color >> 10) & 0x1F) * 2) >> 4;
        u32 redBlue = ((color & 0x7C1F) * (BW_STRENGTH_MAX - strength) + light * 0x401 * strength) >> 4;
        u32 green = ((color & 0x03E0) * (BW_STRENGTH_MAX - strength) + light * 0x20 * strength) >> 4;

        *dst++ = (redBlue & 0x7C1F) | (green & 0x03E0);
    }
}

ARM_FUNC __attribute__((section(".iwram.code"))) __attribute__((noinline)) static void CopyPalettePurpled(const u16 *src, vu16 *dst, u32 count)
{
    while (count-- != 0)
    {
        u32 color = *src++;

        *dst++ = (((color & 0x001F) * 14 >> 4) & 0x001F) | (((color & 0x03E0) * 11 >> 4) & 0x03E0) | (color & 0x7C00);
    }
}

// ...but nothing makes the GENERAL any less red
static void KeepTheGeneralRed(void)
{
    u32 i;

    for (i = 0; i < OBJECT_EVENTS_COUNT; i++)
    {
        if (gObjectEvents[i].active && gObjectEvents[i].graphicsId == OBJ_EVENT_GFX_SPECIES(MACHOLK_RED))
        {
            u32 palette = OBJ_PLTT_ID(gSprites[gObjectEvents[i].spriteId].oam.paletteNum);

            CpuCopy16(&gPlttBufferFaded[palette], (u16 *)PLTT + palette, PLTT_SIZE_4BPP);
        }
    }
}

ARM_FUNC __attribute__((section(".iwram.code"))) __attribute__((noinline)) static void CopyPaletteGreened(const u16 *src, vu16 *dst, u32 count)
{
    while (count-- != 0)
    {
        u32 color = *src++;

        *dst++ = (((color & 0x001F) * 11 >> 4) & 0x001F) | (((color & 0x03E0) * 15 >> 4) & 0x03E0) | (((color & 0x7C00) * 10 >> 4) & 0x7C00);
    }
}

// REGIREAL: red turns green, green turns blue, blue turns red. Only the land and the water, never the people
ARM_FUNC __attribute__((section(".iwram.code"))) __attribute__((noinline)) static void CopyPaletteTwisted(const u16 *src, vu16 *dst, u32 count, u32 strength)
{
    while (count-- != 0)
    {
        u32 color = *src++;
        u32 twisted = ((color & 0x001F) << 5) | ((color & 0x03E0) << 5) | (color >> 10 & 0x001F);
        u32 redBlue = ((color & 0x7C1F) * (16 - strength) + (twisted & 0x7C1F) * strength) >> 4;
        u32 green = ((color & 0x03E0) * (16 - strength) + (twisted & 0x03E0) * strength) >> 4;

        *dst++ = (redBlue & 0x7C1F) | (green & 0x03E0);
    }
}

// The shadows on MT. VOR have no colours at all
static void DarkenTheFallen(void)
{
    u32 i, j;

    for (i = 0; i < OBJECT_EVENTS_COUNT; i++)
    {
        if (IsShadowOfTheFallen(&gObjectEvents[i]))
        {
            u32 palette = OBJ_PLTT_ID(gSprites[gObjectEvents[i].spriteId].oam.paletteNum);

            for (j = 1; j < 16; j++)
            {
                u32 color = gPlttBufferFaded[palette + j];
                ((vu16 *)PLTT)[palette + j] = RGB2(GET_R(color) / 8, GET_G(color) / 8, GET_B(color) / 5);
            }
        }
    }
}

static bool32 IsScreenPartOfTheShow(void)
{
    return gMain.callback2 == CB2_Overworld
        || gMain.callback2 == CB2_OverworldBasic // the swirls and wipes before a battle
        || gMain.callback2 == CB2_BuyMenu;
}

// Returns FALSE if the palettes should be copied the normal way
bool32 TransferPlttBufferInBlackAndWhite(void)
{
    u32 i, inColor;

    if (!IsScreenPartOfTheShow())
        return FALSE;
    if (sStrength == 0)
    {
        if (IsEverybodyHumming())
        {
            CopyPaletteGreened(gPlttBufferFaded, (vu16 *)PLTT, PLTT_BUFFER_SIZE);
            KeepTheGeneralRed();
            return TRUE;
        }
        if (GetRegiWorldTwist() != 0)
        {
            CopyPaletteTwisted(gPlttBufferFaded, (vu16 *)PLTT, 13 * 16, GetRegiWorldTwist());
            CpuFastCopy(&gPlttBufferFaded[13 * 16], (u16 *)PLTT + 13 * 16, PLTT_SIZE - 13 * PLTT_SIZE_4BPP);
            return TRUE;
        }
        if (!IsKaisersTitan() || IsStillPictureUp()) // the pictures have a light of their own
            return FALSE;
        CopyPalettePurpled(gPlttBufferFaded, (vu16 *)PLTT, PLTT_BUFFER_SIZE);
        return TRUE;
    }

    inColor = sPalettesInColor | GetVictorsPalettes();

    for (i = 0; i < PLTT_SIZE / PLTT_SIZE_4BPP; i++)
    {
        u32 strength = (inColor & (1u << i)) ? 0 : sStrength;
        CopyPaletteGreyed(&gPlttBufferFaded[PLTT_ID(i)], (vu16 *)PLTT + PLTT_ID(i), strength);
    }
    DarkenTheFallen();
    return TRUE;
}

// In battle only the background is part of the show. The Pokémon keep their colours
void GreyOutBattleBackground(u32 offset, u32 count)
{
    u32 i;

    if (!IsWestvilleBlackAndWhite())
        return;

    for (i = offset; i < offset + count; i++)
    {
        u32 light = (GET_R(gPlttBufferUnfaded[i]) * 5 + GET_G(gPlttBufferUnfaded[i]) * 9 + GET_B(gPlttBufferUnfaded[i]) * 2) / 16;
        gPlttBufferUnfaded[i] = gPlttBufferFaded[i] = RGB2(light, light, light);
    }
}

static void Task_BringColorsBack(u8 taskId)
{
    if (sStrength == 0)
    {
        ScriptContext_Enable();
        DestroyTask(taskId);
        return;
    }
    if (++sStepTimer < BW_STEP_TIME_SLOW)
        return;

    sStepTimer = 0;
    sStrength--;
}

// Script use: setflag FLAG_BADGE07_GET; special BringColorsBack; waitstate
void BringColorsBack(void)
{
    sStepTimer = 0;
    CreateTask(Task_BringColorsBack, 80);
}

// Script use: setvar VAR_0x8004, <local id>; special KeepObjectInColor
// Lasts until the next time the map is loaded
void KeepObjectInColor(void)
{
    u32 objectId = GetObjectEventIdByLocalId(gSpecialVar_0x8004);

    if (objectId < OBJECT_EVENTS_COUNT)
        sPalettesInColor |= 1u << (16 + gSprites[gObjectEvents[objectId].spriteId].oam.paletteNum);
}
