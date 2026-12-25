#pragma once

#include "types.h"
#include "main/code_0201c690.h"

struct Unk02025f2cZ;
struct Unk02055e74X;
struct Unk020560c4X;
struct Unk02056130X;
struct Unk02056130Y;
struct Unk02056130Z;
struct Unk020562d8Y;
struct Unk020562d8Z;
struct Unk0205632cY;
struct Unk0205632cZ;
struct Unk020564bcZ;
struct Unk02056568Z;
struct Unk0210bc6c;
struct Unk0210c0bc;

struct Unk02055e74X {
    /* 00 */ s32 pad_00[7];
    /* 1c */ struct Unk0210c0bc *mUnk_1c;
    /* 20 */ struct Unk0210c0bc *mUnk_20;
    /* 24 */ struct Unk0210c0bc *mUnk_24;
    /* 28 */ struct Unk0210c0bc *mUnk_28;
};

struct Unk020560c4X {
    /* 0 */ struct Unk02025f2cZ mUnk_00;
};

struct Unk02056130Z {
    /* 0 */ s32 pad_00[7];
};

struct Unk02056130X {
    /* 0 */ struct Unk02056130Z mUnk_00;
};

struct Unk02056130Y {
    /* 00 */ struct Unk02056130Z mUnk_00;
    /* 1c */ s32 pad_1c[1];
};

struct Unk020562d8Y {
    /* 00 */ s32 pad_00[4];
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 pad_14[2];
    /* 1c */ u8 mUnk_1c[0x4];
    /* 20 */ u8 mUnk_20[0x4];
    /* 24 */ struct Unk020562d8Z *mUnk_24;
    /* 28 */ s32 mUnk_28;
};

struct Unk020562d8Z {
    /* 00 */ s32 pad_00[14];
    /* 38 */ s32 mUnk_38;
};

struct Unk0205632cY {
    /* 00 */ s32 (*mUnk_00)();
    /* 04 */ s32 pad_04[6];
    /* 1c */ struct Unk0205632cZ *mUnk_1c;
    /* 20 */ struct Unk0205632cZ *mUnk_20;
    /* 24 */ s32 pad_24[1];
    /* 28 */ s32 mUnk_28;
};

struct Unk0205632cZ {
    /* 0 */ u8 pad_00[0x6];
    /* 6 */ s16 mUnk_06;
    /* 8 */ s16 mUnk_08;
    /* a */ u16 mUnk_0a;
};

struct Unk020564bcZ {
    /* 00 */ s32 pad_00[4];
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 pad_14[8];
    /* 34 */ s32 mUnk_34;
    /* 38 */ s32 mUnk_38;
};

struct Unk02056568Z {
    /* 00 */ s32 (*mUnk_00)();
    /* 04 */ s32 pad_04[6];
    /* 1c */ struct Unk0210bc6c *mUnk_1c;
    /* 20 */ struct Unk0210bc6c *mUnk_20;
    /* 24 */ struct Unk0210bc6c *mUnk_24;
    /* 28 */ s32 pad_28[1];
    /* 2c */ s32 mUnk_2c;
    /* 30 */ s32 mUnk_30;
    /* 34 */ s32 mUnk_34;
    /* 38 */ s32 mUnk_38;
    /* 3c */ s32 mUnk_3c;
};

extern struct Unk02056130X data_02083c6c;
extern struct Unk020560c4X data_02083c88;
extern u8 data_02111630[];
extern void (*data_02111698)();
extern struct Unk020d34c4 data_02111704;

void func_02055e74(void);
void func_0205602c(void);
void func_02056090(void);
void func_020560c4(void);
s32 func_02056130(void);
void func_020561b8(void);
void func_020561d4(void);
void func_02056210(void);
void func_020562d8(void);
void func_0205632c(void);
void func_020564bc(void);
void func_02056568(void);
void func_02056afc(void);
