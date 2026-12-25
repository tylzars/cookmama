#pragma once

#include "types.h"
#include "main/code_02018efc.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c9a8.h"

struct PictureSource;
struct RiceTimerWork;
struct Unk0205a134B;
struct Unk0205a134C;
struct ChopPieceWork;
struct ChopParams;
struct PictureFiles;
struct Picture;

struct RiceTimerWork {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[6];
    /* 1c */ struct Picture *mPictures[12];
    /* 4c */ struct Picture *mConfirmPicture;
    /* 50 */ s32 mMinutes;
    /* 54 */ s32 mStateFrames;
    /* 58 */ s32 mPressedIndex;
    /* 5c */ s32 mGoalMinutes;
    /* 60 */ BOOL mIsConfirmed;
};

struct Unk0205a134B {
    /* 00 */ u8 pad_00[0x17];
    /* 17 */ s8 mUnk_17;
};

struct Unk0205a134C {
    /* 00 */ u8 pad_00[0x17];
    /* 17 */ s8 mUnk_17;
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

extern s32 gRiceTimerGoalMinutes[];
extern char gRiceTimerText[];
extern struct PictureFiles gRiceTimerSp00Files;
extern struct PictureFiles gRiceTimerFontFiles;
extern s32 gChopKind;
extern struct ChopParams *gChopParams;
extern struct PictureFiles gChopSp10Files;

void RiceTimerPlay(void);
void RiceTimerWaitStart(void);
void RiceTimerCreatePictures(void);
void RiceTimerStart(void);
void RiceTimerRelease(void);
void RiceTimerLoad(void);
s32 RiceTimerLoadScreen(void);
void RiceTimerExit(void);
void RiceTimerUpdate(void);
void RiceTimerInit(void);
void ChopSliceScaleKind18(void);
void ChopSliceScaleKind7(void);
void ChopSliceScaleKind5(void);
void ChopSliceScaleKind15(void);
void ChopSliceScaleKind2(void);
void NopChopPiece(void);
void ChopSliceSetRestAnim(void);
void AdvanceChopSlice(void);
void ChopSliceInit(void);
