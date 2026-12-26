#ifndef GUARD_GOO_H
#define GUARD_GOO_H

#include "task.h"

#define ANIM_GOO_RISES 4 // after the four faces

// Free in both of the tasks in trainer_see.c that reveal a buried trainer
#define tGooTimer      data[5]
#define tCameOutOfGoo  data[6]

bool32 IsGooGym(void);
void LoadGooPalette(void);
bool32 IsHiddenInGoo(struct ObjectEvent *objEvent);
void GooWatchesPlayer(struct ObjectEvent *objEvent, struct Sprite *sprite);
bool32 RiseOutOfGoo(struct Task *task, struct ObjectEvent *trainerObj);
bool32 LeapOutOfGoo(struct Task *task, struct ObjectEvent *trainerObj);

#endif // GUARD_GOO_H
