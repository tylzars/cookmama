#pragma once

#include "types.h"
#include "main/code_020194b8.h"
#include "main/code_0201c690.h"

struct PictureFileNames;
struct CookAmountPictures;
struct CookAmountWork;
struct Unk02041654Y;
struct Unk020416dcW;
struct Unk020416dcX;
struct Unk020416dcY;
struct Unk020416dcZ;
struct PictureFiles;
struct Picture;

struct CookAmountPictures {
    /* 00 */ struct Picture *mPictures[18];
    /* 48 */ struct Picture *mPanPicture;
    /* 4c */ struct Picture *mUnk_4c;
    /* 50 */ struct Picture *mUnk_50;
    /* 54 */ struct Picture *mUnk_54;
    /* 58 */ struct Picture *mUnk_58;
    /* 5c */ s32 pad_5c[3];
    /* 68 */ struct Picture *mLidPicture;
    /* 6c */ struct Picture *mSwitchPicture;
    /* 70 */ struct Picture *mUnk_70;
    /* 74 */ s32 pad_74[2];
    /* 7c */ struct Picture *mUnk_7c;
};

struct CookAmountWork {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[8];
    /* 24 */ s32 mFlags;
    /* 28 */ u8 pad_28[0x2];
    /* 2a */ s16 mAmounts[7];
    /* 38 */ s16 mAmountCount;
};

struct Unk02041654Y {
    /* 0 */ s32 pad_00[3];
    /* c */ u16 mUnk_0c;
    /* e */ u16 mUnk_0e;
};

struct Unk020416dcW {
    /* 00 */ struct Unk020416dcZ *mUnk_00[10];
    /* 28 */ struct Unk020416dcY *mUnk_28;
};

struct Unk020416dcX {
    /* 00 */ u8 pad_00[0x2a];
    /* 2a */ s16 mPieceIndex;
    /* 2c */ u8 pad_2c[0x1a];
    /* 46 */ s16 mAngleIncreasing;
    /* 48 */ s16 mSpinSpeed;
    /* 4a */ u8 pad_4a[0x2];
    /* 4c */ s16 mSpinFrames;
};

struct Unk020416dcY {
    /* 00 */ s32 pad_00[4];
    /* 10 */ u16 mUnk_10;
};

struct Unk020416dcZ {
    /* 00 */ u8 pad_00[0x6];
    /* 06 */ s16 mUnk_06;
    /* 08 */ s16 mUnk_08;
    /* 0a */ u8 pad_0a[0x6];
    /* 10 */ u16 mUnk_10;
};

extern u8 gCookAmountBgPaletteName[];
extern char gCookAmountMamaText[];
extern struct PictureFiles gCookAmountSp10Files;
extern struct PictureFiles gCookAmountFontFiles;
extern struct Picture *gCoatFoodsPictures[0x1c];

void CookAmountCreatePictures(void);
s32 CookAmountPrintTitle(void);
void CookAmountWaitStart(void);
void CookAmountStart(void);
void CookAmountRelease(void);
void CookAmountLoad(void);
s32 CookAmountLoadScreen(void);
void CookAmountExit(void);
void CookAmountInit(void);
void CoatFoodsWaitEnd(void);
void CoatFoodsGrowPicture(void);
void CoatFoodsUpdateSpin(void);
