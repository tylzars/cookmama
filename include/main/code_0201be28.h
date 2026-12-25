#pragma once

#include "types.h"
#include "main/code_020194b8.h"

struct StepSelectWork;
struct Picture;

struct StepSelectWork {
    /* 00 */ s32 pad_00[7];
    /* 1c */ s32 mStateFrames;
    /* 20 */ s32 mState;
    /* 24 */ void (*mNextSceneFunc)();
    /* 28 */ s32 pad_28[1];
    /* 2c */ struct Picture *mUnk_2c;
    /* 30 */ struct Picture *mUnk_30;
    /* 34 */ struct Picture *mUnk_34;
    /* 38 */ struct Picture *mUnk_38;
    /* 3c */ struct Picture *mUnk_3c;
    /* 40 */ struct Picture *mUnk_40;
    /* 44 */ struct Picture *mUnk_44;
    /* 48 */ struct Picture *mUnk_48;
};

extern struct PictureFiles gRecipeInfoU00Files;
extern struct PictureFiles gRecipeCookObjFiles;

void CreateStepSelectPictures(struct StepSelectWork *work);
