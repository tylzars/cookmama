#pragma once

#include "types.h"
#include "main/code_020194b8.h"
#include "main/code_0201c690.h"

struct StepResultWork;
struct PictureFileNames;
struct PictureFiles;
struct Unk0210bc6c;

struct StepResultWork {
    /* 00 */ s32 pad_00[5];
    /* 14 */ void (*mExitCallback)();
    /* 18 */ s32 pad_18[1];
    /* 1c */ s32 mStateFrames;
    /* 20 */ s32 mState;
    /* 24 */ s32 mFirstWeight;
    /* 28 */ s32 mSecondWeight;
    /* 2c */ s32 mShrinking;
    /* 30 */ s32 mScaleTurnCount;
    /* 34 */ s32 mMusicVolume;
    /* 38 */ struct Unk0210bc6c *mOj01Picture;
    /* 3c */ struct Unk0210bc6c *mUnk_3c;
    /* 40 */ struct Unk0210bc6c *mUnk_40;
    /* 44 */ struct Unk0210bc6c *mUnk_44;
    /* 48 */ struct Unk0210bc6c *mResultPicture;
};

extern u8 gStepResultPalettePath[];
extern struct PictureFiles gStepResultFiles;

void CreateStepResultPictures(struct StepResultWork *work);
void StepResultLoad(void);
void StepResultExit(struct StepResultWork *work);
