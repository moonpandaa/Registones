#ifndef GUARD_BOSS_INTRO_H
#define GUARD_BOSS_INTRO_H

#include "task.h"

// Registones: the card before a big fight, and the moves the bosses do when the fight starts. See src/boss_intro.c

struct BossFrame
{
    u8 frame;  // 0 is the normal picture, 1 the first extra one; or BOSS_LOOP
    u8 time;   // for BOSS_LOOP: the step to go back to
    u16 sound;
    // only on the card:
    u8 effect;
    s8 x;       // where the boss has moved to by the end of this step
    s8 y;
};

enum
{
    CARD_NONE,
    CARD_SHAKE, // the screen shakes
    CARD_GRAY,  // no colors, like an old television
    CARD_GRIP,  // the V and the S tremble
    CARD_THROW, // and are thrown at the screen, which cracks
    CARD_HEX,   // a hex draws itself over the screen
    CARD_SPACE, // the card turns into space, and everything that was written on it floats away
    CARD_PUMPKIN, // a pumpkin flies at the screen and blows a hole in it. That is the end of the card
    CARD_ERASE, // the next piece of the card is gone: the name, the VS, what runs behind it, the bar, the panel
    CARD_GLITCH, // the picture tears for a moment
    CARD_HACK,  // the boss leaves the card and looks out of the screen itself
    CARD_CUT,   // the card is cut in two
    CARD_SMASH, // everything that is written on the card jumps, and lands crooked
    CARD_LIFT,  // the letters rise and hover
    CARD_FLICK, // and are thrown off the screen
    // only in the battle, on the first step:
    BOSS_FROM_START, // the boss already looks like this when he comes in, and the battle waits until his moves are over
};

#define BOSS_LOOP 0xFF

struct BossIntro
{
    u16 trainerPic;
    u16 trainerId; // 0: everyone with this picture
    u16 color;
    const u8 *title; // NULL: no card at all; empty: only the name
    const u32 *const *frames;
    const struct BossFrame *steps;
    const struct BossFrame *cardSteps; // what happens on the card, if that is something else
    const u16 *cardPalette;            // for a card in other colors than the picture in the battle
};

bool32 HasBossIntro(u32 trainerId);
void Task_BossIntro(u8 taskId);
void SpriteCB_BossMove(struct Sprite *sprite);
bool32 TryStartBossMove(struct Sprite *sprite, u32 battler);
void LoadFirstBossFrame(u32 battler);
bool32 IsBattleWaitingForBoss(struct Sprite *sprite);

// The two tasks that have to survive the card
bool32 IsBattleTransitionTask(TaskFunc func);
bool32 IsBattleStartTask(TaskFunc func);

#endif // GUARD_BOSS_INTRO_H
