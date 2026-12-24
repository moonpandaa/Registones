#ifndef GUARD_TALK_H
#define GUARD_TALK_H

void Talk_Begin(u8 *str);
void Talk_LoadColors(void);
void LoadPhoneColors(void);
const u16 *GetColorsOfPerson(const u8 *name);
const u8 *Talk_NextPage(const u8 *str);
void Talk_SetSpeaker(const u8 *name);
void Talk_Letter(const u8 *str, u32 character);
void Talk_End(void);
void Talk_EndPage(const u8 *str);

#endif // GUARD_TALK_H
