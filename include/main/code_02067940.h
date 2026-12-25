#pragma once

#include "types.h"
#include "main/code_02018efc.h"

struct SauteTossAdd;
struct SauteTossAddWork;
struct SauteTossWork;
struct SauteTossRecipe;
struct PictureFiles;
struct Picture;

// mKind: 0 = no button, 2 = shows without falling, 3 = leaves a fading picture.
struct SauteTossAdd {
    /* 0 */ u16 mChangesFood;
    /* 2 */ u16 mKind;
};

struct SauteTossAddWork {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[3];
    /* 10 */ BOOL mRemoveRequested;
    /* 14 */ s32 pad_14[2];
    /* 1c */ struct Picture *mPicture;
    /* 20 */ struct SauteTossWork *mWork;
// mIndex: which condiment; the fade uses it as its step.
    /* 24 */ s32 mIndex;
    /* 28 */ s32 mStateFrames;
};

struct SauteTossWork {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[3];
    /* 10 */ BOOL mRemoveRequested;
    /* 14 */ s32 pad_14[2];
    /* 1c */ struct Picture *mPictures[10];
    /* 44 */ s32 mState;
    /* 48 */ s32 mPrevTouchY;
    /* 4c */ s32 mCookFrames;
    /* 50 */ s32 mFoodChanged;
    /* 54 */ s32 mStateFrames;
    /* 58 */ s32 mAddsRemaining;
};

struct SauteTossRecipe {
    /* 00 */ s16 mSp00Number;
    /* 02 */ s16 mSp10Number;
    /* 04 */ struct SauteTossAdd mAdds[2];
    /* 0c */ char *mUnk_0c;
    /* 10 */ char *mUnk_10;
};

extern char *gSauteTossAddNames[][12][2];
extern void (*gSauteTossNextScene)();
extern s32 gSauteTossRecipeIndex;
extern struct SauteTossRecipe *gSauteTossRecipe;
extern struct PictureFiles gSauteTossKsp00Files;
extern struct PictureFiles gSauteTossSp10Files[];

void AdvanceSauteTossAdd(void);
void SauteTossAddInit(void);
void SauteTossSpawnPuffs(s32 amount);
void SauteTossWaitEnd(void);
void SauteTossPlay(void);
void SauteTossWaitStart(void);
void SauteTossCreatePictures(void);
