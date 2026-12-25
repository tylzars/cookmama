#pragma once

#include "types.h"
#include "main/code_020194b8.h"

struct FillerIconWork;
struct MixPictureWork;
struct PictureFiles;
struct Picture;

struct FillerIconWork {
    /* 00 */ s32 pad_00[4];
    /* 10 */ BOOL mRemoveRequested;
    /* 14 */ s32 pad_14[3];
    /* 20 */ s32 mState;
    /* 24 */ s32 mSlot;
    /* 28 */ s32 pad_28[10];
    /* 50 */ struct Picture *mPictures[4];
};

struct MixPictureWork {
    /* 00 */ s32 pad_00[4];
    /* 10 */ BOOL mRemoveRequested;
    /* 14 */ s32 pad_14[2];
    /* 1c */ s32 mStateFrames;
    /* 20 */ s32 mState;
    /* 24 */ s32 pad_24[1];
    /* 28 */ struct Picture *mRecipePicture;
    /* 2c */ struct Picture *mUnk_2c;
    /* 30 */ struct Picture *mUnk_30;
};

extern struct PictureFiles gRecipeFoodFiles[2];
extern struct PictureFiles gRecipeSteamFiles;
extern struct PictureFiles gFillerIconFiles;

void AdvanceFillerIcons(void);
void AddRecipeIcons(s32 page);
void AdvanceMixPicture(void);
