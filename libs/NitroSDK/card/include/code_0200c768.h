#pragma once

#include "types.h"
#include "code_02004850.h"

struct Unk0200563c;
struct Unk0200c768Y;
struct Unk0200c768Z;
struct Unk0200cc94;
struct Unk0200d360B;
struct Unk020c4ca0;
struct Unk020c4d00;

struct Unk0200c768Z {
    /* 0 */ s32 pad_00[1];
};

struct Unk0200c768Y {
    /* 000 */ s32 *mUnk_00;
    /* 004 */ s32 pad_04[66];
    /* 10c */ struct Unk0200c768Z mUnk_10c;
    /* 110 */ s32 pad_110[1];
    /* 114 */ s32 mUnk_114;
};

struct Unk0200cc94 {
    /* 0 */ u8 pad_00[0x1];
};

struct Unk0200d360B {
    /* 000 */ s32 mUnk_00[128];
    /* 200 */ u8 mUnk_200[0x4];
};

struct Unk020c4ca0 {
    /* 00 */ s32 mUnk_00;
    /* 04 */ s32 mUnk_04;
    /* 08 */ u8 pad_08[0x4];
    /* 0c */ s32 mUnk_0c;
    /* 10 */ struct Unk0200cc94 *mUnk_10;
    /* 14 */ s32 mUnk_14;
    /* 18 */ s32 mUnk_18;
    /* 1c */ s32 mUnk_1c;
    /* 20 */ s32 mUnk_20;
    /* 24 */ s32 mUnk_24;
    /* 28 */ s32 mUnk_28;
    /* 2c */ s32 mUnk_2c;
    /* 30 */ s32 mUnk_30;
    /* 34 */ s32 mUnk_34;
    /* 38 */ s32 mUnk_38;
    /* 3c */ s32 mUnk_3c;
    /* 40 */ u8 mUnk_40;
};

struct Unk020c4d00 {
    /* 000 */ struct Unk020c4ca0 *mUnk_00;
    /* 004 */ s32 pad_04[1];
    /* 008 */ s32 mUnk_08;
    /* 00c */ s32 mUnk_0c;
    /* 010 */ s32 mUnk_10;
    /* 014 */ s32 mUnk_14;
    /* 018 */ s32 mUnk_18;
    /* 01c */ s32 pad_1c[1];
    /* 020 */ struct Unk0200d360B *mUnk_20;
    /* 024 */ u32 mUnk_24;
    /* 028 */ u32 mUnk_28;
    /* 02c */ s32 mUnk_2c;
    /* 030 */ s32 mUnk_30;
    /* 034 */ s32 mUnk_34;
    /* 038 */ s32 (*mUnk_38)();
    /* 03c */ s32 mUnk_3c;
    /* 040 */ s32 (*mUnk_40)();
    /* 044 */ struct Unk0200563c mUnk_44;
    /* 100 */ s32 pad_100[1];
    /* 104 */ struct Unk0200563c *mUnk_104;
    /* 108 */ s32 mUnk_108;
    /* 10c */ s32 mUnk_10c;
    /* 110 */ s32 mUnk_110;
    /* 114 */ s32 pad_114[3];
    /* 120 */ struct Unk0200cc94 mUnk_120;
    /* 121 */ u8 pad_121[0x3];
};

extern s32 data_020c4c9c;
extern struct Unk020c4d00 gAccessState;

s32 func_0200c768(void);
void func_0200c7c4(s32 a0);
