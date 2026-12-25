#pragma once

#include "types.h"
#include "main/code_02018efc.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c9a8.h"

struct PictureFileNames;
struct CoatVariant;
struct CoatIngredient;
struct PictureFiles;
struct Picture;

struct CoatVariant {
    /* 0 */ s16 mIngredientCount;
    /* 2 */ s16 mSp10FileNumber;
    /* 4 */ s16 mSp00FileNumber;
};

struct CoatIngredient {
    /* 0 */ struct Picture *mPicture;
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
