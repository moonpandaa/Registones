#include "global.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "field_camera.h"
#include "field_player_avatar.h"
#include "fieldmap.h"
#include "overworld.h"
#include "script.h"
#include "task.h"
#include "constants/event_object_movement.h"
#include "constants/event_objects.h"
#include "constants/map_event_ids.h"

// Registones: "Dinner at Last", part 3. Nobody in ALPENWALD can see SUSAN, but the ground remembers
// where she walked. The footprints are metatiles at the end of the Fortree tileset, four directions
// for each kind of ground, so they are still there after a menu or a battle.

#define FIRST_FOOTPRINT 792

static const u16 sGrounds[] = {1, 601, 608, 609, 617, 618};

struct Trail
{
    u8 x, y;        // where she starts
    u8 endX, endY;  // where she waits for you
    const char *path;
};

static const struct Trail sTrails[] =
{
    { 1,  8,  8, 13, "RRRRRRRRDDDDLD"},
    { 8, 13, 11, 18, "DDDDRRRD"},
    {11, 18, 35, 18, "RUUUURRRRRRRRRRRRRRRRRRRRRRRRRDDDDLL"}, // up the ladder and over the long bridge
    {35, 18, 36,  8, "LLUUUUUUUUURRRU"},
};

#define tStep     data[0]
#define tObjectId data[1]
#define tMoving   data[2]

static u32 GetTrail(void)
{
    if (FlagGet(FLAG_DINNER_SUSAN_FOUND_3))
        return 3;
    if (FlagGet(FLAG_DINNER_SUSAN_FOUND_2))
        return 2;
    if (FlagGet(FLAG_DINNER_SUSAN_FOUND_1))
        return 1;
    return 0;
}

static enum Direction GetStep(char c)
{
    switch (c)
    {
    case 'U': return DIR_NORTH;
    case 'L': return DIR_WEST;
    case 'R': return DIR_EAST;
    default:  return DIR_SOUTH;
    }
}

static void SetGround(s32 x, s32 y, u32 metatileId, bool32 draw)
{
    MapGridSetMetatileIdAt(x + MAP_OFFSET, y + MAP_OFFSET, metatileId);
    if (draw)
        CurrentMapDrawMetatileAt(x + MAP_OFFSET, y + MAP_OFFSET);
}

static void LeavePrint(s32 x, s32 y, enum Direction direction, bool32 draw)
{
    u32 i, metatileId = MapGridGetMetatileIdAt(x + MAP_OFFSET, y + MAP_OFFSET);

    for (i = 0; i < ARRAY_COUNT(sGrounds); i++)
    {
        if (metatileId == sGrounds[i])
            SetGround(x, y, FIRST_FOOTPRINT + i * 4 + direction - DIR_SOUTH, draw);
    }
}

static void ClearPrints(bool32 draw)
{
    s32 x, y;

    for (y = 0; y < gMapHeader.mapLayout->height; y++)
    {
        for (x = 0; x < gMapHeader.mapLayout->width; x++)
        {
            u32 metatileId = MapGridGetMetatileIdAt(x + MAP_OFFSET, y + MAP_OFFSET);

            if (metatileId >= FIRST_FOOTPRINT && metatileId < FIRST_FOOTPRINT + ARRAY_COUNT(sGrounds) * 4)
                SetGround(x, y, sGrounds[(metatileId - FIRST_FOOTPRINT) / 4], draw);
        }
    }
}

static void LeaveWholeTrail(const struct Trail *trail, bool32 draw)
{
    u32 i;
    s32 x = trail->x, y = trail->y;

    for (i = 0; trail->path[i] != '\0'; i++)
    {
        enum Direction direction = GetStep(trail->path[i]);

        LeavePrint(x, y, direction, draw);
        x += gDirectionToVectors[direction].x;
        y += gDirectionToVectors[direction].y;
    }
}

// Script use: callnative PlaceSusan, in OnTransition
void PlaceSusan(void)
{
    const struct Trail *trail = &sTrails[GetTrail()];

    SetObjEventTemplateCoords(LOCALID_FORTREE_SUSAN, trail->endX, trail->endY);
}

// Script use: callnative LeaveSusansTrail, in OnLoad
void LeaveSusansTrail(void)
{
    LeaveWholeTrail(&sTrails[GetTrail()], FALSE);
}

// Script use: callnative CleanUpSusansTrail
void CleanUpSusansTrail(void)
{
    u32 objectId = GetObjectEventIdByLocalId(LOCALID_FORTREE_SUSAN);

    ClearPrints(TRUE);
    if (objectId < OBJECT_EVENTS_COUNT)
        SetTrainerMovementType(&gObjectEvents[objectId], MOVEMENT_TYPE_FACE_DOWN); // no longer MOVEMENT_TYPE_INVISIBLE
}

static void Task_SusanRuns(u8 taskId)
{
    struct Task *task = &gTasks[taskId];
    const struct Trail *trail = &sTrails[GetTrail()];
    struct ObjectEvent *susan = &gObjectEvents[task->tObjectId];
    s16 playerX, playerY;
    enum Direction direction;

    if (task->tMoving && !ObjectEventClearHeldMovementIfFinished(susan))
        return;

    PlayerGetDestCoords(&playerX, &playerY);
    if (trail->path[task->tStep] == '\0'
     || abs(susan->currentCoords.x - playerX) > 9
     || abs(susan->currentCoords.y - playerY) > 7)
    {
        // Out of sight. She'll be there when you are
        LeaveWholeTrail(trail, TRUE);
        MoveObjectEventToMapCoords(susan, trail->endX + MAP_OFFSET, trail->endY + MAP_OFFSET);
        DestroyTask(taskId);
        ScriptContext_Enable();
        return;
    }

    direction = GetStep(trail->path[task->tStep]);
    LeavePrint(susan->currentCoords.x - MAP_OFFSET, susan->currentCoords.y - MAP_OFFSET, direction, TRUE);
    ObjectEventSetHeldMovement(susan, GetWalkFastMovementAction(direction));
    task->tMoving = TRUE;
    task->tStep++;
}

// She runs to where the flags say she is next.
// Script use: setflag FLAG_DINNER_SUSAN_FOUND_<n>; callnative SusanRuns; waitstate
void SusanRuns(void)
{
    u32 objectId = GetObjectEventIdByLocalId(LOCALID_FORTREE_SUSAN);
    u32 taskId;

    ClearPrints(TRUE);
    PlaceSusan();
    if (objectId >= OBJECT_EVENTS_COUNT)
    {
        LeaveWholeTrail(&sTrails[GetTrail()], TRUE);
        ScriptContext_Enable();
        return;
    }

    taskId = CreateTask(Task_SusanRuns, 80);
    gTasks[taskId].tObjectId = objectId;
}
