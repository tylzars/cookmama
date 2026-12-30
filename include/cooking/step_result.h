#pragma once

#include "types.h"
#include "cooking/recipes_and_cooking_progress.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c9a8.h"

struct StepResultWork;
struct PictureFileNames;
struct PictureFiles;
struct Picture;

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
    /* 38 */ struct Picture *mOj01Picture;
    /* 3c */ struct Picture *mLeadInPicture;
    /* 40 */ struct Picture *mResultAnimPicture;
    /* 44 */ struct Picture *mUnk_44;
    /* 48 */ struct Picture *mResultPicture;
};

extern struct PictureFiles gStepResultFiles[2];

void CreateStepResultPictures(struct StepResultWork *work);
void StepResultLoad(void);
void StepResultExit(struct StepResultWork *work);
