#pragma once

#include "types.h"
#include "main/code_020194b8.h"

struct Unk0210bc6c;
struct Unk020722b8W;
struct Unk02072ac8Z;
struct PictureFiles;

struct Unk020722b8W {
    /* 00 */ void (*mUnk_00)();
    /* 04 */ s32 pad_04[6];
    /* 1c */ struct Unk02072ac8Z *mUnk_1c;
    /* 20 */ struct Unk0210bc6c *mUnk_20;
    /* 24 */ struct Unk0210bc6c *mUnk_24;
    /* 28 */ s32 mUnk_28;
    /* 2c */ s32 mUnk_2c;
    /* 30 */ s32 mUnk_30;
    /* 34 */ s32 mUnk_34;
    /* 38 */ s32 mUnk_38;
};

struct Unk02072ac8Z {
    /* 00 */ void (*mUnk_00)();
    /* 04 */ s32 pad_04[3];
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 pad_14[2];
    /* 1c */ struct Unk0210bc6c *mUnk_1c;
    /* 20 */ struct Unk0210bc6c *mUnk_20;
    /* 24 */ s32 mUnk_24[8];
    /* 44 */ s32 mUnk_44;
    /* 48 */ s32 mUnk_48;
    /* 4c */ s32 mUnk_4c;
    /* 50 */ s32 mUnk_50;
    /* 54 */ s32 mUnk_54;
};

extern void (*data_02113de0)();
extern struct PictureFiles data_02113dec;
extern struct PictureFiles data_02113f8c[];

void func_02072074(void);
void func_0207225c(void);
void func_020722b8(void);
void func_02072578(void);
void func_0207259c(void);
void func_02072848(void);
void func_02072944(void);
void func_020729a4(void);
void func_020729e8(void);
void func_02072ac8(void);
void func_02072c7c(void);
