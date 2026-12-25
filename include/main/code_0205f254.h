#pragma once

#include "types.h"
#include "main/code_020194b8.h"

struct Unk0202f35c;
struct Unk0205f254X;
struct Unk0205f254Z;
struct Unk0205f59cW;
struct Unk0205fba4X;
struct Unk0205febcZ;
struct Unk020d34c4;
struct Unk0210bc6c;

struct Unk0205f254X {
    /* 00 */ void (*mUnk_00)();
    /* 04 */ s32 pad_04[6];
    /* 1c */ struct Unk0205febcZ *mUnk_1c;
    /* 20 */ struct Unk0210bc6c *mUnk_20;
    /* 24 */ struct Unk0210bc6c *mUnk_24;
    /* 28 */ s32 mUnk_28;
};

struct Unk0205f254Z {
    /* 0 */ s32 mUnk_00[4];
};

struct Unk0205f59cW {
    /* 00 */ void (*mUnk_00)();
    /* 04 */ s32 pad_04[3];
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 pad_14[2];
    /* 1c */ struct Unk0205febcZ *mUnk_1c;
    /* 20 */ struct Unk0210bc6c *mUnk_20;
    /* 24 */ struct Unk0210bc6c *mUnk_24;
    /* 28 */ s32 mUnk_28;
    /* 2c */ s32 mUnk_2c;
    /* 30 */ s32 mUnk_30;
};

struct Unk0205fba4X {
    /* 00 */ void (*mUnk_00)();
    /* 04 */ s32 pad_04[6];
    /* 1c */ struct Unk0205febcZ *mUnk_1c;
    /* 20 */ struct Unk0210bc6c *mUnk_20;
    /* 24 */ s32 pad_24[1];
    /* 28 */ s32 mUnk_28;
};

extern struct Unk0205f254Z data_0208418c;
extern s32 data_020bcdf0[];
extern s32 data_020bce00[];
extern s32 data_0211224c;
extern struct Unk020d34c4 data_02112254;
extern struct Unk020d34c4 data_021122bc;
extern struct Unk020d34c4 data_02112324;

void func_0205f254(void);
void func_0205f3fc(void);
struct Unk0210bc6c *func_0205f4f0(s32 a0);
void func_0205f59c(void);
void func_0205f774(s32 a0);
void func_0205f8dc(void);
void func_0205fa38(void);
void func_0205fba4(void);
void func_0205fc00(void);
void func_0205fd40(void);
struct Unk0202f35c *func_0205fde8(void);
