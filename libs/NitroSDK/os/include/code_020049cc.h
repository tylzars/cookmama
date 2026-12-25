#pragma once

#include "types.h"

struct Unk0200563c;
struct Unk020c2c14;

struct Unk020c2c14 {
    /* 0 */ u16 mUnk_00;
    /* 2 */ u16 mUnk_02;
    /* 4 */ struct Unk0200563c *mUnk_04;
    /* 8 */ struct Unk0200563c *mUnk_08;
    /* c */ s32 (*mUnk_0c)();
};

s32 OS_GetProcMode(void);
struct Unk0200563c *OS_SaveContext(struct Unk0200563c *a0);
extern struct Unk0200563c *OSi_RescheduleCount;
extern struct Unk020c2c14 OSi_ThreadInfo;
extern s32 (*data_020c2c08)();
extern struct Unk0200563c **data_020c2c0c;
void OS_LoadContext(u8 *);

void OSi_RescheduleThread(void);
