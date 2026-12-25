#pragma once

#include "types.h"
#include "main/code_020194b8.h"
#include "main/code_0201c690.h"

struct Unk020226d0;
struct Unk0202ae20;
struct Unk0203c170V;
struct Unk0203c170W;
struct Unk0203c170Y;
struct Unk0203c170Z;
struct Unk0203c4b4U;
struct Unk0203c4b4V;
struct Unk0203c4b4W;
struct Unk0203c7a8Z;
struct Unk0203c88cX;
struct Unk0203c90cX;
struct Unk0203c90cY;
struct Unk0203c90cZ;
struct Unk0203cae8Z;
struct Unk0203cb6cZ;
struct Unk0203ddb4X;
struct Unk020d3328;
struct Unk020d34c4;
struct Unk0210bc6c;
struct Unk0210d540;
struct Unk0210d7f0;

struct Unk0203c170V {
    /* 0 */ struct Unk0203c170Y *mUnk_00[1];
    /* 4 */ struct Unk0203c170W *mUnk_04;
    /* 8 */ struct Unk0210bc6c *mUnk_08;
    /* c */ struct Unk0210bc6c *mUnk_0c;
};

struct Unk0203c170W {
    /* 0 */ u8 pad_00[0x6];
    /* 6 */ s16 mUnk_06;
};

struct Unk0203c170Y {
    /* 00 */ u8 pad_00[0x6];
    /* 06 */ s16 mUnk_06;
    /* 08 */ s16 mUnk_08;
    /* 0a */ u8 pad_0a[0x6];
    /* 10 */ u16 mUnk_10;
};

struct Unk0203c170Z {
    /* 00 */ s32 (*mUnk_00)();
    /* 04 */ s32 pad_04[8];
    /* 24 */ s32 mUnk_24;
    /* 28 */ s32 mUnk_28;
    /* 2c */ s32 mUnk_2c;
    /* 30 */ s32 mUnk_30;
    /* 34 */ s16 mUnk_34;
};

struct Unk0203c4b4U {
    /* 0 */ struct Unk0203c4b4W *mUnk_00[1];
    /* 4 */ struct Unk0203c4b4V *mUnk_04;
};

struct Unk0203c4b4V {
    /* 0 */ u8 pad_00[0x6];
    /* 6 */ s16 mUnk_06;
};

struct Unk0203c4b4W {
    /* 0 */ u8 pad_00[0x6];
    /* 6 */ s16 mUnk_06;
    /* 8 */ s16 mUnk_08;
};

struct Unk0203c7a8Z {
    /* 00 */ s32 (*mUnk_00)();
    /* 04 */ s32 pad_04[8];
    /* 24 */ s32 mUnk_24;
    /* 28 */ s32 mUnk_28;
    /* 2c */ s32 mUnk_2c;
    /* 30 */ s32 mUnk_30;
};

struct Unk0203c88cX {
    /* 0 */ struct Unk020226d0 mUnk_00[4];
};

struct Unk0203c90cZ {
    /* 0 */ s32 pad_00[7];
};

struct Unk0203c90cX {
    /* 0 */ struct Unk0203c90cZ mUnk_00;
};

struct Unk0203c90cY {
    /* 00 */ struct Unk0203c90cZ mUnk_00;
    /* 1c */ s32 pad_1c[1];
};

struct Unk0203cae8Z {
    /* 00 */ s32 (*mUnk_00)();
    /* 04 */ s32 pad_04[11];
    /* 30 */ s16 mUnk_30;
    /* 32 */ u8 pad_32[0x38];
    /* 6a */ s16 mUnk_6a;
};

struct Unk0203cb6cZ {
    /* 00 */ s32 (*mUnk_00)();
    /* 04 */ s32 pad_04[8];
    /* 24 */ s16 mUnk_24;
    /* 26 */ s16 mUnk_26;
    /* 28 */ u8 pad_28[0x2];
    /* 2a */ s16 mUnk_2a;
    /* 2c */ s32 pad_2c[1];
    /* 30 */ s16 mUnk_30;
    /* 32 */ u8 pad_32[0x38];
    /* 6a */ s16 mUnk_6a;
};

struct Unk0203ddb4X {
    /* 0 */ u16 mUnk_00;
    /* 2 */ u16 mUnk_02;
    /* 4 */ s16 mUnk_04;
    /* 6 */ u16 mUnk_06;
    /* 8 */ s32 pad_08[4];
};

struct Unk0210d540 {
    /* 000 */ struct Unk0210bc6c *mUnk_00[66];
    /* 108 */ struct Unk0210bc6c *mUnk_108;
    /* 10c */ struct Unk0210bc6c *mUnk_10c;
};

struct Unk0210d7f0 {
    /* 00 */ s16 mUnk_00;
    /* 02 */ s16 mUnk_02;
    /* 04 */ s16 mUnk_04;
    /* 06 */ u16 mUnk_06;
    /* 08 */ s32 mUnk_08;
    /* 0c */ s32 mUnk_0c;
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 mUnk_14;
};

extern struct Unk0203c90cX data_02082574;
extern struct Unk0203c88cX data_02082590;
extern s16 data_020b7120[];
extern struct Unk020d34c4 data_0210d374;
extern struct Unk020d34c4 data_0210d3dc;
extern struct Unk020d34c4 data_0210d444;
extern u8 data_0210d4ac[];
extern struct Unk020d3328 *data_0210d518;
extern u16 data_0210d51c[];
extern struct Unk0210d540 data_0210d540;
extern struct Unk0203ddb4X data_0210d7f0;

void func_0203c170(void);
void func_0203c4b4(void);
void func_0203c6c0(void);
s32 func_0203c764(void);
void func_0203c778(void);
void func_0203c7a8(void);
void func_0203c858(void);
void func_0203c88c(void);
s32 func_0203c90c(void);
void func_0203c994(void);
void func_0203c9d0(void);
s32 func_0203ca80(struct Unk0202ae20 *a0, struct Unk0202ae20 *a1);
void func_0203cab4(void);
void func_0203cae8(void);
void func_0203cb6c(void);
