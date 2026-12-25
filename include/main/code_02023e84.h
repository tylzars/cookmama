#pragma once

#include "types.h"

struct PromptWork;
struct RecipeIconWork;
struct Unk0210bc6c;

struct PromptWork {
    /* 00 */ s32 pad_00[4];
    /* 10 */ s32 mRemoveRequested;
    /* 14 */ s32 pad_14[2];
    /* 1c */ s32 mStateFrames;
    /* 20 */ s32 mState;
    /* 24 */ s32 mPrevSelected;
    /* 28 */ s32 mPrevFirstMix;
    /* 2c */ s32 mPrevScreenState;
    /* 30 */ s32 pad_30[8];
    /* 50 */ struct Unk0210bc6c *mPicture;
};

struct RecipeIconWork {
    /* 00 */ s32 pad_00[4];
    /* 10 */ s32 mRemoveRequested;
    /* 14 */ s32 pad_14[2];
    /* 1c */ s32 mStateFrames;
    /* 20 */ s32 mState;
    /* 24 */ s32 mSlot;
    /* 28 */ s32 mRecipeId;
    /* 2c */ s32 mShrinking;
    /* 30 */ s32 mScaleAxis;
    /* 34 */ s32 mScaleTurnCount;
    /* 38 */ s32 mUnk_38;
    /* 3c */ s32 mSwayBackward;
    /* 40 */ s32 mSwayAxis;
    /* 44 */ s32 mSwayTurnCount;
    /* 48 */ s32 mSwayFrames;
    /* 4c */ s16 mHomeX;
    /* 4e */ s16 mHomeY;
    /* 50 */ struct Unk0210bc6c *mPicture;
    /* 54 */ struct Unk0210bc6c *mRankPicture;
    /* 58 */ u8 mUnk_58[0x4];
    /* 5c */ u8 mUnk_5c[0x4];
};

extern u8 gRecipeBubbleFiles[];

void AdvanceRecipePrompt(void);
void SetupRecipeIconWobble(struct RecipeIconWork *work);
void PlaceRecipeIcon(struct RecipeIconWork *work);
