#ifndef GUARD_BOSS_INTRO_H
#define GUARD_BOSS_INTRO_H

#include "task.h"

// Registones: the card before a big fight, and the moves the bosses do when the fight starts. See src/boss_intro.c

struct BossFrame
{
    u8 frame;  // 0 is the normal picture, 1 the first extra one; or BOSS_LOOP
    u8 time;   // for BOSS_LOOP: the step to go back to
    u16 sound;
};

#define BOSS_LOOP 0xFF

struct BossIntro
{
    u16 trainerPic;
    u16 trainerId; // 0: everyone with this picture
    u16 color;
    const u8 *title;
    const u32 *const *frames;
    const struct BossFrame *steps;
};

bool32 HasBossIntro(u32 trainerId);
void Task_BossIntro(u8 taskId);
void SpriteCB_BossMove(struct Sprite *sprite);
bool32 TryStartBossMove(struct Sprite *sprite, u32 battler);

// The two tasks that have to survive the card
bool32 IsBattleTransitionTask(TaskFunc func);
bool32 IsBattleStartTask(TaskFunc func);

#endif // GUARD_BOSS_INTRO_H
