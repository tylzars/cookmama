#pragma once

#include "types.h"
#include "main/code_020194b8.h"
#include "main/code_0201c690.h"

struct Unk020226d0;
struct Unk02039f88Z;
struct Unk0203a06cX;
struct Unk0203a0ecZ;
struct Unk0203a200U;
struct Unk0203a200V;
struct Unk0203a200W;
struct Unk0203a200X;
struct Unk0203a4acZ;
struct Unk0203a624Z;
struct Unk0203aa48Y;
struct Unk0203aa48Z;
struct Unk0203aba0Z;
struct Unk0203ad5cV;
struct Unk020b6eac;
struct Unk020b6ef0;
struct Unk020d3328;
struct Unk020d34c4;
struct Unk0210bc6c;
struct Unk0210ceb4;
struct Unk0210cf34;

struct Unk02039f88Z {
    /* 00 */ s32 (*mUnk_00)();
    /* 04 */ u8 pad_04[0x36];
    /* 3a */ u16 mUnk_3a;
};

struct Unk0203a06cX {
    /* 0 */ struct Unk020226d0 mUnk_00[4];
};

struct Unk0203a0ecZ {
    /* 0 */ s32 mUnk_00[14];
};

struct Unk0203a200U {
    /* 0 */ s16 mUnk_00;
    /* 2 */ u8 pad_02[0x16];
};

struct Unk0203a200V {
    /* 0 */ s16 mUnk_00;
    /* 2 */ s16 mUnk_02[3];
};

struct Unk0203a200W {
    /* 0 */ s16 mUnk_00;
    /* 2 */ s16 mUnk_02;
};

struct Unk0203a200X {
    /* 00 */ s32 pad_00[12];
    /* 30 */ s32 mUnk_30;
    /* 34 */ u8 pad_34[0x6];
    /* 3a */ s16 mUnk_3a;
    /* 3c */ u16 mUnk_3c;
};

struct Unk0203a4acZ {
    /* 00 */ s32 (*mUnk_00)();
    /* 04 */ u8 pad_04[0x2a];
    /* 2e */ s16 mUnk_2e;
    /* 30 */ s16 mUnk_30;
};

struct Unk0203a624Z {
    /* 00 */ s32 pad_00[4];
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 pad_14[4];
    /* 24 */ s16 mUnk_24;
    /* 26 */ s16 mUnk_26;
};

struct Unk0203aa48Y {
    /* 0 */ s16 mUnk_00;
    /* 2 */ s16 mUnk_02;
};

struct Unk0203aa48Z {
    /* 0 */ s16 mUnk_00;
    /* 2 */ s16 mUnk_02;
};

struct Unk0203aba0Z {
    /* 00 */ s32 (*mUnk_00)();
    /* 04 */ s32 pad_04[8];
    /* 24 */ s32 mUnk_24;
    /* 28 */ s32 mUnk_28;
    /* 2c */ u8 pad_2c[0x6];
    /* 32 */ u8 mUnk_32[0x12];
    /* 44 */ u8 mUnk_44[0x4];
};

struct Unk0203ad5cV {
    /* 0 */ s32 mUnk_00;
    /* 4 */ s32 pad_04[1];
};

struct Unk020b6eac {
    /* 0 */ s16 mUnk_00;
    /* 2 */ s16 mUnk_02;
};

struct Unk020b6ef0 {
    /* 0 */ s16 mUnk_00[5];
};

struct Unk0210ceb4 {
    /* 0 */ s32 mUnk_00;
    /* 4 */ s16 mUnk_04;
    /* 6 */ u8 pad_06[0x2];
};

struct Unk0210cf34 {
    /* 00 */ struct Unk0210bc6c *mUnk_00[33];
    /* 84 */ struct Unk0210bc6c *mUnk_84;
};

extern u8 data_0208234c[];
extern struct Unk0203a06cX data_02082384;
extern struct Unk0203a200W data_020b6104[];
extern struct Unk0203a200V data_020b63b0[];
extern struct Unk0203a200U data_020b6438[];
extern u8 data_020b6d2c[];
extern struct Unk020b6eac data_020b6eac[];
extern struct Unk0203aa48Y data_020b6ecc[];
extern struct Unk020b6ef0 data_020b6ef0;
extern struct Unk020d34c4 data_0210cd10;
extern struct Unk020d34c4 data_0210cd78;
extern u8 data_0210cde0[];
extern struct Unk020d3328 *data_0210ceb0;
extern struct Unk0203ad5cV data_0210ceb4[];
extern struct Unk0210cf34 data_0210cf34;
extern struct Unk020d34c4 data_0210cfbc;

void func_02039f88(void);
void func_0203a038(void);
void func_0203a06c(void);
s32 func_0203a0ec(void);
void func_0203a194(void);
void func_0203a1d0(void);
void func_0203a200(void);
void func_0203a474(void);
void func_0203a4ac(void);
void func_0203a518(void);
void func_0203a624(void);
void func_0203a678(void);
void func_0203a6f4(void);
void func_0203aa48(void);
s32 func_0203ab9c();
void func_0203aba0(void);
void func_0203abe4(void);
