#pragma once

#include "types.h"

struct MixBannerWork;
struct Unk020257d8Z;
struct RecipeSelectWork;
struct Unk0210bc6c;

struct MixBannerWork {
    /* 00 */ s32 pad_00[4];
    /* 10 */ s32 mRemoveRequested;
    /* 14 */ s32 pad_14[2];
    /* 1c */ s32 mStateFrames;
    /* 20 */ s32 mState;
    /* 24 */ s32 pad_24[1];
    /* 28 */ struct Unk0210bc6c *mPicture;
};

struct Unk020257d8Z {
    /* 00 */ s32 pad_00[9];
    /* 24 */ struct Unk0210bc6c *mUnk_24[1];
};

struct RecipeSelectWork {
    /* 00 */ s32 pad_00[7];
    /* 1c */ s32 mStateFrames;
    /* 20 */ s32 mState;
    /* 24 */ struct Unk0210bc6c *mUnk_24;
    /* 28 */ struct Unk0210bc6c *mUnk_28;
    /* 2c */ struct Unk0210bc6c *mUnk_2c;
    /* 30 */ struct Unk0210bc6c *mUnk_30;
    /* 34 */ struct Unk0210bc6c *mUnk_34;
    /* 38 */ s32 pad_38[3];
    /* 44 */ struct Unk0210bc6c *mUnk_44;
    /* 48 */ struct Unk0210bc6c *mUnk_48;
    /* 4c */ struct Unk0210bc6c *mUnk_4c;
};

extern u8 gRecipeSelectCookObjFiles[];

void AdvanceMixBanner(void);
void AdvanceRecipePageArrow(void);
void AddRecipePageArrows(void);
void RefreshRecipeListPictures(struct Unk020257d8Z *work);
void CreateRecipeSelectPictures(struct RecipeSelectWork *work);
void AdvanceRecipeSelect(void);
