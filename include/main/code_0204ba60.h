#pragma once

#include "types.h"
#include "main/code_020194b8.h"
#include "main/code_0204a7e4.h"

struct Unk0204ba60Z;
struct Unk0204bd80Z;
struct Unk0204bf10U;
struct Unk0204c54c;
struct Unk0204c70cZ;
struct Unk020b9878;
struct Unk020b9ba8;
struct Unk020d34c4;
struct Unk0210bc6c;
struct Unk0210fed0;

struct Unk0204ba60Z {
    /* 0 */ s32 mUnk_00[14];
};

struct Unk0204bd80Z {
    /* 00 */ s32 pad_00[4];
    /* 10 */ struct Unk0210bc6c *mUnk_10;
};

struct Unk0204bf10U {
    /* 0 */ s16 mUnk_00;
    /* 2 */ s16 mUnk_02;
    /* 4 */ s16 mUnk_04;
    /* 6 */ s16 mUnk_06;
};

struct Unk0204c54c {
    /* 0 */ s16 mUnk_00;
    /* 2 */ s16 mUnk_02;
};

struct Unk0204c70cZ {
    /* 00 */ s32 (*mUnk_00)();
    /* 04 */ s32 pad_04[8];
    /* 24 */ s32 mUnk_24;
    /* 28 */ s32 mUnk_28;
    /* 2c */ s32 mUnk_2c;
    /* 30 */ s32 pad_30[1];
    /* 34 */ u16 mUnk_34;
};

struct Unk020b9ba8 {
    /* 00 */ s32 mUnk_00;
    /* 04 */ s32 mUnk_04[1];
    /* 08 */ u8 pad_08[0x24];
    /* 2c */ struct Unk0204c54c mUnk_2c[1];
};

struct Unk0210fed0 {
    /* 00 */ struct Unk0210bc6c *mUnk_00[4];
    /* 10 */ s32 mUnk_10;
};

extern u8 data_02083290[];
extern struct Unk020b9878 data_020b9878[];
extern u8 data_020b9968[];
extern struct Unk020b9ba8 *data_0210fec0;
extern s32 data_0210fec4;
extern struct Unk0204bf10U data_0210fec8;
extern struct Unk0210bc6c *data_0210fed0[];
extern u8 data_0210feec[];
extern struct Unk020d34c4 data_0210ff28;
extern struct Unk020d34c4 data_0210ff90;

s32 func_0204ba60(void);
void func_0204bb08(void);
void func_0204bb48(void);
void func_0204bc10(s32 a0);
void func_0204bd18(void);
void func_0204bd50(void);
void func_0204bd80(void);
void func_0204be00(void);
void func_0204bf10(void);
void func_0204c3d0(void);
s32 func_0204c548();
void func_0204c54c(void);
void func_0204c6dc(void);
void func_0204c70c(void);
