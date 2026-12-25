#pragma once

#include "types.h"
#include "main/code_020194b8.h"

struct Unk02048438Y;
struct PictureFiles;
struct Unk0210bc6c;

struct Unk02048438Y {
    /* 00 */ void (*mUnk_00)();
    /* 04 */ s32 pad_04[8];
    /* 24 */ s32 mUnk_24;
    /* 28 */ s32 mUnk_28;
    /* 2c */ s32 mUnk_2c;
    /* 30 */ s16 mUnk_30;
    /* 32 */ s16 mUnk_32;
    /* 34 */ s16 mUnk_34[14];
    /* 50 */ u8 pad_50[0x4];
    /* 54 */ s16 mUnk_54[14];
};

extern struct PictureFiles data_0210f708;
extern struct PictureFiles data_0210f770;

void func_02048438(void);
void func_02048730(void);
void func_02048814(void);
void func_020489c8(void);
void func_02048bd4(void);
