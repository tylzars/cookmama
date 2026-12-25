#pragma once

#include "types.h"
#include "main/code_020194b8.h"
#include "main/code_0201c690.h"

struct PictureSource;
struct Unk020317b8Z;
struct Unk02031a8cZ;
struct Unk02031ac0Y;
struct PictureFiles;
struct CaptionTask;
struct Unk0210b584;
struct Unk0210bc6c;

struct Unk020317b8Z {
    /* 00 */ void (*mUnk_00)();
    /* 04 */ s32 pad_04[8];
    /* 24 */ s32 mUnk_24;
    /* 28 */ s32 pad_28[1];
    /* 2c */ u16 mUnk_2c;
    /* 2e */ u8 pad_2e[0x2];
    /* 30 */ s16 mUnk_30;
    /* 32 */ u16 mUnk_32;
    /* 34 */ u16 mUnk_34;
    /* 36 */ u16 mUnk_36;
    /* 38 */ u16 mUnk_38;
    /* 3a */ u16 mUnk_3a;
};

struct Unk02031a8cZ {
    /* 00 */ s32 pad_00[4];
    /* 10 */ s32 mUnk_10;
};

struct Unk02031ac0Y {
    /* 00 */ s32 pad_00[4];
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 pad_14[5];
    /* 28 */ s32 mUnk_28;
    /* 2c */ s32 *mUnk_2c;
    /* 30 */ s16 mUnk_30;
    /* 32 */ s16 mUnk_32;
    /* 34 */ s16 *mUnk_34;
    /* 38 */ s16 mUnk_38;
};

struct Unk0210b584 {
    /* 00 */ struct Unk0210bc6c *mUnk_00[56];
    /* e0 */ struct Unk0210bc6c *mUnk_e0;
    /* e4 */ struct Unk0210bc6c *mUnk_e4;
};

struct CaptionTask {
    /* 00 */ s32 pad_00[9];
    /* 24 */ s16 mShownFrames;
    /* 26 */ u8 pad_26[0x2];
    /* 28 */ u8 *mFontFiles;
    /* 2c */ u8 *mText;
    /* 30 */ s16 mStatus;
    /* 32 */ s16 mY;
};

extern u8 data_020b05e4[];
extern struct PictureFiles data_0210b2d8;
extern struct PictureFiles data_0210b478;
extern struct PictureFiles data_0210b4e0;
extern s32 gTenderizeVariant;
extern s16 gTenderizeTimers[];
extern struct Unk0210b584 data_0210b584;

void func_020312f0(void);
void func_02031694(void);
void func_02031788(void);
void func_020317b8(void);
void func_02031844(void);
void func_02031878(void);
s32 func_02031918(void);
void func_020319c0(void);
void func_02031a00(void);
void func_02031a8c(void);
void func_02031ac0(void);
