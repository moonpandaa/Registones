#ifndef GUARD_BATTLE_THEME_H
#define GUARD_BATTLE_THEME_H

void LoadBattleTextboxPalette(void);
void LoadHouseTextboxPalette(void);
void TintBattleMenuFrame(u32 offset);
void LoadThemedHealthboxPalette(void);
u32 GetLightOfColor(u16 color);
u16 GetShadeOfColor(u16 color, s32 goal);

#endif // GUARD_BATTLE_THEME_H
