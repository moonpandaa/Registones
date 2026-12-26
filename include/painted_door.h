#ifndef GUARD_PAINTED_DOOR_H
#define GUARD_PAINTED_DOOR_H

enum PaintedDoorStyle
{
    PAINTED_DOOR_SWING_LEFT,  // One leaf, hinge on the left
    PAINTED_DOOR_SWING_RIGHT, // One leaf, hinge on the right
    PAINTED_DOOR_DOUBLE,      // Two leaves that swing to their own side
    PAINTED_DOOR_SLIDE,       // Two panels that slide into the walls
    PAINTED_DOOR_SLIDE_ONE,   // One panel that slides to the left
};

// Where the leaf of a door is, in pixels from the top left corner of the block that has the warp.
// Right and bottom are one past the leaf. It may touch at most 16 tiles.
struct PaintedDoor
{
    s8 left;
    s8 top;
    s8 right;
    s8 bottom;
    u8 style;
};

#define PAINTED_DOOR_FRAMES 3

void DrawPaintedDoor(const struct PaintedDoor *door, u32 frame, s32 x, s32 y);
void DrawPaintedDoorClosed(const struct PaintedDoor *door, s32 x, s32 y);

#endif // GUARD_PAINTED_DOOR_H
