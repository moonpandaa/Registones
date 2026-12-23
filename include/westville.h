#ifndef GUARD_WESTVILLE_H
#define GUARD_WESTVILLE_H

// VAR_POST_GAME_STATE: VICTOR takes her, and she comes home
#define WESTVILLE_LOSES_SCARLET 30
#define WESTVILLE_GETS_SCARLET_BACK 37
#define KAISERS_TITAN_BEGINS 35
#define EXPO_CITY_GETS_RICHARDS_BACK 38
#define KAISERS_TITAN_ENDS 39

bool32 IsKaisersTitan(void);
bool32 IsWestvilleBlackAndWhite(void);
bool32 IsEverybodyHumming(void);
void SnapBlackAndWhiteStrength(void);
void UpdateBlackAndWhiteStrength(void);
bool32 TransferPlttBufferInBlackAndWhite(void);
void GreyOutBattleBackground(u32 offset, u32 count);
void BringColorsBack(void);
void KeepObjectInColor(void);

#endif // GUARD_WESTVILLE_H
