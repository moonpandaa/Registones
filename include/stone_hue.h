#ifndef GUARD_STONE_HUE_H
#define GUARD_STONE_HUE_H

void TintPalettesWithStoneHue(u16 offset, u32 count, bool32 skipFaded, bool32 isMap);
void TryCreateStoneGlow(void);
void DoStoneGlowEffect(void);
void DrainStoneHue(void);
void ShiftRoomHue(void);
void TurnRoomRed(void);
void KeepRoomRed(void);
void TurnRoomBack(void);
void PutRegiToSleep(void);
void WakeRegi(void);
void BlockSidesOfPile(void);
void DarkenRegiRoom(void);
void ShowRegiTrueForm(void);
void SwirlSpaceGem(void);
void RegiRoars(void);

// OBJ_EVENT_GFX_POWER_PILE: everything before this is the sleeping pile, whichever way it faces
#define POWER_PILE_ANIM_STIRS  20
#define POWER_PILE_ANIM_BUILDS 21
#define POWER_PILE_ANIM_ROARS  22
#define POWER_PILE_ANIM_AWAKE  23

#endif // GUARD_STONE_HUE_H
