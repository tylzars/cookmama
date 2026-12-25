#pragma once

#include "types.h"
#include "main/code_020194b8.h"
#include "main/code_0201c690.h"

struct Unk0201d3b0;
struct Unk0202fb94Z;
struct Unk02030368Z;
struct Unk020d34c4;
struct Unk0210bc6c;

struct Unk0202fb94Z {
    /* 00 */ s32 pad_00[7];
    /* 1c */ s32 mUnk_1c;
    /* 20 */ s32 mUnk_20;
    /* 24 */ s32 mUnk_24;
    /* 28 */ struct Unk0210bc6c *mUnk_28;
    /* 2c */ struct Unk0210bc6c *mUnk_2c;
    /* 30 */ struct Unk0210bc6c *mUnk_30;
    /* 34 */ struct Unk0210bc6c *mUnk_34;
    /* 38 */ s32 pad_38[4];
    /* 48 */ struct Unk0210bc6c *mUnk_48;
    /* 4c */ struct Unk0210bc6c *mUnk_4c;
    /* 50 */ struct Unk0210bc6c *mUnk_50;
};

struct Unk02030368Z {
    /* 00 */ s32 pad_00[4];
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 pad_14[3];
    /* 20 */ s32 mUnk_20;
    /* 24 */ s32 pad_24[3];
    /* 30 */ struct Unk0210bc6c *mUnk_30;
};

struct Unk020819c8B {
    /* 00 */ s32 mUnk_00[7];
};

struct Unk020819c8 {
    /* 00 */ struct Unk020819c8B mUnk_00[2];
};

struct Unk02081a00 {
    /* 00 */ struct Unk020226d0 mUnk_00[7];
};

extern struct Unk020819c8 data_020819c8;
extern struct Unk02081a00 data_02081a00;
extern u8 data_02081b18[];
extern u8 data_020b0130[];
extern u8 data_020b0154[];
extern s32 data_0210aeb8;
extern s32 (*data_0210aebc)();
extern struct Unk020d34c4 data_0210aec0;
extern u8 data_0210af28[];
extern u8 data_0210aff8[];
extern u8 data_0210b060[];
extern u8 data_0210b0c8[];
extern s16 data_0210b198;
extern s32 data_0210b19c;

s32 func_0202f8e4(struct Unk0201d3b0 *a0);
void func_0202f934(void);
void func_0202fb50();
void func_0202fb94(struct Unk0202fb94Z *a0);
void func_0202fd50(void);
void func_02030054(void);
void func_0203009c(void);
s32 func_0203014c(void);
s32 func_020301b4(void);
void func_0203022c(void);
void func_0203026c(void);
void func_020302a0(void);
void func_02030368(void);
s32 func_0203047c(void);
void func_0203048c(void);
void func_020304b8(void);
s16 *func_02030578(void);
