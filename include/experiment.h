#ifndef GUARD_EXPERIMENT_H
#define GUARD_EXPERIMENT_H

void TintPalettesWithLabLight(u16 offset, u32 count, bool32 skipFaded);
void SetLabLight(void);
void SplitMeteor(void);
void ShowStartersForm(void);
void StartStarterBattle(void);

// OBJ_EVENT_GFX_LAB_METEOR: everything before this is the quiet rock, whichever way it faces
#define LAB_METEOR_ANIM_HOT   20
#define LAB_METEOR_ANIM_WHITE 21

#endif // GUARD_EXPERIMENT_H
