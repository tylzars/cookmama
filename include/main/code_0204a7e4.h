#pragma once

#include "types.h"

struct Unk0204a7e4Z;
struct Unk020b9878;

struct Unk0204a7e4Z {
    /* 0 */ s32 mUnk_00[4];
};

struct Unk020b9878 {
    /* 0 */ u8 pad_00[0x4];
    /* 4 */ u16 mUnk_04;
    /* 6 */ u8 pad_06[0x72];
};

extern u8 data_02083254[];
extern u8 data_02083268[];
extern u8 data_0208327c[];
extern u8 data_020b94c4[];
extern u16 data_0210faa0;
extern struct Unk020b9878 *data_0210faa4;
extern u8 data_0210fab0[];
extern u8 data_0210fd20[];
extern u8 data_0210fd88[];

void func_0204a7e4(void);
