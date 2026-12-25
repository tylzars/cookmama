#pragma once

#include "types.h"

struct ChopWork;
struct Picture;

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

extern void (*gChopNextScene)();

void ChopScrapsInit(void);
void ChopCutFood(void);
void ChopWaitEnd(void);
void ChopPlay(void);
void ChopWaitStart(void);
