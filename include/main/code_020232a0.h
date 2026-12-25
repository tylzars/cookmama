#pragma once

#include "types.h"

struct MenuButtonWork;
struct Picture;

struct MenuButtonWork {
    /* 00 */ s32 pad_00[7];
    /* 1c */ s32 mStateFrames;
    /* 20 */ s32 mState;
    /* 24 */ s32 mKind;
    /* 28 */ s32 mDelayFrameCount;
    /* 2c */ s32 pad_2c[5];
    /* 40 */ void (*mNextSceneFunc)();
    /* 44 */ struct Picture *mPicture;
};

extern void (*gRecipeSelectNextScene)();
extern s32 gFirstMixRecipe;
extern s32 gNewRecipeShowing;
extern s32 gRecipePageTurning;
extern s32 gRecipeCloseRequested;
extern s32 gConfirmingMix;

void AdvanceRecipeButton(void);
