#pragma once

#include "types.h"
#include "main/code_020194b8.h"
#include "main/code_0201c690.h"

struct PictureFileNames;
struct Unk0203d760Y;
struct Unk0203ddb4W;
struct Unk0203e074Z;
struct CoatVariant;
struct CoatIngredient;
struct PictureFiles;
struct Unk0210bc6c;

struct Unk0203d760Y {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ u8 pad_04[0x26];
    /* 2a */ s16 mStickCount;
};

struct Unk0203ddb4W {
    /* 00 */ s32 pad_00[26];
    /* 68 */ u16 mRoundCount;
    /* 6a */ u16 mCorrectCount;
};

struct Unk0203e074Z {
    /* 00 */ s32 pad_00[4];
    /* 10 */ s32 mRemoveRequested;
    /* 14 */ s32 pad_14[4];
    /* 24 */ s16 mIngredientIndex;
    /* 26 */ s16 mDoneLimit;
    /* 28 */ s32 mDoneCount;
};

struct CoatVariant {
    /* 0 */ s16 mIngredientCount;
    /* 2 */ s16 mSp10FileNumber;
    /* 4 */ s16 mSp00FileNumber;
};

struct CoatIngredient {
    /* 0 */ struct Unk0210bc6c *mPicture;
    /* 4 */ s16 mTurnCount;
    /* 6 */ u16 mTurningLeft;
    /* 8 */ s16 mTurning;
    /* a */ u8 pad_0a[0x2];
};

extern u8 gPlaceOnStickBgPaletteName[];
extern struct CoatVariant gCoatVariants[];
extern s16 gPlaceOnStickVariant;
extern struct PictureFiles gPlaceOnStickMainFontFiles;
extern struct PictureFiles gPlaceOnStickFontFiles;
extern s32 gCoatVariant;
extern struct PictureFiles gCoatFiles[5];
extern struct CoatIngredient gCoatIngredients[2];

void PlaceOnStickWaitTouch(void);
void PlaceOnStickCreatePictures(void);
void PlaceOnStickPrintTitle(void);
void PlaceOnStickWaitStart(void);
void PlaceOnStickStart(void);
void PlaceOnStickRelease(void);
void PlaceOnStickLoad(void);
s32 PlaceOnStickLoadScreen(void);
void PlaceOnStickExit(void);
void PlaceOnStickInit(void);
void CoatWaitEnd(void);
void CoatNextIngredient(void);
