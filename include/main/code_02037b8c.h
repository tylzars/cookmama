#pragma once

#include "types.h"
#include "main/code_020194b8.h"
#include "main/code_0201c690.h"

struct Unk02025f2cZ;
struct Unk0202f35c;
struct Unk02037fd8V;
struct Unk0203813c;
struct Unk020383bcT;
struct Unk020383bcU;
struct Unk02038554Y;
struct Unk02038554Z;
struct Unk02038698Z;
struct Unk020d34c4;
struct Unk0210bc6c;
struct Unk0210c8f0B;
struct Unk0210c900;

struct Unk02037fd8V {
    /* 0 */ struct Unk02025f2cZ mUnk_00;
};

struct Unk0203813c {
    /* 00 */ u8 pad_00[0x10];
    /* 10 */ u16 mUnk_10;
};

struct Unk020383bcT {
    /* 0 */ struct Unk02025f2cZ mUnk_00;
};

struct Unk020383bcU {
    /* 0 */ struct Unk02025f2cZ mUnk_00;
};

struct Unk02038554Z {
    /* 0 */ s32 mUnk_00[7];
};

struct Unk02038554Y {
    /* 0 */ struct Unk02038554Z mUnk_00[5];
};

struct Unk02038698Z {
    /* 00 */ s32 pad_00[4];
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 pad_14[3];
    /* 20 */ s32 mUnk_20;
    /* 24 */ s32 mUnk_24;
};

struct Unk0210c8f0B {
    /* 00 */ s32 pad_00[5];
    /* 14 */ s32 (*mUnk_14)();
    /* 18 */ s32 pad_18[1];
    /* 1c */ char *mUnk_1c;
    /* 20 */ u8 *mUnk_20;
    /* 24 */ s16 mUnk_24;
};

struct Unk0210c900 {
    /* 00 */ struct Unk0210bc6c *mUnk_00;
    /* 04 */ struct Unk0203813c *mUnk_04;
    /* 08 */ struct Unk0210bc6c *mUnk_08;
    /* 0c */ struct Unk0210bc6c *mUnk_0c;
    /* 10 */ struct Unk0210bc6c *mUnk_10;
    /* 14 */ struct Unk0210bc6c *mUnk_14;
};

extern struct Unk020383bcU data_02082148;
extern struct Unk02037fd8V data_02082170;
extern struct Unk020383bcT data_02082198;
extern struct Unk02038554Y data_020821c0;
extern char data_020b5e6c[];
extern char data_020b5e8c[];
extern s16 data_0210c8e4;
extern s16 data_0210c8e8;
extern s32 data_0210c8ec;
extern struct Unk0210c8f0B *data_0210c8f0;
extern s32 data_0210c8f4;
extern s32 (*data_0210c8f8)();
extern s32 data_0210c8fc;
extern struct Unk0210c900 data_0210c900;
extern u8 data_0210c904[];
extern u8 data_0210c908[];
extern u8 data_0210c90c[];
extern u8 data_0210c910[];
extern u8 data_0210c914[];
extern struct Unk020d34c4 data_0210c918;
extern struct Unk020d34c4 data_0210c980;
extern struct Unk020d34c4 data_0210c9e8;
extern struct Unk0210bc6c *data_0210ca5c[9];
extern struct Unk020d34c4 data_0210ca80;

void func_02037b8c(void);
void func_02037c34(void);
void func_02037cb8(void);
void func_02037cc4(void);
void func_02037cf4(char *a0);
void func_02037d78(void);
void func_02037f40(void);
void func_02037f5c(char *a0);
void func_02037fd8(void *a0);
void func_020380f0(void (*a0)());
void func_02038100(void);
void func_0203813c(void);
void func_02038288(void);
void func_0203830c(s32 a0);
s32 func_0203834c(void);
void func_0203835c(s32 a0);
s32 func_02038374(void);
s32 func_02038384(s32 a0);
s32 func_02038394(s32 a0);
void *func_020383a4(void);
void *func_020383b0(void);
void func_020383bc(s32 a0);
void func_02038554(void);
void func_02038668(void);
void func_02038698(void);
