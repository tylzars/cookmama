#pragma once

#include "types.h"
#include "main/code_020194b8.h"
#include "main/code_0201c690.h"

struct Unk020226d0;
struct Unk0204ff68W;
struct Unk0204ff68Z;
struct Unk02050234Z;
struct Unk02050584Y;
struct Unk0205094cZ;
struct Unk020d34c4;
struct Unk0210b878B;
struct Unk0210bc6c;
struct Unk02050af8V;
struct Unk021108c4;

struct Unk0204ff68W {
    /* 0 */ s16 mUnk_00;
    /* 2 */ s16 mUnk_02;
    /* 4 */ s16 mUnk_04;
    /* 6 */ s16 mUnk_06;
};

struct Unk0204ff68Z {
    /* 00 */ void (*mUnk_00)();
    /* 04 */ s32 pad_04[8];
    /* 24 */ s32 mUnk_24;
    /* 28 */ u8 pad_28[0xa];
    /* 32 */ s16 mUnk_32;
    /* 34 */ s16 mUnk_34;
    /* 36 */ s16 mUnk_36;
    /* 38 */ s16 mUnk_38[1];
};

struct Unk02050234Z {
    /* 00 */ s32 pad_00[13];
    /* 34 */ s16 mUnk_34;
};

struct Unk02050584Y {
    /* 00 */ void (*mUnk_00)();
    /* 04 */ s32 pad_04[8];
    /* 24 */ s32 mUnk_24;
    /* 28 */ s32 mUnk_28;
    /* 2c */ s32 mUnk_2c;
    /* 30 */ u16 mUnk_30;
    /* 32 */ u16 mUnk_32;
    /* 34 */ s16 mUnk_34;
    /* 36 */ u16 mUnk_36;
    /* 38 */ s16 mUnk_38[13];
};

struct Unk0205094cZ {
    /* 00 */ void (*mUnk_00)();
    /* 04 */ s32 pad_04[10];
    /* 2c */ s32 mUnk_2c;
    /* 30 */ s32 mUnk_30;
};

struct Unk021108c4 {
    /* 00 */ struct Unk0210bc6c *mUnk_00;
    /* 04 */ s16 mUnk_04;
    /* 06 */ s16 mUnk_06;
    /* 08 */ s16 mUnk_08;
    /* 0a */ s16 mUnk_0a;
    /* 0c */ s32 mUnk_0c;
    /* 10 */ s32 mUnk_10;
};

struct Unk02050af8V {
    /* 0 */ s32 mUnk_00;
    /* 4 */ s32 pad_04[4];
};

extern struct Unk0204ff68W data_020bab28[];
extern u8 data_020babc8[];
extern s32 data_021105e8;
extern struct Unk020d34c4 data_02110648;
extern struct Unk020d34c4 data_021106b0;
extern struct Unk020d34c4 data_02110718;
extern struct Unk020d34c4 data_02110780;
extern struct Unk020d34c4 data_021107e8;
extern struct Unk020d34c4 data_02110850;
extern struct Unk0210b878B *data_021108b8;
extern struct Unk021108c4 data_021108c4[];
extern struct Unk02050af8V data_021108d0[];
extern struct Unk020d34c4 data_021109cc;

void func_0204ff68(void);
void func_02050234(void);
s32 func_0205054c(void);
void func_02050560(void);
void func_02050584(void);
void func_0205069c(void);
void func_020506d0(void);
s32 func_0205078c(void);
void func_02050834(void);
void func_02050870(void);
void func_02050918(void);
void func_0205094c(void);
void func_02050a1c(void);
