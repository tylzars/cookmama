#pragma once

#include "types.h"
#include "main/code_020194b8.h"

struct CoatFoodsWork;
struct Unk02041fbcY;
struct PictureFiles;
struct Picture;

struct CoatFoodsWork {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[6];
    /* 1c */ s32 mFlags;
    /* 20 */ s32 mStateFrames;
    /* 24 */ s32 mDoneCount;
    /* 28 */ s16 mRollCount;
    /* 2a */ s16 mPieceIndex;
    /* 2c */ s16 mState;
    /* 2e */ s16 mRollDirection;
    /* 30 */ s16 mPieceDone[4];
    /* 38 */ s16 mTargetX;
    /* 3a */ s16 mTargetY;
    /* 3c */ s16 mXPerFrame;
    /* 3e */ s16 mYPerFrame;
    /* 40 */ s16 mAnglePerFrame;
    /* 42 */ s16 mPrevSector;
    /* 44 */ s16 mHalfTurnSector;
    /* 46 */ s16 mAngleIncreasing;
    /* 48 */ s16 mSpinSpeed;
    /* 4a */ u8 pad_4a[0x2];
    /* 4c */ s16 mSpinFrames;
    /* 4e */ u8 pad_4e[0x2];
    /* 50 */ s32 mWrapped;
};

struct Unk02041fbcY {
    /* 00 */ s32 pad_00[7];
    /* 1c */ s16 mPieceIndex;
};

extern struct PictureFiles gCoatFoodsSp00Files;
extern struct PictureFiles gCoatFoodsSp10Files;

void CoatFoodsPlayCircle(void);
void CoatFoodsPlaySwipe(void);
void CoatFoodsMovePiece(void);
