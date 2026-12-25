#pragma once

#include "types.h"
#include "main/code_0201c690.h"

struct Unk020226d0;
struct Unk0204f49cX;
struct Unk0204f73cZ;
struct Unk0204faf0S;
struct Unk0204faf0Z;
struct Unk02083590;
struct Unk02083590B;
struct Unk0210bc6c;

struct Unk0204f49cX {
    /* 0 */ struct Unk020226d0 mUnk_00[5];
};

struct Unk02083590B {
    /* 00 */ s32 mUnk_00;
    /* 04 */ u8 *mUnk_04;
    /* 08 */ u8 *mUnk_08;
    /* 0c */ u8 *mUnk_0c;
    /* 10 */ s32 pad_10[3];
};

struct Unk0204f73cZ {
    /* 00 */ void (*mUnk_00)();
    /* 04 */ s32 pad_04[4];
    /* 14 */ void (*mUnk_14)();
    /* 18 */ s32 pad_18[6];
    /* 30 */ s16 mUnk_30;
};

struct Unk0204faf0S {
    /* 00 */ struct Unk0210bc6c *mUnk_00[23];
};

struct Unk0204faf0Z {
    /* 00 */ s32 pad_00[4];
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 pad_14[4];
    /* 24 */ s32 mUnk_24;
    /* 28 */ s32 mUnk_28;
    /* 2c */ u8 pad_2c[0x6];
    /* 32 */ s16 mUnk_32;
    /* 34 */ s16 mUnk_34;
    /* 36 */ s16 mUnk_36;
    /* 38 */ s16 mUnk_38[13];
    /* 52 */ s16 mUnk_52;
    /* 54 */ s16 mUnk_54;
    /* 56 */ s16 mUnk_56;
};

struct Unk02083590 {
    /* 0 */ struct Unk02083590B mUnk_00[3];
};

extern struct Unk02083590 data_02083590;
extern struct Unk0204f49cX data_020835e4;
extern char data_020ba858[];
extern char data_020ba868[];
extern char data_020ba878[];
extern u8 data_020ba888[];
extern struct Unk020d34c4 data_02110518;
extern struct Unk0204faf0S data_021105ec;

void func_0204f49c(void);
s32 func_0204f588(void);
void func_0204f700(void);
void func_0204f73c(void);
void func_0204f804(void);
s32 func_0204f98c(void *a0, void *a1, s32 a2);
void func_0204f9f4(void);
s32 func_0204faf0(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4);
