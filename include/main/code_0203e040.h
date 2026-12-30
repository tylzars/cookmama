#pragma once

#include "types.h"
#include "main/code_02031a8c.h"
#include "main/code_020323fc.h"
#include "cooking/recipes_and_cooking_progress.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c9a8.h"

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

struct CoatTurnWork {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[3];
    /* 10 */ BOOL mRemoveRequested;
    /* 14 */ s32 pad_14[2];
    /* 1c */ s32 mStateFrames;
    /* 20 */ s32 *mDoneCountPtr;
    /* 24 */ s16 mIngredientIndex;
    /* 26 */ s16 mDoneLimit;
    /* 28 */ s32 mDoneCount;
    /* 2c */ s16 *mTurningCountPtr;
};

struct CoatWork {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[3];
    /* 10 */ BOOL mRemoveRequested;
    /* 14 */ s32 pad_14[2];
    /* 1c */ s32 mFlags;
    /* 20 */ s32 mUnk_20;
    /* 24 */ s32 mDoneCount;
    /* 28 */ s16 mHeldIndex;
    /* 2a */ s16 mDragStartX;
    /* 2c */ s16 mDoneLimit;
    /* 2e */ s16 mTurningCount;
};

struct CoatPictures {
    /* 00 */ struct Picture *mPictures[14];
    /* 38 */ struct Picture *mUnk_38;
};

extern struct CoatVariant gCoatVariants[];
extern s32 gCoatVariant;
extern struct PictureFiles gCoatFiles[5];
extern struct CoatIngredient gCoatIngredients[2];
extern struct CoatPictures gCoatPictures;

void CoatNextIngredient(void);
void CoatWaitEnd(void);
void CoatTurnIngredient(void);
void CoatPlay(void);
void CoatCreatePictures(void);
void CoatPrintTitleAndPictures(void);
void CoatWaitStart(void);
void CoatStart(void);
void CoatRelease(void);
void CoatLoad(void);
s32 CoatLoadScreen(void);
void CoatExit(void);
void CoatInit(void);
