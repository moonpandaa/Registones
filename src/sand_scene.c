#include "global.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "field_camera.h"
#include "field_player_avatar.h"
#include "malloc.h"
#include "overworld.h"
#include "script.h"
#include "sound.h"
#include "sprite.h"
#include "task.h"
#include "constants/event_objects.h"
#include "constants/songs.h"

// Registones: the sand in QUEEN CITY's subway station. It comes out of the floor, swallows whoever stands there, and FLINT is what is left.
// VAR_0x8004 = local id of the one who stands there. The pictures are made by scripts/gyms/flint_scene/art.py

#define PALTAG_SAND 0x5A4D

static const u32 sSandRise_Gfx[] = INCGFX_U32("graphics/sand_scene/rise.png", ".4bpp", "-mwidth 8 -mheight 8");
static const u16 sSandRise_Pal[] = INCGFX_U16("graphics/sand_scene/rise.png", ".gbapal");

static const struct SpriteFrameImage sSandRise_Images[] =
{
    overworld_ascending_frames(sSandRise_Gfx, 8, 8),
};

static const struct SpritePalette sSandRise_SpritePal = {sSandRise_Pal, PALTAG_SAND};

static const union AnimCmd sAnim_Swallow[] =
{
    ANIMCMD_FRAME(0, 14),
    ANIMCMD_FRAME(1, 14),
    ANIMCMD_FRAME(0, 8),
    ANIMCMD_FRAME(1, 10),
    ANIMCMD_FRAME(2, 9),
    ANIMCMD_FRAME(3, 7),
    ANIMCMD_FRAME(4, 6),
    ANIMCMD_FRAME(5, 6),
    ANIMCMD_LOOP(0),
    ANIMCMD_FRAME(6, 6),
    ANIMCMD_FRAME(7, 6),
    ANIMCMD_FRAME(8, 6),
    ANIMCMD_FRAME(9, 6),
    ANIMCMD_LOOP(5),
    ANIMCMD_END,
};

static const union AnimCmd sAnim_LetGo[] =
{
    ANIMCMD_FRAME(9, 7),
    ANIMCMD_FRAME(6, 6),
    ANIMCMD_FRAME(10, 9),
    ANIMCMD_FRAME(11, 10),
    ANIMCMD_FRAME(12, 26),
    ANIMCMD_FRAME(13, 16),
    ANIMCMD_FRAME(14, 8),
    ANIMCMD_FRAME(15, 7),
    ANIMCMD_FRAME(16, 7),
    ANIMCMD_END,
};

static const union AnimCmd *const sAnims_Sand[] =
{
    sAnim_Swallow,
    sAnim_LetGo,
};

static const struct OamData sOam_Sand =
{
    .shape = SPRITE_SHAPE(64x64),
    .size = SPRITE_SIZE(64x64),
    .priority = 2,
};

static const struct SpriteTemplate sSpriteTemplate_Sand =
{
    .tileTag = TAG_NONE,
    .paletteTag = PALTAG_SAND,
    .oam = &sOam_Sand,
    .anims = sAnims_Sand,
    .images = sSandRise_Images,
    .callback = SpriteCallbackDummy,
};

#define tSpriteId data[0]
#define tTimer    data[1]
#define tShake    data[2]

static EWRAM_DATA u8 sSandSpriteId = 0;

static void Task_SandScene(u8 taskId)
{
    struct Task *task = &gTasks[taskId];
    struct Sprite *sprite = &gSprites[task->tSpriteId];

    task->tTimer++;
    if (task->tShake)
    {
        // the whole station trembles, harder once the sand is up
        s32 strength = (sprite->animCmdIndex >= 5) ? 2 : 1;

        SetCameraPanning(0, (task->tTimer & 2) ? strength : -strength);
        if (task->tTimer % 34 == 1)
            PlaySE(SE_M_SANDSTORM);
    }
    if (sprite->animEnded)
    {
        SetCameraPanning(0, 0);
        if (!task->tShake)
        {
            DestroySprite(sprite);
            FreeSpritePaletteByTag(PALTAG_SAND);
            InstallCameraPanAheadCallback();
        }
        DestroyTask(taskId);
        ScriptContext_Enable();
    }
}

static void StartSandTask(bool32 shake)
{
    u32 taskId = CreateTask(Task_SandScene, 80);

    gTasks[taskId].tSpriteId = sSandSpriteId;
    gTasks[taskId].tShake = shake;
}

void SandSwallow(void)
{
    u32 id = GetObjectEventIdByLocalIdAndMap(gSpecialVar_0x8004, gSaveBlock1Ptr->location.mapNum, gSaveBlock1Ptr->location.mapGroup);
    struct Sprite *who, *sand;

    if (id >= OBJECT_EVENTS_COUNT)
    {
        ScriptContext_Enable();
        return;
    }
    who = &gSprites[gObjectEvents[id].spriteId];
    LoadSpritePalette(&sSandRise_SpritePal);
    sSandSpriteId = CreateSprite(&sSpriteTemplate_Sand, 0, 0, 0);
    if (sSandSpriteId == MAX_SPRITES)
    {
        FreeSpritePaletteByTag(PALTAG_SAND);
        ScriptContext_Enable();
        return;
    }
    sand = &gSprites[sSandSpriteId];
    sand->coordOffsetEnabled = TRUE;
    sand->x = who->x;
    sand->y = who->y + who->centerToCornerVecY * -1 - 32 + 2; // both stand on the same floor
    sand->subpriority = who->subpriority - 1; // in front of them, behind whoever is closer
    SetCameraPanningCallback(NULL);
    StartSandTask(TRUE);
}

void SandLetsGo(void)
{
    if (sSandSpriteId == MAX_SPRITES)
    {
        ScriptContext_Enable();
        return;
    }
    PlaySE(SE_M_SAND_ATTACK);
    StartSpriteAnim(&gSprites[sSandSpriteId], 1);
    StartSandTask(FALSE);
}

// Registones: MASTERS stands at the end of his hall looking exactly like the player
void DressUpAsPlayer(void)
{
    VarSet(VAR_OBJ_GFX_ID_0, GetPlayerAvatarGraphicsIdByStateIdAndGender(PLAYER_AVATAR_STATE_NORMAL, gSaveBlock2Ptr->playerGender));
}

// VAR_0x8004 = local id, VAR_0x8005 = what is under the disguise
void TakeOffDisguise(void)
{
    u32 objectEventId = GetObjectEventIdByLocalIdAndMap(gSpecialVar_0x8004, gSaveBlock1Ptr->location.mapNum, gSaveBlock1Ptr->location.mapGroup);

    VarSet(VAR_OBJ_GFX_ID_0, gSpecialVar_0x8005);
    if (objectEventId < OBJECT_EVENTS_COUNT)
        ObjectEventSetGraphicsId(&gObjectEvents[objectEventId], gSpecialVar_0x8005);
}
