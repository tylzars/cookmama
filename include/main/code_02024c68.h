#pragma once

#include "types.h"
#include "main/code_020194b8.h"

struct FillerIconWork;
struct MixPictureWork;
struct PictureFiles;
struct Unk0210bc6c;

struct FillerIconWork {
    /* 00 */ s32 pad_00[4];
    /* 10 */ s32 mRemoveRequested;
    /* 14 */ s32 pad_14[3];
    /* 20 */ s32 mState;
    /* 24 */ s32 mSlot;
    /* 28 */ s32 pad_28[10];
    /* 50 */ struct Unk0210bc6c *mPictures[4];
};

struct MixPictureWork {
    /* 00 */ s32 pad_00[4];
    /* 10 */ s32 mRemoveRequested;
    /* 14 */ s32 pad_14[2];
    /* 1c */ s32 mStateFrames;
    /* 20 */ s32 mState;
    /* 24 */ s32 pad_24[1];
    /* 28 */ struct Unk0210bc6c *mRecipePicture;
    /* 2c */ struct Unk0210bc6c *mUnk_2c;
    /* 30 */ struct Unk0210bc6c *mUnk_30;
};

extern struct PictureFiles gRecipeFoodFiles[2];
extern u8 gRecipeSteamFiles[];
extern u8 gFillerIconFiles[];

void AdvanceFillerIcons(void);
void AddRecipeIcons(s32 page);
void AdvanceMixPicture(void);
