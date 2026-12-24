#ifndef GUARD_RICHARDS_ARMS_H
#define GUARD_RICHARDS_ARMS_H

void CreateFlyingCars(void);
u32 GetFlyingCarsPalette(void);
void HideFlyingCars(void);
// Where MAGNEZONE stands on the screen
#define MAGNEZONE_X 89
#define MAGNEZONE_Y 75

void CreateRichardsArm(u32 richardsSpriteId, u32 magnezoneSpriteId);
void ReachForMagnezone(void);
void PullMagnezoneIn(void);

#endif // GUARD_RICHARDS_ARMS_H
