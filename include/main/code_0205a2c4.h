#pragma once

#include "types.h"
#include "main/code_02059b8c.h"
#include "cooking/recipes_and_cooking_progress.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c9a8.h"

struct Picture;
struct PictureFiles;

struct ChopParams {
    /* 00 */ s16 mClockFrameCount;
    /* 02 */ u8 mFileNumber;
    /* 03 */ u8 pad_03[0x1];
    /* 04 */ s16 mSrcX;
    /* 06 */ s16 mSrcY;
    /* 08 */ u16 mWidth;
    /* 0a */ u16 mHeight;
    /* 0c */ u16 mSliceWidth;
    /* 0e */ u16 mUseSlices;
    /* 10 */ u16 mCutCount;
    /* 12 */ u16 mSoundEffect;
};

struct ChopPieceWork {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[6];
    /* 1c */ struct Picture *mPicture;
    /* 20 */ struct Picture *mSecondPicture;
    /* 24 */ s16 mX;
    /* 26 */ s16 mY;
    /* 28 */ u16 mSrcRight;
    /* 2a */ u16 mSrcY;
    /* 2c */ u8 pad_2c[0x2];
    /* 2e */ u16 mHeight;
    /* 30 */ s32 mCutNumber;
    /* 34 */ s32 mCutGapFrames;
    /* 38 */ s32 mStateFrames;
};

struct ChopWork {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[3];
    /* 10 */ BOOL mRemoveRequested;
    /* 14 */ s32 pad_14[2];
    /* 1c */ struct Picture *mFoodPicture;
    /* 20 */ struct Picture *mSlidingPicture;
    /* 24 */ struct Picture *mSlidingShadowPicture;
    /* 28 */ struct Picture *mKnifePicture;
    /* 2c */ struct Picture *mSecondPicture;
    /* 30 */ s32 mCutCount;
    /* 34 */ s32 mStateFrames;
    /* 38 */ s32 mCutGapFrames;
    /* 3c */ s32 mQuickCutCount;
};

struct GuideWork {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[3];
    /* 10 */ BOOL mRemoveRequested;
    /* 14 */ void (*mExitCallback)();
    /* 18 */ s32 pad_18[1];
    /* 1c */ struct Picture *mPicture;
    /* 20 */ s32 mState;
    /* 24 */ s32 mBlinkFrames;
};

extern void (*gChopNextScene)();
extern s32 gChopRoundKinds[];
extern struct ChopParams gChopRoundParams[];
extern struct ChopParams gChopKindParams[];
extern struct PictureFiles gChopFiles[3];
extern s32 gChopKind;
extern struct ChopParams *gChopParams;

void ChopSliceInit(void);
void AdvanceChopSlice(void);
void ChopSliceSetRestAnim(void);
void NopChopPiece(void);
void ChopSliceScaleKind2(void);
void ChopSliceScaleKind15(void);
void ChopSliceScaleKind5(void);
void ChopSliceScaleKind7(void);
void ChopSliceScaleKind18(void);
void ChopScrapsInit(void);
void ChopCutFood(void);
void ChopWaitEnd(void);
void ChopPlay(void);
void ChopWaitStart(void);
void ChopCreatePictures(void);
void ChopStart(void);
void ChopRelease(void);
void ChopLoad(void);
s32 ChopLoadScreen(void);
void ChopExit(void);
void ChopUpdate(void);
void ChopInit(void);
