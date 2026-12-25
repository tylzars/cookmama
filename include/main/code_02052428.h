#pragma once

#include "types.h"
#include "main/code_020194b8.h"

struct Unk0202ae20;
struct Unk02052428X;
struct Unk02052428Y;
struct Unk02052428Z;
struct Unk02052614Z;
struct Unk0205267cS;
struct Unk0205267cT;
struct Unk0205267cU;
struct Unk0205267cV;
struct Unk0205267cX;
struct Unk0205267cZ;
struct Unk0205267c_108;
struct Unk02052b00Z;
struct Unk02052b00_108;
struct Unk020d34c4;
struct Unk0210bc6c;

struct Unk02052428Z {
    /* 0 */ s32 pad_00[7];
};

struct Unk02052428X {
    /* 0 */ struct Unk02052428Z mUnk_00;
};

struct Unk02052428Y {
    /* 00 */ struct Unk02052428Z mUnk_00;
    /* 1c */ s32 pad_1c[1];
};

struct Unk02052614Z {
    /* 00 */ s32 (*mUnk_00)();
    /* 04 */ s32 pad_04[7];
    /* 20 */ s32 mUnk_20;
    /* 24 */ u8 pad_24[0x2];
    /* 26 */ s16 mUnk_26;
    /* 28 */ s16 mUnk_28;
};

struct Unk0205267cS {
    /* 0 */ u8 pad_00[0xa];
    /* a */ s16 mUnk_0a;
};

struct Unk0205267cT {
    /* 0 */ u8 pad_00[0xa];
    /* a */ s16 mUnk_0a;
};

struct Unk0205267cU {
    /* 0 */ u8 pad_00[0x6];
    /* 6 */ s16 mUnk_06;
    /* 8 */ u16 mUnk_08;
    /* a */ u16 mUnk_0a;
};

struct Unk0205267cV {
    /* 0 */ s16 mUnk_00;
    /* 2 */ u8 pad_02[0x6];
};

struct Unk0205267cX {
    /* 0 */ s32 pad_00[2];
    /* 8 */ s16 mUnk_08;
    /* a */ s16 mUnk_0a;
};

struct Unk0205267cZ {
    /* 00 */ s32 (*mUnk_00)();
    /* 04 */ s32 pad_04[6];
    /* 1c */ s32 mUnk_1c;
    /* 20 */ s32 mUnk_20;
    /* 24 */ s16 mUnk_24;
    /* 26 */ s16 mUnk_26;
    /* 28 */ s16 mUnk_28;
};

struct Unk0205267c_108 {
    /* 00 */ struct Unk0202ae20 *mUnk_00;
    /* 04 */ s32 pad_04[2];
    /* 0c */ struct Unk0205267cX *mUnk_0c;
    /* 10 */ struct Unk0210bc6c *mUnk_10;
    /* 14 */ struct Unk0210bc6c *mUnk_14;
    /* 18 */ struct Unk0205267cU *mUnk_18;
    /* 1c */ struct Unk0205267cT *mUnk_1c;
    /* 20 */ s32 pad_20[1];
    /* 24 */ struct Unk0210bc6c *mUnk_24;
    /* 28 */ s32 pad_28[3];
    /* 34 */ struct Unk0205267cS *mUnk_34;
};

struct Unk02052b00Z {
    /* 00 */ s32 (*mUnk_00)();
    /* 04 */ s32 pad_04[6];
    /* 1c */ s32 mUnk_1c;
    /* 20 */ s32 mUnk_20;
    /* 24 */ s16 mUnk_24;
};

struct Unk02052b00_108 {
    /* 00 */ struct Unk0202ae20 *mUnk_00;
    /* 04 */ s32 pad_04[2];
    /* 0c */ struct Unk0205267cX *mUnk_0c;
    /* 10 */ struct Unk0210bc6c *mUnk_10;
    /* 14 */ struct Unk0210bc6c *mUnk_14;
    /* 18 */ struct Unk0210bc6c *mUnk_18;
    /* 1c */ s32 pad_1c[1];
    /* 20 */ struct Unk0210bc6c *mUnk_20;
    /* 24 */ void *mUnk_24;
    /* 28 */ struct Unk0210bc6c *mUnk_28;
    /* 2c */ struct Unk0210bc6c *mUnk_2c;
};

extern struct Unk02052428X data_020838e8;
extern struct Unk0205267cV data_020bb25e[];
extern s16 data_02110da4;
extern s16 data_02110da8;
extern s16 data_02110dac;
extern struct Unk02052b00_108 data_02110db0;
extern u8 data_02110dc0[];
extern u8 data_02110dc4[];
extern u8 data_02110dd4[];
extern u8 data_02110dd8[];
extern struct Unk020d34c4 data_02110de8;
extern struct Unk020d34c4 data_02110e50;

s32 func_02052428(void);
void func_020524b0(void);
void func_020524ec(void);
s32 func_020525ac(void *a0, struct Unk0202ae20 *a1);
void func_020525e0(void);
void func_02052614(void);
void func_0205267c(void);
void func_02052b00(void);
