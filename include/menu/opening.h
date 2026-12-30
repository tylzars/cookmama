#pragma once

#include "types.h"
#include "cooking/recipes_and_cooking_progress.h"
#include "menu/step_select.h"
#include "menu/result.h"
#include "menu/title_menu_and_step_intro.h"

struct Picture;

struct OpeningFadeWork {
    /* 00 */ s32 pad_00[4];
    /* 10 */ BOOL mRemoveRequested;
    /* 14 */ s32 pad_14[2];
    /* 1c */ s32 mStateFrames;
    /* 20 */ s32 mState;
    /* 24 */ s32 mOutcome;
    /* 28 */ s32 pad_28[4];
    /* 38 */ struct Picture *mPicture;
    /* 3c */ struct Picture *mUnk_3c;
};

struct OpeningButtonWork {
    /* 00 */ s32 pad_00[4];
    /* 10 */ BOOL mRemoveRequested;
    /* 14 */ s32 pad_14[2];
    /* 1c */ s32 mStateFrames;
    /* 20 */ s32 mState;
    /* 24 */ s32 mOutcome;
    /* 28 */ s32 mDelayFrameCount;
    /* 2c */ s32 mShrinking;
    /* 30 */ s32 mScaleFrames;
    /* 34 */ s32 pad_34[1];
    /* 38 */ struct Picture *mPicture;
};

void AdvanceOpeningButton(void);
void AdvanceOpeningFade(void);
s32 GetCompletionFlags(void);

struct CompletionPicturesWork {
    /* 00 */ s32 pad_00[4];
    /* 10 */ BOOL mRemoveRequested;
    /* 14 */ s32 pad_14[3];
    /* 20 */ s32 mState;
    /* 24 */ s32 pad_24[2];
    /* 2c */ struct Picture *mPictures[0x14];
};

extern s32 gOpeningOutcome;
extern s32 gOpeningState;
extern struct PictureFiles gOpeningFiles[6];
extern s32 gOpeningScrollY;
extern s32 gCompletionFlags;

void AdvanceCompletionPictures(void);

struct OpeningPicturesWork {
    /* 00 */ s32 pad_00[4];
    /* 10 */ BOOL mRemoveRequested;
    /* 14 */ s32 pad_14[2];
    /* 1c */ s32 mStateFrames;
    /* 20 */ s32 mState;
    /* 24 */ s32 pad_24[1];
    /* 28 */ s32 mBlendWeight;
    /* 2c */ struct Picture *mPictures[0x14];
};

void AdvanceOpeningPictures(void);

struct OpeningWork {
    /* 00 */ s32 pad_00[7];
    /* 1c */ s32 mStateFrames;
    /* 20 */ s32 mState;
};

extern void (*gOpeningNextScene)();

void AdvanceOpening(void);

void OpeningLoad(void);
void OpeningLoadBg(s32 backgroundIndex);
s32 OpeningInitDisplay(void);
void OpeningExit(void);
void OpeningUpdate(void);
void OpeningInit(void);
