#include "global.h"
#include "event_object_movement.h"
#include "field_effect.h"
#include "field_player_avatar.h"
#include "goo.h"
#include "overworld.h"
#include "sound.h"
#include "sprite.h"
#include "task.h"
#include "trig.h"
#include "constants/event_object_movement.h"
#include "constants/event_objects.h"
#include "constants/field_effects.h"
#include "constants/songs.h"

// Registones: EDDY's trainers hide in his goo. All you see is a pile with two eyes that
// follow you; come next to it and somebody leaps out.

#define GOO_WATCH_RANGE  6
#define GOO_RISE_FRAMES  30
#define GOO_LEAP_FRAMES  24
#define GOO_LEAP_HEIGHT  22
#define GOO_LEAP_REACH   7

static const u8 sGooRiseTimes[] = {0, 5, 10, 14, 21}; // when each frame of ANIM_GOO_RISES comes

bool32 IsGooGym(void)
{
    u32 map = (gSaveBlock1Ptr->location.mapGroup << 8) | gSaveBlock1Ptr->location.mapNum;

    return map == MAP_LAVARIDGE_TOWN_GYM_1F || map == MAP_LAVARIDGE_TOWN_GYM_B1F;
}

void LoadGooPalette(void)
{
    LoadObjectEventPalette(OBJ_EVENT_PAL_TAG_EDDYS_GOO);
}

bool32 IsHiddenInGoo(struct ObjectEvent *objEvent)
{
    return objEvent->graphicsId == OBJ_EVENT_GFX_GOO_PILE;
}

// Called when the map loads, after the undefeated trainers were given MOVEMENT_TYPE_BURIED
void HideTrainersInGoo(void)
{
    for (u32 i = 0; i < gMapHeader.events->objectEventCount; i++)
    {
        struct ObjectEventTemplate *template = &gSaveBlock1Ptr->objectEventTemplates[i];

        if (template->movementType == MOVEMENT_TYPE_BURIED)
            template->graphicsId = OBJ_EVENT_GFX_GOO_PILE;
    }
}

static void ComeOutOfGoo(struct ObjectEvent *trainerObj)
{
    u32 graphicsId = OBJ_EVENT_GFX_MAN_5;

    for (u32 i = 0; i < gMapHeader.events->objectEventCount; i++)
    {
        if (gMapHeader.events->objectEvents[i].localId == trainerObj->localId)
        {
            graphicsId = gMapHeader.events->objectEvents[i].graphicsId;
            gSaveBlock1Ptr->objectEventTemplates[i].graphicsId = graphicsId;
            break;
        }
    }
    ObjectEventSetGraphicsId(trainerObj, graphicsId);
    ObjectEventTurn(trainerObj, trainerObj->facingDirection);
}

void GooWatchesPlayer(struct ObjectEvent *objEvent, struct Sprite *sprite)
{
    struct ObjectEvent *player = &gObjectEvents[gPlayerAvatar.objectEventId];
    s32 dx = player->currentCoords.x - objEvent->currentCoords.x;
    s32 dy = player->currentCoords.y - objEvent->currentCoords.y;
    enum Direction direction = DIR_SOUTH;

    if (objEvent->heldMovementActive || objEvent->frozen)
        return;
    if (abs(dx) <= GOO_WATCH_RANGE && abs(dy) <= GOO_WATCH_RANGE)
    {
        if (abs(dx) > abs(dy))
            direction = (dx < 0) ? DIR_WEST : DIR_EAST;
        else if (dy < 0)
            direction = DIR_NORTH;
    }
    if (objEvent->facingDirection != direction)
        ObjectEventTurn(objEvent, direction);
    sprite->animPaused = FALSE;
}

// The pile swells up. TRUE on the frame the trainer breaks out of it
bool32 RiseOutOfGoo(struct Task *task, struct ObjectEvent *trainerObj)
{
    struct Sprite *sprite = &gSprites[trainerObj->spriteId];

    if (task->tGooTimer == 0)
    {
        StartSpriteAnim(sprite, ANIM_GOO_RISES);
        PlaySE(SE_M_BUBBLE);
    }
    // Everybody stands still while a trainer comes for you, so the frames are turned by hand
    for (u32 i = 0; i < ARRAY_COUNT(sGooRiseTimes); i++)
    {
        if (task->tGooTimer == sGooRiseTimes[i])
            SeekSpriteAnim(sprite, i);
    }
    if (++task->tGooTimer == GOO_RISE_FRAMES - 1)
        trainerObj->invisible = TRUE; // out of sight while the picture changes
    if (task->tGooTimer < GOO_RISE_FRAMES)
        return FALSE;

    ComeOutOfGoo(trainerObj);
    trainerObj->fixedPriority = FALSE;
    sprite->oam.priority = 2;
    PlaySE(SE_M_DIVE);
    task->tGooTimer = 0;
    task->tCameOutOfGoo = TRUE;
    return TRUE;
}

// Out of the pool in an arc towards the player, and back down on it. TRUE when it's over
bool32 LeapOutOfGoo(struct Task *task, struct ObjectEvent *trainerObj)
{
    struct Sprite *sprite = &gSprites[trainerObj->spriteId];
    s32 arc, reach;

    trainerObj->invisible = FALSE;
    if (++task->tGooTimer >= GOO_LEAP_FRAMES)
    {
        sprite->x2 = 0;
        sprite->y2 = 0;
        PlaySE(SE_LEDGE);
        task->tCameOutOfGoo = FALSE;
        ObjectEventClearHeldMovementIfFinished(trainerObj);
        ObjectEventSetHeldMovement(trainerObj, GetFaceDirectionMovementAction(trainerObj->facingDirection));
        return TRUE;
    }
    arc = gSineTable[task->tGooTimer * 128 / GOO_LEAP_FRAMES];
    reach = arc * GOO_LEAP_REACH / 256;
    sprite->x2 = 0;
    sprite->y2 = -(arc * GOO_LEAP_HEIGHT / 256);
    switch (trainerObj->facingDirection)
    {
    case DIR_WEST:
        sprite->x2 = -reach;
        break;
    case DIR_EAST:
        sprite->x2 = reach;
        break;
    case DIR_NORTH:
        sprite->y2 -= reach;
        break;
    default:
        sprite->y2 += reach;
        break;
    }
    return FALSE;
}
