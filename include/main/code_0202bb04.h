#pragma once

#include "types.h"
#include "cell_data_unpack.h"

struct Unk0202b4b8W;
struct Unk0202bc6cW;
struct Unk0202bc6cX;
struct Unk0202bc6cY;
struct Unk0202bc6cZ;
struct Unk0202bd2cW;
struct Unk0202bd2cX;
struct Unk0202bd2cY;
struct Unk0202bd2cZ;
struct Unk0202c610;
struct Unk0207754c;
struct Unk0207755cY;
struct Unk0207755cZ;
struct Unk0210bc6c;

struct Unk0202bc6cW {
    /* 0 */ u16 mUnk_00;
    /* 2 */ u8 pad_02[0x2];
    /* 4 */ struct Unk0202bc6cX *mUnk_04;
};

struct Unk0202bc6cX {
    /* 0 */ u16 mUnk_00;
    /* 2 */ u8 pad_02[0x4];
};

struct Unk0202bc6cY {
    /* 00 */ s32 mUnk_00;
    /* 04 */ u8 pad_04[0x2];
    /* 06 */ s16 mUnk_06;
    /* 08 */ s16 mUnk_08;
    /* 0a */ u16 mUnk_0a;
    /* 0c */ s32 pad_0c[3];
    /* 18 */ u16 mUnk_18;
    /* 1a */ u8 pad_1a[0x6];
    /* 20 */ struct Unk0202bc6cZ *mUnk_20;
    /* 24 */ s32 pad_24[1];
    /* 28 */ s32 mUnk_28;
};

struct Unk0202bc6cZ {
    /* 00 */ s32 pad_00[8];
    /* 20 */ NNSG2dCellDataBank *mUnk_20;
};

struct Unk0202bd2cW {
    /* 0 */ u16 mUnk_00;
    /* 2 */ u8 pad_02[0x2];
    /* 4 */ struct Unk0202bd2cX *mUnk_04;
};

struct Unk0202bd2cX {
    /* 0 */ u16 mUnk_00;
    /* 2 */ u8 pad_02[0x4];
};

struct Unk0202bd2cY {
    /* 00 */ s32 mUnk_00;
    /* 04 */ s32 pad_04[5];
    /* 18 */ u16 mUnk_18;
    /* 1a */ u8 pad_1a[0x6];
    /* 20 */ struct Unk0202bd2cZ *mUnk_20;
    /* 24 */ s32 pad_24[1];
    /* 28 */ s32 mUnk_28;
};

struct Unk0202bd2cZ {
    /* 00 */ s32 pad_00[8];
    /* 20 */ NNSG2dCellDataBank *mUnk_20;
};

struct Unk0202c610 {
    /* 00 */ s32 mUnk_00;
    /* 04 */ u16 mUnk_04;
    /* 06 */ s16 mUnk_06;
    /* 08 */ s16 mUnk_08;
    /* 0a */ s16 mUnk_0a;
    /* 0c */ s16 mUnk_0c;
    /* 0e */ s16 mUnk_0e;
    /* 10 */ u16 mUnk_10;
    /* 12 */ u16 mUnk_12;
    /* 14 */ s32 pad_14[2];
    /* 1c */ u16 mUnk_1c;
    /* 1e */ u16 mUnk_1e;
    /* 20 */ u16 mUnk_20;
    /* 22 */ u16 mUnk_22;
    /* 24 */ u16 mUnk_24;
    /* 26 */ u8 pad_26[0x2];
};

struct Unk0207755cY {
    /* 00 */ s32 mUnk_00;
    /* 04 */ s32 mUnk_04;
    /* 08 */ s32 pad_08[1];
    /* 0c */ s32 mUnk_0c;
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 pad_14[1];
    /* 18 */ struct Unk0207755cZ *mUnk_18;
};

struct Unk0207755cZ {
    /* 0 */ u16 mUnk_00;
    /* 2 */ u16 mUnk_02;
    /* 4 */ s32 pad_04[2];
    /* c */ s32 mUnk_0c;
};

extern struct Unk0202c610 *data_020e82a0;

s32 func_0202bb04(s32 a0);
void func_0202bb50(void *a0, s32 a1);
NNSG2dCellDataWithBR *func_0202bbc0(struct Unk0210bc6c *a0);
struct Unk0210bc6c *func_0202bc44(struct Unk0210bc6c *a0, s32 a1);
void func_0202bc4c(struct Unk0210bc6c *a0, s32 a1);
void func_0202bc6c(struct Unk0202bc6cY *a0, s32 a1, s32 a2);
void func_0202bd2c(struct Unk0202bd2cY *a0);
void func_0202bda4(struct Unk0210bc6c *a0);
s32 func_0202bdcc(struct Unk0210bc6c *a0);
s32 func_0202bdf4(struct Unk0210bc6c *a0);
void func_0202be24(s32 a0, struct Unk0210bc6c *a1);
struct Unk0207754c *func_0202bea8(struct Unk0210bc6c *a0, s32 a1);
void func_0202beb4(struct Unk0210bc6c *a0);
void func_0202bf38(struct Unk0210bc6c *a0, s32 a1);
void func_0202bfe4(struct Unk0210bc6c *a0, s32 a1);
s32 func_0202c03c(struct Unk0210bc6c *a0, s32 a1);
void func_0202c0ac(s32 a0, struct Unk0202b4b8W *a1, void *a2, s32 a3, s32 a4, u16 a5);
s32 func_0202c15c(void);
s32 func_0202c1a0(s32 a0);
void func_0202c1e8(void);
void func_0202c240(void);
void func_0202c3c4(void);
void func_0202c490(void);
void func_0202c4f8(void);
void func_0202c570(void);
void func_0202c59c(void);
void func_0202c5e4(s32 *a0);
s32 func_0202c610(struct Unk0202c610 *a0);
