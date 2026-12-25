#pragma once

#include "types.h"
#include "main/code_020194b8.h"
#include "main/code_02031cc4.h"

struct Unk020448a8Z;
struct Unk020449c0Y;
struct Unk020449c0Z;
struct Unk02044c4c;
struct Unk02044ca0X;
struct Unk02044ca0Z;
struct Unk02044db0Z;
struct Unk02044df4W;
struct Unk02044df4Z;
struct Unk020450f0Z;
struct Unk02045158Z;
struct Unk020451f0Y;
struct Unk020451f0Z;
struct Unk02045270Z;
struct Unk02081d30B;
struct Unk02082ca0;
struct Unk02082ca0B;
struct Unk02082cf4;
struct Unk020b855e;
struct Unk020b8788;
struct Unk020d34c4;
struct Unk0210bc6c;

struct Unk020448a8Z {
    /* 00 */ s32 (*mUnk_00)();
    /* 04 */ s32 pad_04[8];
    /* 24 */ s32 mUnk_24;
    /* 28 */ s32 mUnk_28;
    /* 2c */ s32 mUnk_2c;
    /* 30 */ u16 mUnk_30;
};

struct Unk020449c0Y {
    /* 00 */ s32 pad_00[1];
    /* 04 */ s32 mUnk_04;
    /* 08 */ s32 pad_08[1];
    /* 0c */ s32 mUnk_0c;
    /* 10 */ s32 pad_10[4];
};

struct Unk02082ca0B {
    /* 0 */ s32 mUnk_00;
    /* 4 */ u8 pad_04[0xc];
};

struct Unk020449c0Z {
    /* 00 */ struct Unk02082ca0B mUnk_00;
    /* 10 */ s32 pad_10[3];
};

struct Unk02044c4c {
    /* 0 */ u8 pad_00[0x6];
    /* 6 */ s16 mUnk_06;
    /* 8 */ s16 mUnk_08;
};

struct Unk02044ca0X {
    /* 0 */ u8 pad_00[0x6];
    /* 6 */ s16 mUnk_06;
    /* 8 */ s16 mUnk_08;
};

struct Unk02044ca0Z {
    /* 00 */ s32 pad_00[11];
    /* 2c */ s16 mUnk_2c;
};

struct Unk02044db0Z {
    /* 00 */ s32 (*mUnk_00)();
    /* 04 */ u8 pad_04[0x2a];
    /* 2e */ s16 mUnk_2e;
};

struct Unk02044df4W {
    /* 000 */ void *mUnk_00[202];
    /* 328 */ struct Unk02044c4c *mUnk_328;
};

struct Unk02044df4Z {
    /* 00 */ s32 pad_00[9];
    /* 24 */ s32 mUnk_24;
    /* 28 */ s32 pad_28[1];
    /* 2c */ s16 mUnk_2c;
    /* 2e */ s16 mUnk_2e;
};

struct Unk020450f0Z {
    /* 0 */ s32 mUnk_00[5];
};

struct Unk02045158Z {
    /* 00 */ s32 (*mUnk_00)();
    /* 04 */ s32 pad_04[8];
    /* 24 */ s32 mUnk_24;
    /* 28 */ s32 mUnk_28;
    /* 2c */ u16 mUnk_2c;
    /* 2e */ u16 mUnk_2e;
};

struct Unk020451f0Y {
    /* 0 */ s32 mUnk_00[2];
};

struct Unk020451f0Z {
    /* 0 */ s32 mUnk_00[4];
};

struct Unk02045270Z {
    /* 0 */ s32 mUnk_00[14];
};

struct Unk02082ca0 {
    /* 0 */ struct Unk02082ca0B mUnk_00;
};

struct Unk02082cf4 {
    /* 0 */ struct Unk02081d30B mUnk_00;
};

struct Unk020b855e {
    /* 0 */ s16 mUnk_00;
    /* 2 */ u8 pad_02[0x8];
};

struct Unk020b8788 {
    /* 00 */ u8 pad_00[0x19];
    /* 19 */ u8 mUnk_19[0x4];
};

extern struct Unk02082ca0 data_02082ca0;
extern struct Unk02082cf4 data_02082cf4;
extern u8 data_02082d94[];
extern u8 data_02082da8[];
extern u8 data_02082de0[];
extern struct Unk020b855e data_020b855e[];
extern struct Unk020b8788 data_020b8788;
extern u8 data_020b87a8[];
extern u8 data_020b87b0[];
extern u8 data_020b87b8[];
extern u8 data_020b87c0[];
extern u8 data_020b8a04[];
extern struct Unk020d34c4 data_0210e9f4;
extern struct Unk020d34c4 data_0210eac4;
extern u8 data_0210eb2c[];
extern u8 data_0210eb94[];
extern struct Unk02044df4W data_0210ebfc;
extern struct Unk020d34c4 data_0210f03c;

void func_020447a8(void);
void func_020448a8(void);
void func_02044914(void);
s32 func_020449c0(void);
void func_02044b4c(void);
void func_02044ba4(void);
s32 func_02044c4c(struct Unk0210bc6c *a0, struct Unk02044c4c *a1, s32 a2, s32 a3);
s32 func_02044ca0(s32 a0);
void func_02044d7c(void);
void func_02044db0(void);
void func_02044df4(void);
void func_02044fd8(void);
s32 func_020450dc(void);
void func_020450f0(void);
void func_02045158(void);
void func_020451bc(void);
void func_020451f0(void);
s32 func_02045270(void);
void func_02045318(void);
void func_02045354(void);
void func_020453e0(void);
