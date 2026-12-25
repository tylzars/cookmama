#pragma once

#include "types.h"

struct ChopWork;
struct Unk0210bc6c;

struct ChopWork {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[3];
    /* 10 */ s32 mRemoveRequested;
    /* 14 */ s32 pad_14[2];
    /* 1c */ struct Unk0210bc6c *mFoodPicture;
    /* 20 */ struct Unk0210bc6c *mSlidingPicture;
    /* 24 */ struct Unk0210bc6c *mSlidingShadowPicture;
    /* 28 */ struct Unk0210bc6c *mKnifePicture;
    /* 2c */ struct Unk0210bc6c *mSecondPicture;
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
