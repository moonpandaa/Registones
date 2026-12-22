#ifndef GUARD_POST_GAME_H
#define GUARD_POST_GAME_H

bool32 IsRegiBackHome(u32 stone);
u32 GetPostGameLevelCap(void);
u16 CountCaughtRegis(void);
void BufferRegiTracker(void);
void SetGauntletStones(void);
void SetArnimFace(void);
void SetBunkerBlocks(void);
void LeaveCompanionBehind(void);

#endif // GUARD_POST_GAME_H
