#pragma once

#include "types.h"
#include "cell_data_unpack.h"

struct Unk0202c610;
struct Unk0207754c;
struct Unk0210bc6c;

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

extern struct Unk0202c610 *data_020e82a0;

void func_0202bb04(s32 a0);
void func_0202bb50(struct Unk0210bc6c *a0, s32 a1);
void func_0202bbc0(struct Unk0210bc6c *a0);
struct Unk0210bc6c *func_0202bc44(struct Unk0210bc6c *a0, s32 a1);
void func_0202bc4c(struct Unk0210bc6c *a0, s32 a1);
void func_0202bc6c(struct Unk0210bc6c *a0, s32 a1, s32 a2);
void func_0202bd2c(struct Unk0210bc6c *a0);
void func_0202bda4(struct Unk0210bc6c *a0);
s32 func_0202bdcc(struct Unk0210bc6c *a0);
s32 func_0202bdf4(struct Unk0210bc6c *a0);
void func_0202be24(s32 a0, struct Unk0210bc6c *a1);
void func_0202bea8(struct Unk0210bc6c *a0, s32 a1);
void func_0202beb4(struct Unk0210bc6c *a0);
void func_0202bf38(struct Unk0210bc6c *a0, s32 a1);
void func_0202bfe4(struct Unk0210bc6c *a0, s32 a1);
void func_0202c03c(struct Unk0210bc6c *a0, s32 a1);
void func_0202c0ac(s32 a0, struct Unk0210bc6c *a1, void *a2, s32 a3, s32 a4, u16 a5);
s32 func_0202c15c(void);
s32 func_0202c1a0(s32 a0);
void func_0202c1e8(void);
void func_0202c240(void);
void func_0202c3c4(void);
void func_0202c490(void);
void func_0202c4f8(void);
void func_0202c570(void);
void func_0202c59c(void);
void func_0202c5e4(struct Unk0202c610 **a0);
s32 func_0202c610(struct Unk0202c610 *a0);
