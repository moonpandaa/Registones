#ifndef GUARD_WESTVILLE_H
#define GUARD_WESTVILLE_H

bool32 IsWestvilleBlackAndWhite(void);
void SnapBlackAndWhiteStrength(void);
void UpdateBlackAndWhiteStrength(void);
bool32 TransferPlttBufferInBlackAndWhite(void);
void GreyOutBattleBackground(u32 offset, u32 count);
void BringColorsBack(void);
void KeepObjectInColor(void);

#endif // GUARD_WESTVILLE_H
