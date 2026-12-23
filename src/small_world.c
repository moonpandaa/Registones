#include "global.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "fieldmap.h"
#include "overworld.h"
#include "script.h"
#include "sprite.h"
#include "task.h"
#include "constants/event_objects.h"
#include "constants/maps.h"

// Registones: DR. PIMM's PYM PARTICLES, people on the map who shrink and grow. FULL_SIZE is a person of the normal size

#define FULL_SIZE 256

#define tObjectId   data[0]
#define tFrom       data[1]
#define tTo         data[2]
#define tFrames     data[3]
#define tTimer      data[4]

static void SetObjectSize(u32 objectEventId, u32 size)
{
    struct Sprite *sprite = &gSprites[gObjectEvents[objectEventId].spriteId];
    u32 height = GetObjectEventGraphicsInfo(gObjectEvents[objectEventId].graphicsId)->height;
    u32 matrix;

    gObjectEvents[objectEventId].noShadow = (size < FULL_SIZE);
    if (size >= FULL_SIZE)
    {
        if (sprite->oam.affineMode != ST_OAM_AFFINE_OFF)
        {
            FreeSpriteOamMatrix(sprite);
            sprite->oam.affineMode = ST_OAM_AFFINE_OFF;
            sprite->oam.matrixNum = 0;
        }
        sprite->y2 = 0;
        return;
    }

    if (sprite->oam.affineMode == ST_OAM_AFFINE_OFF)
    {
        matrix = AllocOamMatrix();
        if (matrix == 0xFF)
            return;
        sprite->oam.affineMode = ST_OAM_AFFINE_NORMAL;
        sprite->oam.matrixNum = matrix;
        sprite->affineAnimBeginning = FALSE;
        sprite->affineAnimPaused = TRUE;
    }
    SetOamMatrix(sprite->oam.matrixNum, FULL_SIZE * FULL_SIZE / size, 0, 0, FULL_SIZE * FULL_SIZE / size);
    sprite->y2 = height * (FULL_SIZE - size) / (2 * FULL_SIZE); // the feet stay on the ground
}

static void Task_ChangeObjectSize(u8 taskId)
{
    s16 *data = gTasks[taskId].data;
    s32 size;

    tTimer++;
    size = tFrom + (tTo - tFrom) * tTimer / tFrames;
    // it doesn't go smoothly: every few frames it snaps halfway back
    if (tTimer < tFrames && (tTimer & 7) >= 6)
        size = (size + tFrom) / 2;
    SetObjectSize(tObjectId, size);
    if (tTimer >= tFrames)
    {
        DestroyTask(taskId);
        ScriptContext_Enable();
    }
}

static u32 GetObjectToResize(void)
{
    return GetObjectEventIdByLocalIdAndMap(gSpecialVar_0x8004, gSaveBlock1Ptr->location.mapNum, gSaveBlock1Ptr->location.mapGroup);
}

// VAR_0x8004: local id, VAR_0x8005: size
void SetPersonSize(void)
{
    u32 objectEventId = GetObjectToResize();

    if (objectEventId < OBJECT_EVENTS_COUNT)
        SetObjectSize(objectEventId, max(gSpecialVar_0x8005, 16));
}

// VAR_0x8004: local id, VAR_0x8005: size before, VAR_0x8006: size after, VAR_0x8007: how many frames. Use waitstate
void ChangePersonSize(void)
{
    u32 objectEventId = GetObjectToResize();
    s16 *data;

    if (objectEventId >= OBJECT_EVENTS_COUNT)
    {
        ScriptContext_Enable();
        return;
    }
    data = gTasks[CreateTask(Task_ChangeObjectSize, 80)].data;
    tObjectId = objectEventId;
    tFrom = max(gSpecialVar_0x8005, 16);
    tTo = max(gSpecialVar_0x8006, 16);
    tFrames = gSpecialVar_0x8007;
}

// The local id of whatever stands at VAR_0x8004, VAR_0x8005
u16 GetPersonAt(void)
{
    u32 objectEventId = GetObjectEventIdByXY(gSpecialVar_0x8004 + MAP_OFFSET, gSpecialVar_0x8005 + MAP_OFFSET);

    if (objectEventId == OBJECT_EVENTS_COUNT)
        return LOCALID_NONE;
    return gObjectEvents[objectEventId].localId;
}

bool8 DidPlayerLeavePimmsLab(void)
{
    return gLastUsedWarp.mapGroup == MAP_GROUP(MAP_FRISCO_SPRINGS_PIMM_LAB) && gLastUsedWarp.mapNum == MAP_NUM(MAP_FRISCO_SPRINGS_PIMM_LAB);
}
