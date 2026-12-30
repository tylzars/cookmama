#pragma once

#include "types.h"
#include "menu/step_select.h"
#include "menu/result.h"
#include "cooking/recipes_and_cooking_progress.h"

struct Picture;

// Values of the mState of AdvanceSeparateSprouts.
#define SEPARATE_SPROUTS_STATE_SETUP 0
#define SEPARATE_SPROUTS_STATE_INTRO 1
#define SEPARATE_SPROUTS_STATE_PLAY 2
#define SEPARATE_SPROUTS_STATE_GRADE 3
#define SEPARATE_SPROUTS_STATE_WAIT_END 4
#define SEPARATE_SPROUTS_STATE_DONE 0x63

// Values of the mState of AdvanceSeparateSproutsItem.
#define SEPARATE_SPROUTS_ITEM_SETUP 0
#define SEPARATE_SPROUTS_ITEM_INTRO 1
#define SEPARATE_SPROUTS_ITEM_PULLED_OFF 2
#define SEPARATE_SPROUTS_ITEM_WAIT_GRAB 3
#define SEPARATE_SPROUTS_ITEM_PULL 4
#define SEPARATE_SPROUTS_ITEM_DONE 0x63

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
