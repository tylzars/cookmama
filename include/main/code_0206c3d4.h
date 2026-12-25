#pragma once

#include "types.h"
#include "main/code_020194b8.h"
#include "main/code_0201c690.h"

struct Unk0210bc6c;
struct Unk02025f2cZ;
struct Unk0202f35c;
struct Unk0206c3d4Y;
struct Unk0206c3d4Z;
struct Unk0206c8d4Z;
struct Unk020d34c4;
struct Unk0211372cB;

struct Unk0206c3d4Y {
    /* 00 */ s32 pad_00[4];
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 pad_14[2];
    /* 1c */ struct Unk0210bc6c *mUnk_1c;
    /* 20 */ struct Unk0206c3d4Z *mUnk_20;
    /* 24 */ s32 pad_24[1];
    /* 28 */ s32 mUnk_28;
};

struct Unk0206c3d4Z {
    /* 00 */ s32 pad_00[18];
    /* 48 */ s32 mUnk_48;
    /* 4c */ s32 mUnk_4c;
};

struct Unk0206c8d4Z {
    /* 00 */ void (*mUnk_00)();
    /* 04 */ s32 pad_04[6];
    /* 1c */ struct Unk0202f35c *mUnk_1c;
};

struct Unk0211372cB {
    /* 00 */ void (*mUnk_00)();
    /* 04 */ s32 pad_04[4];
    /* 14 */ void (*mUnk_14)();
    /* 18 */ s32 pad_18[1];
    /* 1c */ struct Unk0210bc6c *mUnk_1c[3];
    /* 28 */ s32 *mUnk_28;
    /* 2c */ s32 mUnk_2c;
    /* 30 */ s32 mUnk_30;
    /* 34 */ s32 mUnk_34;
};

extern u8 data_020bed98[];
extern struct Unk020d34c4 data_02113524;
extern struct Unk020d34c4 data_0211358c;
extern struct Unk020d34c4 data_0211365c;
extern struct Unk020d34c4 data_021136c4;
extern struct Unk0211372cB *data_0211372c;
extern struct Unk020d34c4 data_02113730;

void func_0206c3d4(void);
void func_0206c454(void);
void func_0206c5e8(void);
void func_0206c8d4(void);
void func_0206c93c(void);
void func_0206c970(void);
s32 func_0206c9f8(void);
void func_0206ca80(void);
void func_0206ca9c(void);
void func_0206cad8(void);
s32 func_0206cb6c(void);
void func_0206cba8(void);
struct Unk0210bc6c *func_0206cc54(void);
void func_0206cd50(void);
void func_0206cd7c(void);
void func_0206cd90(void);
void func_0206cdf8(void);
void func_0206ce20(s32 *a0, s32 a1, s32 a2);
void func_0206ce78(void *a0, s32 a1);
