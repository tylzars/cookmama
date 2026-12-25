#pragma once

#include "types.h"

struct Unk0201c740Z;
struct Unk0201ccd8U;
struct Unk0201ccd8V;
struct Unk0201ccd8W;
struct Unk0201ccd8Y;
struct Unk0201cfa4X;
struct Unk0201cfa4Z;
struct Unk020226d0;
struct Unk02025f2cZ;
struct Unk020812e8B;
struct Unk02080b14;
struct Unk02080b68;
struct Unk020a7358;
struct Unk0210bc6c;

struct Unk0201c740Z {
    /* 00 */ s32 pad_00[7];
    /* 1c */ s32 mUnk_1c;
};

struct Unk0201ccd8U {
    /* 0 */ s32 mUnk_00;
    /* 4 */ s32 pad_04[3];
};

struct Unk0201ccd8V {
    /* 0 */ s32 mUnk_00;
    /* 4 */ s32 pad_04[3];
};

struct Unk0201ccd8W {
    /* 0 */ s32 mUnk_00;
    /* 4 */ s32 pad_04[3];
};

struct Unk0201ccd8Y {
    /* 00 */ s32 pad_00[4];
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 pad_14[2];
    /* 1c */ s32 mUnk_1c;
    /* 20 */ s32 mUnk_20;
    /* 24 */ s32 mUnk_24;
    /* 28 */ s32 mUnk_28;
    /* 2c */ void *mUnk_2c;
    /* 30 */ struct Unk0210bc6c *mUnk_30;
};

struct Unk0201cfa4X {
    /* 0 */ s32 mUnk_00;
    /* 4 */ s32 pad_04[3];
};

struct Unk0201cfa4Z {
    /* 00 */ s32 mUnk_00;
    /* 04 */ s32 pad_04[8];
    /* 24 */ s32 mUnk_24;
    /* 28 */ s32 pad_28[1];
    /* 2c */ u8 *mUnk_2c;
};

struct Unk02025f2cZ {
    /* 00 */ s32 mUnk_00;
    /* 04 */ char *mUnk_04;
    /* 08 */ char *mUnk_08;
    /* 0c */ char *mUnk_0c;
    /* 10 */ char *mUnk_10;
    /* 14 */ char *mUnk_14;
    /* 18 */ s32 pad_18[1];
    /* 1c */ s32 mUnk_1c;
    /* 20 */ s32 mUnk_20;
    /* 24 */ s32 pad_24[1];
};

struct Unk020226d0 {
    /* 0 */ struct Unk02025f2cZ mUnk_00;
};

struct Unk020812e8B {
    /* 00 */ u8 pad_00[0x4];
    /* 04 */ s32 mUnk_04;
    /* 08 */ s32 mUnk_08;
    /* 0c */ s32 mUnk_0c;
    /* 10 */ u8 pad_10[0xc];
};
struct Unk02080b14 {
    /* 0 */ struct Unk020812e8B mUnk_00[3];
};
struct Unk02080b68 {
    /* 0 */ struct Unk020226d0 mUnk_00[7];
};

extern struct Unk02080b14 data_02080b14;
extern struct Unk02080b68 data_02080b68;
extern u8 data_020a9838[];
extern u8 data_020a9858[];
extern struct Unk0201ccd8W data_020a9db4[];
extern struct Unk0201ccd8V data_020a9db8[];
extern struct Unk0201ccd8U data_020a9dbc[];
extern struct Unk0201cfa4X data_020a9dc0[];
extern struct Unk0201cfa4Z data_020d37a0;

void func_0201c690(void);
void func_0201c740(void);
void func_0201c7a4(void);
s32 func_0201c800(void);
void func_0201c874(void);
void func_0201c8b4(void);
void func_0201c8e8(void);
struct Unk0201cfa4Z *func_0201c9a8(void);
void func_0201c9bc(void);
void func_0201ccd8(void);
void *func_0201cfa4(u8 *a0);
