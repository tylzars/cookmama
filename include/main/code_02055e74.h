#pragma once

#include "types.h"
#include "main/code_0201c690.h"

struct PictureSource;
struct Unk02055e74X;
struct Unk020562d8Y;
struct Unk020562d8Z;
struct Unk0205632cY;
struct Unk020564bcZ;
struct Unk02056568Z;
struct Unk0210bc6c;

struct Unk02055e74X {
    /* 00 */ s32 pad_00[7];
    /* 1c */ struct Unk0210bc6c *mUnk_1c;
    /* 20 */ struct Unk0210bc6c *mUnk_20;
    /* 24 */ struct Unk0210bc6c *mUnk_24;
    /* 28 */ struct Unk0210bc6c *mUnk_28;
};

struct Unk020562d8Y {
    /* 00 */ s32 pad_00[4];
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 pad_14[2];
    /* 1c */ struct Unk0210bc6c *mUnk_1c;
    /* 20 */ struct Unk0210bc6c *mUnk_20;
    /* 24 */ struct Unk020562d8Z *mUnk_24;
    /* 28 */ s32 mUnk_28;
};

struct Unk020562d8Z {
    /* 00 */ s32 pad_00[14];
    /* 38 */ s32 mUnk_38;
};

struct Unk0205632cY {
    /* 00 */ void (*mUnk_00)();
    /* 04 */ s32 pad_04[6];
    /* 1c */ struct Unk0210bc6c *mUnk_1c;
    /* 20 */ struct Unk0210bc6c *mUnk_20;
    /* 24 */ s32 pad_24[1];
    /* 28 */ s32 mUnk_28;
};

struct Unk020564bcZ {
    /* 00 */ s32 pad_00[4];
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 pad_14[8];
    /* 34 */ s32 mUnk_34;
    /* 38 */ s32 mUnk_38;
};

struct Unk02056568Z {
    /* 00 */ void (*mUnk_00)();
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

extern struct PictureFiles data_02111630;
extern void (*data_02111698)();
extern struct PictureFiles data_02111704;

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
