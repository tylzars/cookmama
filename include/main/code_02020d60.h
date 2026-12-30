#pragma once

#include "types.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c9a8.h"
#include "cooking/recipes_and_cooking_progress.h"

struct Picture;

struct SeparateSproutsItemWork {
    /* 00 */ s32 pad_00[7];
    /* 1c */ s32 mStateFrames;
    /* 20 */ s32 mState;
    /* 24 */ s32 mIndex;
    /* 28 */ s32 mCount;
    /* 2c */ s32 mPivotX;
    /* 30 */ s32 mPivotY;
    /* 34 */ s32 mPrevTouchX;
    /* 38 */ s32 mPrevTouchY;
    /* 3c */ s32 mProgressFrames;
    /* 40 */ s32 mHardPullCount;
    /* 44 */ struct Picture *mRootPicture;
    /* 48 */ struct Picture *mSproutPicture;
    /* 4c */ struct Picture *mOutcomePicture;
};

struct SeparateSproutsHintWork {
    /* 00 */ s32 pad_00[7];
    /* 1c */ s32 mFadeAlpha;
    /* 20 */ s32 mState;
    /* 24 */ s32 pad_24[2];
    /* 2c */ s32 mSwingingForward;
    /* 30 */ s32 mSwing;
    /* 34 */ s32 mFading;
    /* 38 */ s32 pad_38[1];
    /* 3c */ s32 mBlinkRising;
    /* 40 */ s32 mBlinkAlpha;
    /* 44 */ s32 pad_44[1];
    /* 48 */ s32 mSwingAngle;
    /* 4c */ s32 pad_4c[2];
    /* 54 */ struct Picture *mSwingPicture;
    /* 58 */ struct Picture *mBlinkPicture;
};

extern s32 gSeparateSproutsCounts[];
extern s32 gSeparateSproutsDoneCount;
extern s32 gSeparateSproutsRemaining;
extern s32 gSeparateSproutsCount;
extern void (*gSeparateSproutsNextScene)();
extern struct PictureFiles gSeparateSproutsFiles[3];

void SeparateSproutsInit(void);
void SeparateSproutsUpdate(void);
void SeparateSproutsExit(void);
s32 SeparateSproutsInitDisplay(void);
void SeparateSproutsLoadBg(void);
void SeparateSproutsLoad(void);
void AdvanceSeparateSprouts(void);
void NopSeparateSprouts();
void AddSeparateSproutsTasks(void);
void AdvanceSeparateSproutsHint(void);
void AdvanceSeparateSproutsItem(void);
s32 GetSeparateSproutsItemX(struct SeparateSproutsItemWork *work);
