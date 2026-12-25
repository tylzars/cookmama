#pragma once

#include "types.h"
#include "main/code_020194b8.h"
#include "main/code_0201c690.h"

struct Unk020552c0Z;
struct Unk02056b40Y;
struct Unk02056c6cZ;
struct Unk02056d48Z;
struct Unk02056e00X;
struct Unk02056e00Y;
struct Unk02056e00Z;
struct Unk02057280X;
struct Unk02057754Y;
struct Unk020d34c4;
struct Unk0210bc6c;
struct Unk02111840B;

struct Unk02056b40Y {
    /* 00 */ s32 pad_00[7];
    /* 1c */ struct Unk0210bc6c *mUnk_1c;
    /* 20 */ struct Unk0210bc6c *mUnk_20;
    /* 24 */ struct Unk0210bc6c *mUnk_24;
    /* 28 */ struct Unk0210bc6c *mUnk_28;
};

struct Unk02056c6cZ {
    /* 00 */ s32 pad_00[9];
    /* 24 */ void (**mUnk_24)();
    /* 28 */ s32 mUnk_28;
};

struct Unk02056d48Z {
    /* 00 */ struct Unk020226d0 mUnk_00[3];
};

struct Unk02056e00Z {
    /* 0 */ s32 pad_00[7];
};

struct Unk02056e00X {
    /* 0 */ struct Unk02056e00Z mUnk_00;
};

struct Unk02056e00Y {
    /* 00 */ struct Unk02056e00Z mUnk_00;
    /* 1c */ s32 pad_1c[1];
};

struct Unk02057754Y {
    /* 00 */ s32 pad_00[7];
    /* 1c */ struct Unk020552c0Z *mUnk_1c;
    /* 20 */ struct Unk020552c0Z *mUnk_20;
};

struct Unk02057280X {
    /* 00 */ void (*mUnk_00)();
    /* 04 */ s32 pad_04[3];
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 pad_14[2];
    /* 1c */ struct Unk0210bc6c *mUnk_1c;
    /* 20 */ struct Unk0210bc6c *mUnk_20;
    /* 24 */ s32 mUnk_24;
    /* 28 */ u16 mUnk_28;
    /* 2a */ u16 mUnk_2a;
    /* 2c */ s32 mUnk_2c;
    /* 30 */ s32 mUnk_30;
    /* 34 */ s32 mUnk_34;
};

struct Unk02111840B {
    /* 0 */ u16 mUnk_00;
    /* 2 */ u16 mUnk_02;
};

extern struct Unk02056e00X data_02083cb0;
extern struct Unk02056d48Z data_02083ccc;
extern struct Unk020d34c4 data_0211169c;
extern struct Unk020d34c4 data_0211176c;
extern struct Unk020d34c4 data_021117d4;
extern void (*data_0211183c)();
extern struct Unk02111840B *data_02111840;
extern struct Unk020d34c4 data_02111844;

void func_02056b40(void);
void func_02056c6c(void);
void func_02056d14(void);
void func_02056d48(void);
s32 func_02056e00(void);
void func_02056e88(void);
void func_02056ea4(void);
void func_02056ee0(void);
void func_02056f88(void);
void func_02056fac(s32 a0, s32 a1);
void func_020570a8(void);
s32 func_02057128(s32 a0, s32 a1);
void func_02057280(void);
void func_02057724(void);
void func_02057754(void);
