#pragma once

#include "types.h"
#include "main/code_020194b8.h"

struct ResultEffectWork;
struct ResultWork;
struct PictureFiles;
struct Unk0210bc6c;

struct ResultEffectWork {
    /* 00 */ s32 pad_00[8];
    /* 20 */ s32 mState;
    /* 24 */ s32 mIndex;
    /* 28 */ s32 mCount;
    /* 2c */ s32 mTimer;
    /* 30 */ s32 pad_30[1];
    /* 34 */ struct Unk0210bc6c *mPictures[1];
};

struct ResultWork {
    /* 00 */ s32 pad_00[4];
    /* 10 */ s32 mRemoveRequested;
    /* 14 */ s32 pad_14[2];
    /* 1c */ s32 mStateFrames;
    /* 20 */ s32 mState;
    /* 24 */ s32 mScore;
    /* 28 */ void (*mNextSceneFunc)();
    /* 2c */ struct Unk0210bc6c *mPictures[1];
    /* 30 */ struct Unk0210bc6c *mUnk_30;
    /* 34 */ struct Unk0210bc6c *mUnk_34;
    /* 38 */ struct Unk0210bc6c *mUnk_38;
    /* 3c */ struct Unk0210bc6c *mUnk_3c;
    /* 40 */ struct Unk0210bc6c *mUnk_40;
    /* 44 */ struct Unk0210bc6c *mUnk_44;
    /* 48 */ s32 pad_48[2];
    /* 50 */ struct Unk0210bc6c *mUnk_50;
    /* 54 */ struct Unk0210bc6c *mUnk_54;
    /* 58 */ struct Unk0210bc6c *mUnk_58;
    /* 5c */ struct Unk0210bc6c *mOnesDigitPicture;
};

extern struct PictureFiles gResultFoodFiles;
extern struct PictureFiles gResultFiles;
extern u8 gResultInfoU02Files[];
extern u8 gResultInfoU01Files[];
extern u8 gResultFontFiles[];

void AdvanceResultRank(void);
s32 ComputeResultEffectX(struct ResultEffectWork *work);
void AdvanceResultEffect(void);
void StartResultEffects(s32 score);
s32 PrintResultRecipeName(void);
void CreateResultPictures(struct ResultWork *work);
