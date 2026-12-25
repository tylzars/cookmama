#pragma once

#include "types.h"
#include "main/code_02018efc.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c9a8.h"
#include "main/code_020418e0.h"

struct PictureFileNames;
struct CookAmountPictures;
struct CookAmountWork;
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
