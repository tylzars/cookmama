#pragma once

#include "types.h"
#include "main/code_020194b8.h"

struct Unk0203cd94X;
struct PictureFiles;

struct Unk0203cd94X {
    /* 00 */ void (*mUnk_00)();
    /* 04 */ u8 pad_04[0x20];
    /* 24 */ s16 mUnk_24;
    /* 26 */ u16 mUnk_26;
    /* 28 */ s16 mUnk_28;
    /* 2a */ s16 mUnk_2a;
    /* 2c */ s16 mUnk_2c;
    /* 2e */ s16 mUnk_2e;
    /* 30 */ s16 mUnk_30;
    /* 32 */ s16 mUnk_32[3][4];
    /* 4a */ s16 mUnk_4a[3][4];
    /* 62 */ s16 mUnk_62[3];
    /* 68 */ s16 mUnk_68;
    /* 6a */ s16 mUnk_6a;
};

extern struct PictureFiles data_0210d650;
extern struct PictureFiles data_0210d6b8;

void func_0203cd94(void);
