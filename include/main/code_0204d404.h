#pragma once

#include "types.h"
#include "main/code_020194b8.h"
#include "main/code_0201c690.h"

struct Unk020226d0;
struct Unk0204d630Z;
struct Unk0204d77cX;
struct Unk0204d828Z;
struct Unk0204d9e8Z;
struct Unk0204dba4Z;
struct Unk0204ddb8Z;
struct Unk020ba808;
struct Unk020d34c4;
struct Unk0210b878B;
struct Unk0210bc6c;
struct Unk021102cc;
struct Unk021102ccB;
struct Unk0211031c;

struct Unk0204d630Z {
    /* 00 */ s32 (*mUnk_00)();
    /* 04 */ s32 pad_04[10];
    /* 2c */ u16 mUnk_2c;
    /* 2e */ u16 mUnk_2e;
    /* 30 */ u16 mUnk_30;
};

struct Unk0204d77cX {
    /* 0 */ struct Unk020226d0 mUnk_00[4];
};

struct Unk0204d828Z {
    /* 0 */ struct Unk020812e8B mUnk_00[2];
};

struct Unk0204d9e8Z {
    /* 00 */ s32 pad_00[4];
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 pad_14[7];
    /* 30 */ s16 mUnk_30;
};

struct Unk0204dba4Z {
    /* 00 */ s32 pad_00[4];
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 pad_14[4];
    /* 24 */ s16 mUnk_24;
    /* 26 */ s16 mUnk_26;
    /* 28 */ s32 mUnk_28;
    /* 2c */ s16 mUnk_2c;
};

struct Unk0204ddb8Z {
    /* 00 */ s32 pad_00[4];
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 pad_14[2];
    /* 1c */ s16 mUnk_1c;
    /* 1e */ s16 mUnk_1e;
};

struct Unk020ba808 {
    /* 0 */ s16 mUnk_00;
    /* 2 */ s16 mUnk_02;
    /* 4 */ s16 mUnk_04;
};

struct Unk021102cc {
    /* 0 */ struct Unk0210bc6c *mUnk_00;
    /* 4 */ u16 mUnk_04;
    /* 6 */ s16 mUnk_06;
};

struct Unk021102ccB {
    /* 00 */ struct Unk021102cc mUnk_00[10];
};

struct Unk0211031c {
    /* 00 */ struct Unk0210bc6c *mUnk_00[2];
    /* 08 */ struct Unk0210bc6c *mUnk_08;
    /* 0c */ struct Unk0210bc6c *mUnk_0c[3];
    /* 18 */ struct Unk0210bc6c *mUnk_18;
    /* 1c */ struct Unk0210bc6c *mUnk_1c[10];
    /* 44 */ struct Unk0210bc6c *mUnk_44;
    /* 48 */ struct Unk0210bc6c *mUnk_48[10];
    /* 70 */ struct Unk0210bc6c *mUnk_70;
    /* 74 */ struct Unk0210bc6c *mUnk_74;
    /* 78 */ struct Unk0210bc6c *mUnk_78[6];
    /* 90 */ struct Unk0210bc6c *mUnk_90;
    /* 94 */ u8 pad_94[0x2c];
    /* c0 */ struct Unk0210bc6c *mUnk_c0;
};

extern struct Unk0204d828Z data_020834b8;
extern struct Unk0204d77cX data_020834f0;
extern u8 data_020ba508[];
extern struct Unk020ba808 data_020ba808[];
extern struct Unk0210b878B *data_021100cc;
extern struct Unk020d34c4 data_02110128;
extern struct Unk020d34c4 data_021101f8;
extern struct Unk020d34c4 data_02110260;
extern s32 data_021102c8;
extern struct Unk021102ccB data_021102cc;
extern struct Unk0211031c data_0211031c;

void func_0204d404(void);
s32 func_0204d5ec(void);
void func_0204d600(void);
void func_0204d630(void);
void func_0204d748(void);
void func_0204d77c(void);
s32 func_0204d828(void);
void func_0204d8d0(void);
void func_0204d90c(void);
void func_0204d9e8(void);
void func_0204da2c(void);
void func_0204dba4(void);
void func_0204ddb8(void);
