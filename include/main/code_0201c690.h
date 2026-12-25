#pragma once

#include "types.h"

struct Unk0201c740Z;
struct Unk0201ccd8W;
struct Unk0201ccd8Y;
struct Unk0201cfa4Z;
struct PictureFileNames;
struct PictureSource;
struct Unk020812e8B;
struct Unk020a7358;
struct Unk0210bc6c;

struct Unk0201c740Z {
    /* 00 */ s32 pad_00[7];
    /* 1c */ s32 mUnk_1c;
};

struct Unk0201ccd8W {
    /* 0 */ s32 mUnk_00;
    /* 4 */ s32 mUnk_04;
    /* 8 */ s32 mUnk_08;
    /* c */ s32 mUnk_0c;
};

struct Unk0201ccd8Y {
    /* 00 */ s32 pad_00[4];
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 pad_14[2];
    /* 1c */ s32 mUnk_1c;
    /* 20 */ s32 mUnk_20;
    /* 24 */ s32 mUnk_24;
    /* 28 */ s32 mUnk_28;
    /* 2c */ void *mUnk_2c;
    /* 30 */ struct Unk0210bc6c *mUnk_30;
};

struct Unk0201cfa4Z {
    /* 00 */ s32 mUnk_00;
    /* 04 */ s32 pad_04[8];
    /* 24 */ s32 mUnk_24;
    /* 28 */ s32 pad_28[1];
    /* 2c */ u8 *mUnk_2c;
};

struct PictureSource {
    /* 00 */ s32 mTarget;
    /* 04 */ char *mCharsName;
    /* 08 */ char *mNcbrName;
    /* 0c */ char *mCellsName;
    /* 10 */ char *mCellAnimsName;
    /* 14 */ char *mPaletteName;
    /* 18 */ s32 pad_18[1];
    /* 1c */ s32 mCharsAddress;
    /* 20 */ s32 mPaletteAddress;
    /* 24 */ s32 pad_24[1];
};

struct PictureFileNames {
    /* 0 */ struct PictureSource mSource;
};

struct Unk020812e8B {
    /* 00 */ u8 pad_00[0x4];
    /* 04 */ s32 mUnk_04;
    /* 08 */ s32 mUnk_08;
    /* 0c */ s32 mUnk_0c;
    /* 10 */ u8 pad_10[0xc];
};
extern u8 data_020a9838[];
extern u8 data_020a9858[];
extern struct Unk0201ccd8W data_020a9db4[];
extern s32 data_020d37a0;

void func_0201c690(void);
void func_0201c740(void);
void func_0201c7a4(void);
s32 func_0201c800(void);
void func_0201c874(void);
void func_0201c8b4(void);
void func_0201c8e8(void);
struct Unk0201cfa4Z *func_0201c9a8(void);
void func_0201c9bc(void);
void func_0201ccd8(void);
void *func_0201cfa4(u8 *a0);
