#pragma once

#include "types.h"
#include "main/code_020194b8.h"
#include "main/code_0201c690.h"
#include "main/code_0201d884.h"

struct PictureSource;
struct Unk02026428Z;
struct Unk020265b8Y;
struct Unk020812e8B;
struct PictureFiles;
struct Unk0210bc6c;

struct Unk02026428Z {
    /* 00 */ s32 pad_00[4];
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 pad_14[2];
    /* 1c */ s32 mUnk_1c;
    /* 20 */ s32 mUnk_20;
    /* 24 */ s32 mUnk_24;
    /* 28 */ s32 pad_28[4];
    /* 38 */ struct Unk0210bc6c *mUnk_38;
    /* 3c */ struct Unk0210bc6c *mUnk_3c;
};

struct Unk020265b8Y {
    /* 00 */ s32 pad_00[4];
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 pad_14[2];
    /* 1c */ s32 mUnk_1c;
    /* 20 */ s32 mUnk_20;
    /* 24 */ s32 mUnk_24;
    /* 28 */ s32 mUnk_28;
    /* 2c */ s32 mUnk_2c;
    /* 30 */ s32 mUnk_30;
    /* 34 */ s32 pad_34[1];
    /* 38 */ struct Unk0210bc6c *mUnk_38;
};

extern u8 data_020aed74[];
extern s32 data_020d4584;
extern s32 data_020d4c68;
extern s32 data_020d4c70;
extern struct PictureFiles data_020d4c78;

void func_02025e9c(void);
void func_02025f18(void);
void func_02025f2c(void);
void func_02025f88(void);
void func_02026018(void);
void func_02026068(s32 a0);
void func_020261ac(void);
void func_02026220(void);
void func_02026264(void);
void func_02026298(void);
s32 func_020263d4(void);
void func_02026428(void);
void func_020265b8(void);
