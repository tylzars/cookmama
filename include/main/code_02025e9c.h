#pragma once

#include "types.h"
#include "main/code_020194b8.h"
#include "main/code_0201c690.h"
#include "main/code_0201d884.h"

struct PictureSource;
struct OpeningFadeWork;
struct OpeningButtonWork;
struct Unk020812e8B;
struct PictureFiles;
struct Unk0210bc6c;

struct OpeningFadeWork {
    /* 00 */ s32 pad_00[4];
    /* 10 */ s32 mRemoveRequested;
    /* 14 */ s32 pad_14[2];
    /* 1c */ s32 mStateFrames;
    /* 20 */ s32 mState;
    /* 24 */ s32 mOutcome;
    /* 28 */ s32 pad_28[4];
    /* 38 */ struct Unk0210bc6c *mPicture;
    /* 3c */ struct Unk0210bc6c *mUnk_3c;
};

struct OpeningButtonWork {
    /* 00 */ s32 pad_00[4];
    /* 10 */ s32 mRemoveRequested;
    /* 14 */ s32 pad_14[2];
    /* 1c */ s32 mStateFrames;
    /* 20 */ s32 mState;
    /* 24 */ s32 mOutcome;
    /* 28 */ s32 mDelayFrameCount;
    /* 2c */ s32 mShrinking;
    /* 30 */ s32 mScaleFrames;
    /* 34 */ s32 pad_34[1];
    /* 38 */ struct Unk0210bc6c *mPicture;
};

extern u8 gRecipeSelectPalettePath[];
extern s32 gMixBackgroundShown;
extern s32 gOpeningOutcome;
extern s32 gOpeningState;
extern struct PictureFiles gOpeningFiles;

void AdvanceRecipeSelectScroll(void);
void ReleaseRecipeFoodFiles(void);
void LoadRecipeFoodFiles(void);
void RecipeSelectLoad(void);
void LoadMixRecipeBg(void);
void RecipeSelectLoadBg(s32 layout);
void RecipeSelectInitDisplay(void);
void RecipeSelectExit(void);
void RecipeSelectUpdate(void);
void RecipeSelectInit(void);
s32 GetCompletionFlags(void);
void AdvanceOpeningFade(void);
void AdvanceOpeningButton(void);
