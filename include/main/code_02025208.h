#pragma once

#include "types.h"
#include "main/code_020194b8.h"

struct MixBannerWork;
struct Unk020257d8Z;
struct RecipeSelectWork;
struct Picture;

struct MixBannerWork {
    /* 00 */ s32 pad_00[4];
    /* 10 */ BOOL mRemoveRequested;
    /* 14 */ s32 pad_14[2];
    /* 1c */ s32 mStateFrames;
    /* 20 */ s32 mState;
    /* 24 */ s32 pad_24[1];
    /* 28 */ struct Picture *mPicture;
};

struct Unk020257d8Z {
    /* 00 */ s32 pad_00[9];
    /* 24 */ struct Picture *mUnk_24[1];
};

struct RecipeSelectWork {
    /* 00 */ s32 pad_00[7];
    /* 1c */ s32 mStateFrames;
    /* 20 */ s32 mState;
    /* 24 */ struct Picture *mUnk_24;
    /* 28 */ struct Picture *mUnk_28;
    /* 2c */ struct Picture *mUnk_2c;
    /* 30 */ struct Picture *mUnk_30;
    /* 34 */ struct Picture *mUnk_34;
    /* 38 */ s32 pad_38[3];
    /* 44 */ struct Picture *mUnk_44;
    /* 48 */ struct Picture *mUnk_48;
    /* 4c */ struct Picture *mUnk_4c;
};

extern struct PictureFiles gRecipeSelectCookObjFiles;

void AdvanceMixBanner(void);
void AdvanceRecipePageArrow(void);
void AddRecipePageArrows(void);
void RefreshRecipeListPictures(struct Unk020257d8Z *work);
void CreateRecipeSelectPictures(struct RecipeSelectWork *work);
void AdvanceRecipeSelect(void);
