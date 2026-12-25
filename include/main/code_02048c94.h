#pragma once

#include "types.h"
#include "main/code_020194b8.h"
#include "main/code_0201c690.h"

struct PictureSource;
struct Unk020492e4Z;
struct Unk02049594Z;
struct PictureFiles;
struct Unk0210bc6c;
struct Unk0210f8a8;

struct Unk020492e4Z {
    /* 00 */ void (*mUnk_00)();
    /* 04 */ s32 pad_04[8];
    /* 24 */ s32 mUnk_24;
    /* 28 */ s32 mUnk_28;
    /* 2c */ s32 mUnk_2c;
    /* 30 */ u16 mUnk_30;
    /* 32 */ u16 mUnk_32;
    /* 34 */ u8 pad_34[0x1e];
    /* 52 */ u16 mUnk_52;
};

struct Unk02049594Z {
    /* 00 */ s32 pad_00[4];
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 pad_14[2];
    /* 1c */ s16 mUnk_1c;
    /* 1e */ s16 mUnk_1e;
    /* 20 */ s16 *mUnk_20;
    /* 24 */ s32 *mUnk_24;
};

struct Unk0210f8a8 {
    /* 00 */ struct Unk0210bc6c *mUnk_00[20];
    /* 50 */ struct Unk0210bc6c *mUnk_50;
    /* 54 */ struct Unk0210bc6c *mUnk_54;
};

extern struct PictureFiles data_0210f7d8;
extern struct PictureFiles data_0210f840;
extern struct Unk0210f8a8 data_0210f8a8;
extern struct PictureFiles data_0210f968;

void func_02048c94(void);
s32 func_02049288(void);
void func_0204929c(void);
void func_020492e4(void);
void func_02049354(void);
void func_02049388(void);
s32 func_02049408(void);
void func_02049474(void);
void func_020494b0(void);
void func_0204953c(void);
void func_02049560(void);
void func_02049594(void);
