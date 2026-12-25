#pragma once

#include "types.h"

struct StepSelectWork;
struct Unk0210bc6c;

struct StepSelectWork {
    /* 00 */ s32 pad_00[7];
    /* 1c */ s32 mStateFrames;
    /* 20 */ s32 mState;
    /* 24 */ void (*mNextSceneFunc)();
    /* 28 */ s32 pad_28[1];
    /* 2c */ struct Unk0210bc6c *mUnk_2c;
    /* 30 */ struct Unk0210bc6c *mUnk_30;
    /* 34 */ struct Unk0210bc6c *mUnk_34;
    /* 38 */ struct Unk0210bc6c *mUnk_38;
    /* 3c */ struct Unk0210bc6c *mUnk_3c;
    /* 40 */ struct Unk0210bc6c *mUnk_40;
    /* 44 */ struct Unk0210bc6c *mUnk_44;
    /* 48 */ struct Unk0210bc6c *mUnk_48;
};

extern u8 gRecipeInfoU00Files[];
extern u8 gRecipeCookObjFiles[];

void CreateStepSelectPictures(struct StepSelectWork *work);
