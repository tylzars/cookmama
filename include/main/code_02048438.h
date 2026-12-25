#pragma once

#include "types.h"
#include "main/code_020194b8.h"

struct Unk02048438Y;
struct Unk02048438Z;
struct Unk02048730W;
struct Unk02048730Y;
struct Unk02048730Z;
struct Unk02048814V;
struct Unk02048814W;
struct Unk02048814Z;
struct Unk020489c8U;
struct Unk020489c8Z;
struct Unk02048c94;
struct Unk020d34c4;
struct Unk0210bc6c;
struct Unk0210f608;

struct Unk02048438Y {
    /* 00 */ s32 (*mUnk_00)();
    /* 04 */ s32 pad_04[9];
    /* 28 */ s32 mUnk_28;
    /* 2c */ u8 pad_2c[0x6];
    /* 32 */ s16 mUnk_32;
    /* 34 */ s16 mUnk_34[16];
    /* 54 */ u16 mUnk_54[1];
};

struct Unk02048438Z {
    /* 0 */ u8 pad_00[0xa];
    /* a */ s16 mUnk_0a;
};

struct Unk02048730W {
    /* 00 */ struct Unk0210bc6c *mUnk_00[57];
    /* e4 */ struct Unk02048730Y *mUnk_e4;
};

struct Unk02048730Y {
    /* 0 */ u8 pad_00[0x6];
    /* 6 */ s16 mUnk_06;
};

struct Unk02048730Z {
    /* 00 */ s32 (*mUnk_00)();
    /* 04 */ s32 pad_04[9];
    /* 28 */ s32 mUnk_28;
    /* 2c */ s32 pad_2c[2];
    /* 34 */ s16 mUnk_34[1];
};

struct Unk02048814V {
    /* 00 */ struct Unk0210bc6c *mUnk_00[1];
    /* 04 */ struct Unk0210bc6c *mUnk_04;
    /* 08 */ s32 pad_08[27];
    /* 74 */ struct Unk02048814W *mUnk_74;
    /* 78 */ s32 pad_78[27];
    /* e4 */ struct Unk0210bc6c *mUnk_e4;
};

struct Unk02048814W {
    /* 0 */ u8 pad_00[0xa];
    /* a */ s16 mUnk_0a;
};

struct Unk02048814Z {
    /* 00 */ s32 (*mUnk_00)();
    /* 04 */ s32 pad_04[8];
    /* 24 */ s32 mUnk_24;
    /* 28 */ s32 mUnk_28;
    /* 2c */ s32 pad_2c[1];
    /* 30 */ s16 mUnk_30;
    /* 32 */ u8 pad_32[0x2];
    /* 34 */ s16 mUnk_34[1];
};

struct Unk020489c8U {
    /* 00 */ struct Unk0210bc6c *mUnk_00[1];
    /* 04 */ struct Unk0210bc6c *mUnk_04;
    /* 08 */ s32 pad_08[55];
    /* e4 */ struct Unk0210bc6c *mUnk_e4;
};

struct Unk020489c8Z {
    /* 00 */ s32 (*mUnk_00)();
    /* 04 */ s32 pad_04[8];
    /* 24 */ s32 mUnk_24;
    /* 28 */ s32 mUnk_28;
    /* 2c */ s32 mUnk_2c;
    /* 30 */ s16 mUnk_30;
    /* 32 */ s16 mUnk_32;
    /* 34 */ u16 mUnk_34[1];
};

struct Unk02048c94 {
    /* 0 */ u8 pad_00[0xa];
    /* a */ s16 mUnk_0a;
};

struct Unk0210f608 {
    /* 00 */ struct Unk0210bc6c *mUnk_00;
    /* 04 */ struct Unk0210bc6c *mUnk_04;
    /* 08 */ u8 pad_08[0x6c];
    /* 74 */ struct Unk02048c94 *mUnk_74;
    /* 78 */ u8 pad_78[0x6c];
    /* e4 */ struct Unk0210bc6c *mUnk_e4;
};

extern u8 data_0210f60c[];
extern struct Unk020d34c4 data_0210f708;
extern struct Unk020d34c4 data_0210f770;

void func_02048438(void);
void func_02048730(void);
void func_02048814(void);
void func_020489c8(void);
void func_02048bd4(void);
