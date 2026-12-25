#pragma once

#include "types.h"
#include "main/code_020194b8.h"
#include "main/code_0201c690.h"

struct Unk0205ba0cY;
struct Unk0205da78Y;
struct Unk0205df24Y;
struct Unk0205e204Z;
struct Unk0205e284X;
struct Unk0205e284Y;
struct Unk0205e284Z;
struct Unk0205e4d8Y;
struct Unk020d34c4;
struct Unk0210bc6c;

struct Unk0205da78Y {
    /* 00 */ void (*mUnk_00)();
    /* 04 */ s32 pad_04[3];
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 pad_14[2];
    /* 1c */ struct Unk0205df24Y *mUnk_1c[5];
    /* 30 */ struct Unk0205ba0cY *mUnk_30;
    /* 34 */ struct Unk0210bc6c *mUnk_34;
    /* 38 */ struct Unk0210bc6c *mUnk_38;
    /* 3c */ struct Unk0210bc6c *mUnk_3c;
    /* 40 */ s32 mUnk_40;
    /* 44 */ s32 mUnk_44;
    /* 48 */ u16 mUnk_48;
    /* 4a */ u16 mUnk_4a;
    /* 4c */ u16 mUnk_4c;
    /* 4e */ u16 mUnk_4e;
};

struct Unk0205df24Y {
    /* 00 */ void (*mUnk_00)();
    /* 04 */ s32 pad_04[6];
    /* 1c */ struct Unk0210bc6c *mUnk_1c;
    /* 20 */ s32 mUnk_20;
    /* 24 */ s32 mUnk_24;
};

struct Unk0205e204Z {
    /* 0 */ struct Unk020226d0 mUnk_00[3];
};

struct Unk0205e284Z {
    /* 0 */ s32 pad_00[7];
};

struct Unk0205e284X {
    /* 0 */ struct Unk0205e284Z mUnk_00;
};

struct Unk0205e284Y {
    /* 00 */ struct Unk0205e284Z mUnk_00;
    /* 1c */ s32 pad_1c[1];
};

struct Unk0205e4d8Y {
    /* 00 */ void (*mUnk_00)();
    /* 04 */ s32 pad_04[3];
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 pad_14[2];
    /* 1c */ struct Unk0210bc6c *mUnk_1c;
    /* 20 */ s32 pad_20[14];
    /* 58 */ s32 mUnk_58;
    /* 5c */ s32 mUnk_5c;
    /* 60 */ s32 mUnk_60;
};

extern struct Unk0205e284X data_02084070;
extern struct Unk0205e204Z data_0208408c;
extern void (*data_020bc9d0[])();
extern void (*data_02111f68)();
extern struct Unk020d34c4 data_02111f6c;
extern struct Unk020d34c4 data_0211203c;
extern struct Unk020d34c4 data_021120a4;
extern void (*data_02112110)();

void func_0205d8ec(void);
void func_0205da78(void);
void func_0205dc10(void);
void func_0205dd04(void);
void func_0205ddac(void);
void func_0205de58(void);
void func_0205def4(void);
void func_0205df24(void);
void func_0205df50(void);
void func_0205dfc4(void);
void func_0205e160(void);
void func_0205e1d0(void);
void func_0205e204(void);
s32 func_0205e284(void);
void func_0205e30c(void);
void func_0205e328(void);
void func_0205e364(void);
void func_0205e40c(void);
void func_0205e4d8(void);
