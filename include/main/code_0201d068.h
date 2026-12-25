#pragma once

#include "types.h"
#include "main/code_020194b8.h"

struct Unk0201d3b0;
struct Unk0201d700Z;
struct PictureFiles;
struct Unk0210bc6c;

struct Unk0201d3b0 {
    /* 00 */ s32 pad_00[8];
    /* 20 */ s32 mUnk_20;
    /* 24 */ s32 mUnk_24;
    /* 28 */ s32 mUnk_28;
    /* 2c */ s32 mUnk_2c;
    /* 30 */ s32 pad_30[1];
    /* 34 */ struct Unk0210bc6c *mUnk_34[1];
};

struct Unk0201d700Z {
    /* 00 */ s32 pad_00[4];
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 pad_14[2];
    /* 1c */ s32 mUnk_1c;
    /* 20 */ s32 mUnk_20;
    /* 24 */ s32 mUnk_24;
    /* 28 */ void (*mUnk_28)();
    /* 2c */ struct Unk0210bc6c *mUnk_2c[1];
    /* 30 */ struct Unk0210bc6c *mUnk_30;
    /* 34 */ struct Unk0210bc6c *mUnk_34;
    /* 38 */ struct Unk0210bc6c *mUnk_38;
    /* 3c */ struct Unk0210bc6c *mUnk_3c;
    /* 40 */ struct Unk0210bc6c *mUnk_40;
    /* 44 */ struct Unk0210bc6c *mUnk_44;
    /* 48 */ s32 pad_48[2];
    /* 50 */ struct Unk0210bc6c *mUnk_50;
    /* 54 */ struct Unk0210bc6c *mUnk_54;
    /* 58 */ struct Unk0210bc6c *mUnk_58;
    /* 5c */ struct Unk0210bc6c *mUnk_5c;
};

extern struct PictureFiles data_020d37a4;
extern struct PictureFiles data_020d380c;
extern u8 data_020d39ac[];
extern u8 data_020d3a14[];
extern u8 data_020d3a7c[];

void func_0201d068(void);
s32 func_0201d3b0(struct Unk0201d3b0 *a0);
void func_0201d400(void);
void func_0201d61c(s32 a0);
s32 func_0201d674(void);
void func_0201d700(struct Unk0201d700Z *a0);
