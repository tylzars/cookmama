#pragma once

#include "types.h"
#include "main/code_020194b8.h"

struct Unk020418e0X;
struct Unk020418e0Z;
struct Unk02041d78Z;
struct Unk02041fbcY;
struct Unk02041fbcZ;
struct Unk020d34c4;
struct Unk0210bc6c;

struct Unk020418e0X {
    /* 00 */ struct Unk0210bc6c *mUnk_00[10];
    /* 28 */ void *mUnk_28;
    /* 2c */ s32 pad_2c[7];
    /* 48 */ struct Unk0210bc6c *mUnk_48;
};

struct Unk020418e0Z {
    /* 00 */ s32 pad_00[7];
    /* 1c */ s32 mUnk_1c;
    /* 20 */ s32 pad_20[2];
    /* 28 */ s16 mUnk_28;
    /* 2a */ s16 mUnk_2a;
    /* 2c */ u16 mUnk_2c;
    /* 2e */ s16 mUnk_2e;
    /* 30 */ s32 pad_30[2];
    /* 38 */ u16 mUnk_38;
    /* 3a */ u16 mUnk_3a;
    /* 3c */ u8 pad_3c[0x6];
    /* 42 */ s16 mUnk_42;
    /* 44 */ s16 mUnk_44;
    /* 46 */ u8 pad_46[0x2];
    /* 48 */ s16 mUnk_48;
    /* 4a */ u8 pad_4a[0x6];
    /* 50 */ s32 mUnk_50;
};

struct Unk02041d78Z {
    /* 00 */ s32 (*mUnk_00)();
    /* 04 */ s32 pad_04[6];
    /* 1c */ s32 mUnk_1c;
    /* 20 */ s32 mUnk_20;
    /* 24 */ u8 pad_24[0x4];
    /* 28 */ s16 mUnk_28;
    /* 2a */ s16 mUnk_2a;
    /* 2c */ s16 mUnk_2c;
    /* 2e */ s16 mUnk_2e;
    /* 30 */ u8 pad_30[0x8];
    /* 38 */ s16 mUnk_38;
    /* 3a */ s16 mUnk_3a;
    /* 3c */ s16 mUnk_3c;
    /* 3e */ s16 mUnk_3e;
};

struct Unk02041fbcY {
    /* 00 */ s32 pad_00[7];
    /* 1c */ s16 mUnk_1c;
};

struct Unk02041fbcZ {
    /* 00 */ s32 (*mUnk_00)();
    /* 04 */ s32 pad_04[7];
    /* 20 */ s32 mUnk_20;
    /* 24 */ u8 pad_24[0x6];
    /* 2a */ s16 mUnk_2a;
    /* 2c */ s16 mUnk_2c;
    /* 2e */ u8 pad_2e[0xa];
    /* 38 */ s16 mUnk_38;
    /* 3a */ s16 mUnk_3a;
    /* 3c */ s16 mUnk_3c;
    /* 3e */ s16 mUnk_3e;
    /* 40 */ s16 mUnk_40;
};

extern struct Unk020d34c4 data_0210e418;
extern struct Unk020d34c4 data_0210e480;

void func_020418e0(void);
void func_02041d78(void);
void func_02041fbc(void);
