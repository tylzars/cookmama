#pragma once

#include "types.h"
#include "main/code_020194b8.h"
#include "main/code_0206e6a4.h"

#define SAUTE_INGREDIENT_COOKING 1
#define SAUTE_INGREDIENT_TOUCHED 2

struct SautePuffBurstWork;
struct SautePuffWork;
struct SautePieceWork;
struct SauteWork;
struct CutParams;
struct SauteRecipe;
struct PictureFiles;
struct Picture;

struct SautePuffBurstWork {
    /* 00 */ s32 pad_00[4];
    /* 10 */ BOOL mRemoveRequested;
    /* 14 */ s32 pad_14[4];
    /* 24 */ s32 mStep;
    /* 28 */ s32 mStepFrames;
};

struct SautePuffWork {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[3];
    /* 10 */ BOOL mRemoveRequested;
    /* 14 */ s32 pad_14[2];
    /* 1c */ struct Picture *mPicture;
    /* 20 */ s16 mX;
    /* 22 */ s16 mY;
    /* 24 */ s32 mAnimIndex;
    /* 28 */ s32 mFadeFrames;
};

struct SautePieceWork {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[6];
    /* 1c */ struct Picture *mPicture;
    /* 20 */ struct Picture *mShadowPicture;
    /* 24 */ struct SauteWork *mSauteWork;
    /* 28 */ s32 mPieceIndex;
    /* 2c */ s32 mIngredientIndex;
    /* 30 */ s32 mIngredient;
    /* 34 */ s32 mStateFrames;
    /* 38 */ s32 mSpinDirection;
};

struct SauteWork {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[3];
    /* 10 */ BOOL mRemoveRequested;
    /* 14 */ s32 pad_14[2];
    /* 1c */ struct Picture *mPanPicture;
    /* 20 */ struct Picture *mFinishPicture;
    /* 24 */ s32 pad_24[6];
    /* 3c */ s32 mStateFrames;
    /* 40 */ s16 mDoneCount;
    /* 42 */ s16 mOverdoneCount;
    /* 44 */ s32 mCookFrames[4];
    /* 54 */ s8 mIngredientStates[4];
    /* 58 */ s16 mLastAddedHandle;
    /* 5a */ s16 mAddedCount;
    /* 5c */ s16 mAddStep;
    /* 5e */ u16 mTouchSpeedSquared;
    /* 60 */ u16 mTouching;
    /* 62 */ u16 mPrevTouchX;
    /* 64 */ u16 mPrevTouchY;
    /* 66 */ u16 mBobAngle;
    /* 68 */ u16 mBobAnglePerFrame;
    /* 6a */ u8 pad_6a[0x2];
    /* 6c */ s32 mPanMoveY;
};

struct SauteRecipe {
    /* 0 */ u16 mPanKind;
    /* 2 */ u16 mVariant;
    /* 4 */ u16 mFileNumber;
    /* 6 */ s16 mIngredients[4];
    /* e */ u16 mCookTimeIndices[5];
    /* 18 */ char *mUnk_18[4];
};

extern s32 gCutStageKinds[];
extern struct CutParams gCutStageParams[];
extern struct CutParams gCutKindParams[];
extern s32 gSauteCookFrameCounts[];
extern struct SauteRecipe *gSauteRecipe;
extern struct PictureFiles gSauteAKsp00Files;

void CutInit(void);
void SautePuffBurst(void);
void SautePuffUpdate(void);
void SautePuffInit(void);
void SauteEmitPuff(void);
void SautePieceRest(void);
void SautePieceCook(void);
void SautePieceAppear(void);
