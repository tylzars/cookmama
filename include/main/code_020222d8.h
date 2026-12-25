#pragma once

#include "types.h"
#include "main/code_020194b8.h"

struct PauseWork;
struct PauseWaitWork;
struct RecipeChangeView;
struct PictureFileNames;
struct Unk0202274c;
struct Unk020227c4X;
struct Unk020227c4Y;
struct RecipeMarkerWork;
struct PictureFiles;
struct Unk0210bc6c;

struct PauseWork {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[6];
    /* 1c */ s32 mStateFrames;
    /* 20 */ s32 mState;
    /* 24 */ s32 mFirstWeight;
    /* 28 */ s32 mSecondWeight;
    /* 2c */ s32 mSavedClockState;
    /* 30 */ struct Unk0210bc6c *mPausePicture;
};

struct PauseWaitWork {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[7];
    /* 20 */ s32 mState;
    /* 24 */ s32 pad_24[2];
    /* 2c */ s32 mSavedClockState;
};

struct RecipeChangeView {
    /* 0 */ u8 mCount;
    /* 1 */ u8 pad_01[0x7];
    /* 8 */ u8 mRecipeId;
    /* 9 */ u8 pad_09[0xf];
};

struct Unk020227c4Y {
    /* 0 */ u8 mUnk_00;
    /* 1 */ s8 mUnk_01;
};

struct Unk020227c4X {
    /* 0 */ s32 pad_00[3];
    /* c */ struct Unk020227c4Y mUnk_0c[1];
};

struct RecipeMarkerWork {
    /* 00 */ s32 pad_00[4];
    /* 10 */ s32 mRemoveRequested;
    /* 14 */ s32 pad_14[2];
    /* 1c */ s32 mStateFrames;
    /* 20 */ s32 mState;
    /* 24 */ s32 mRecipeId;
    /* 28 */ s16 mX;
    /* 2a */ s16 mY;
    /* 2c */ s32 pad_2c[1];
    /* 30 */ struct Unk0210bc6c *mPicture;
    /* 34 */ struct Unk0210bc6c *mTrailPicture;
    /* 38 */ struct Unk0210bc6c *mTailPicture;
};

extern s32 gRecipeSelectState;
extern s32 gSelectedRecipe;
extern struct PictureFiles gRecipeSelectFiles[6];

void AdvancePause(void);
void AdvancePauseWait(void);
s32 GetRecipeChangeStatus(s32 recipeId);
BOOL SetPictureFileNumberOfRecipe(struct PictureFileNames *fileNames, s32 recipeId);
void SetBgFileNumberOfRecipe(struct Unk0202274c *fileNames, s32 recipeId);
s32 GetScoreRank(s32 useCurrent, s32 recipeId);
void AdvanceRecipeMarker(void);
