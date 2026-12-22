#include "global.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "fieldmap.h"
#include "constants/event_objects.h"

// Registones: "Dinner at Last", part 2. The race down MT. MUSPEL against JONNY.
// VAR_LAST_TALKED can't be trusted at the finish line, so both take his local id in VAR_0x8005.

// Script use: setvar VAR_0x8004, TRUE or FALSE; setvar VAR_0x8005, <local id>; special SetJonnyOnFire
void SetJonnyOnFire(void)
{
    u32 objectId = GetObjectEventIdByLocalId(gSpecialVar_0x8005);

    if (objectId < OBJECT_EVENTS_COUNT)
    {
        ObjectEventSetGraphicsId(&gObjectEvents[objectId], gSpecialVar_0x8004 ? OBJ_EVENT_GFX_JONNY_FIRE : OBJ_EVENT_GFX_JONNY);
        ObjectEventTurn(&gObjectEvents[objectId], gObjectEvents[objectId].facingDirection); // draws the new picture
    }
}

// Where he is decides it, not whether his movement is over: any other script stops that.
// Script use: setvar VAR_0x8005, <local id>; specialvar VAR_RESULT, IsJonnyAtTheBottom
bool16 IsJonnyAtTheBottom(void)
{
    u32 objectId = GetObjectEventIdByLocalId(gSpecialVar_0x8005);

    return objectId < OBJECT_EVENTS_COUNT && gObjectEvents[objectId].currentCoords.y - MAP_OFFSET >= 35;
}
