#pragma once

#include "types.h"
#include "main/code_020194b8.h"
#include "main/code_0206fccc.h"

struct Unk02071984X;
struct Unk02071e7c;
struct Unk020722b8S;
struct Unk020bfaf8;
struct Unk0210bc6c;

struct Unk02071984X {
    /* 00 */ void (*mUnk_00)();
    /* 04 */ s32 pad_04[3];
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 pad_14[2];
    /* 1c */ struct Unk0210bc6c *mUnk_1c;
    /* 20 */ s32 pad_20[1];
    /* 24 */ struct Unk02072ac8Z *mUnk_24;
    /* 28 */ s32 mUnk_28;
    /* 2c */ s32 mUnk_2c;
};

struct Unk02071e7c {
    /* 0 */ s32 mUnk_00;
    /* 4 */ s32 mUnk_04;
    /* 8 */ char *mUnk_08[5];
};

struct Unk020722b8S {
    /* 0 */ s32 mUnk_00;
    /* 4 */ s32 mUnk_04[8];
};

extern struct Unk020bfaf8 data_020bfaf8[];
extern char *data_020c1fb4[][5];
extern s32 data_02113ddc;
extern struct Unk02071e7c *data_02113de4;
extern struct Unk020722b8S *data_02113de8;
extern struct PictureFiles data_02113e54[];
extern struct PictureFiles data_02113ebc[];
extern struct PictureFiles data_02113f24[];
extern struct PictureFiles data_02113ff4[];

void func_020717b0(void);
void func_020717ec(void);
void *func_020718dc(void);
void func_02071984(void);
void func_02071af4(void);
void func_02071ba8(void);
void func_02071cb8(void);
void func_02071e7c(void);
void func_02072024(void);
