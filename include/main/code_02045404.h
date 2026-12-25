#pragma once

#include "types.h"

struct Unk02045844Z;
struct Unk02045a80Z;
struct Unk02045f20;
struct Unk0210bc6c;
struct Unk0210ef60;

struct Unk02045844Z {
    /* 00 */ s32 pad_00[9];
    /* 24 */ s32 mUnk_24;
    /* 28 */ s32 pad_28[2];
    /* 30 */ s16 mUnk_30;
    /* 32 */ s16 mUnk_32;
    /* 34 */ s32 pad_34[1];
    /* 38 */ u16 mUnk_38[1];
};

struct Unk02045a80Z {
    /* 00 */ s32 (*mUnk_00)();
    /* 04 */ s32 pad_04[8];
    /* 24 */ s32 mUnk_24;
    /* 28 */ s32 pad_28[2];
    /* 30 */ s16 mUnk_30;
    /* 32 */ s16 mUnk_32;
    /* 34 */ s16 mUnk_34;
    /* 36 */ s16 mUnk_36;
    /* 38 */ s16 mUnk_38[1];
};

struct Unk02045f20 {
    /* 0 */ u8 pad_00[0x8];
    /* 8 */ u16 mUnk_08;
};

struct Unk0210ef60 {
    /* 00 */ struct Unk0210bc6c *mUnk_00[20];
    /* 50 */ struct Unk0210bc6c *mUnk_50;
    /* 54 */ u8 pad_54[0x14];
    /* 68 */ struct Unk0210bc6c *mUnk_68;
    /* 6c */ struct Unk0210bc6c *mUnk_6c;
    /* 70 */ struct Unk02045f20 *mUnk_70;
};

extern s32 data_020b8bec[];
extern s32 data_0210ef28;
extern s16 data_0210ef2c[];
extern s16 data_0210ef38[];
extern struct Unk0210ef60 data_0210ef60;

s32 func_02045404(s32 a0, s32 a1);
void func_020454a0(void);
s32 func_0204556c(void);
void func_02045644(void);
void func_02045678(void);
void func_02045844(void);
void func_02045a80(s32 a0);
