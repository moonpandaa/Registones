#ifndef GUARD_STONE_HUE_H
#define GUARD_STONE_HUE_H

void TintPalettesWithStoneHue(u16 offset, u32 count, bool32 skipFaded);
void TryCreateStoneGlow(void);
void DoStoneGlowEffect(void);
void DrainStoneHue(void);
void ShiftRoomHue(void);
void TurnRoomRed(void);
void KeepRoomRed(void);
void TurnRoomBack(void);

#endif // GUARD_STONE_HUE_H
