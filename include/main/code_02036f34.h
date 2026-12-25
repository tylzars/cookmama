#pragma once

#include "types.h"
#include "main/code_020194b8.h"
#include "main/code_0201c690.h"
#include "main/code_02031cc4.h"

struct Unk020226d0;
struct Unk02036f34Z;
struct Unk02037400Z;
struct Unk02037578Z;
struct Unk020379c8;
struct Unk020820a8;
struct Unk020b5914;
struct Unk020b5916;
struct Unk020d34c4;
struct Unk0210bc6c;

struct Unk02036f34Z {
    /* 00 */ s32 (*mUnk_00)();
    /* 04 */ s32 pad_04[8];
    /* 24 */ s32 mUnk_24;
    /* 28 */ s32 pad_28[1];
    /* 2c */ s16 mUnk_2c;
    /* 2e */ s16 mUnk_2e;
    /* 30 */ s32 mUnk_30;
};

struct Unk02037400Z {
    /* 00 */ s32 (*mUnk_00)();
    /* 04 */ s32 pad_04[8];
    /* 24 */ s32 mUnk_24;
    /* 28 */ s32 pad_28[2];
    /* 30 */ s32 mUnk_30;
    /* 34 */ s32 mUnk_34;
    /* 38 */ s32 mUnk_38;
};

struct Unk02037578Z {
    /* 0 */ s32 mUnk_00[14];
};

struct Unk020820a8 {
    /* 0 */ struct Unk020226d0 mUnk_00[4];
};

struct Unk020b5914 {
    /* 0 */ s16 mUnk_00;
    /* 2 */ u8 pad_02[0x2];
};

struct Unk020b5916 {
    /* 0 */ s16 mUnk_00;
    /* 2 */ u8 pad_02[0x2];
};

extern u8 data_02082070[];
extern struct Unk020820a8 data_020820a8;
extern struct Unk020b5914 data_020b5914[];
extern struct Unk020b5916 data_020b5916[];
extern u8 data_020b5b40[];
extern u8 data_020b5df4[];
extern u8 data_020b5df8[];
extern u8 data_020b5e00[];
extern u8 data_020b5e0c[];
extern u8 data_020b5e10[];
extern u8 data_020b5e18[];
extern u8 data_020b5e24[];
extern u8 data_020b5e28[];
extern u8 data_020b5e30[];
extern u8 data_020b5e3c[];
extern u8 data_020b5e40[];
extern u8 data_020b5e48[];
extern u8 data_020b5e54[];
extern u8 data_020b5e58[];
extern u8 data_020b5e60[];
extern s32 data_0210c0ac;
extern struct Unk020d34c4 data_0210c1a4;
extern struct Unk020d34c4 data_0210c274;
extern u8 data_0210c2dc[];

void func_02036f34(void);
void func_020372f8(void);
s32 func_020373ac(void);
void func_020373c0(void);
void func_02037400(void);
void func_02037478(void);
void func_020374ac(void);
s32 func_02037578(void);
void func_02037620(void);
void func_02037694(void);
void func_0203773c(s32 a0);
void func_02037748(struct Unk0210bc6c **a0, s32 a1, s32 a2, s32 a3);
s32 func_0203781c(struct Unk0210bc6c *a0, s32 a1, s32 a2);
s32 func_020378e0(struct Unk0210bc6c *a0, s32 a1, s32 a2);
void func_020379c8(struct Unk020379c8 *a0, s32 a1, s32 a2);
