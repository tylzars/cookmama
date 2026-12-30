#pragma once

#include "types.h"
#include "system/touch.h"
#include "steps/cut.h"
#include "system/random_font_files_and_number_text.h"
#include "graphics/vram_pool.h"
#include "cooking/recipes_and_cooking_progress.h"
#include "menu/step_select.h"
#include "menu/result.h"

#define SAUTE_INGREDIENT_NONE 0
#define SAUTE_INGREDIENT_COOKING 1
#define SAUTE_INGREDIENT_TOUCHED 2

struct PictureFiles;
struct Picture;

// Values of SauteWork.mAddStep.
#define SAUTE_ADD_NONE 0
#define SAUTE_ADD_NEW 1
#define SAUTE_ADD_SOUNDED 2

struct SauteRecipe {
    /* 0 */ u16 mPanKind;
    /* 2 */ u16 mVariant;
    /* 4 */ u16 mFileNumber;
    /* 6 */ s16 mIngredients[4];
    /* e */ u16 mCookTimeIndices[5];
    /* 18 */ char *mUnk_18[4];
};

struct SauteWork {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[3];
    /* 10 */ BOOL mRemoveRequested;
    /* 14 */ s32 pad_14[2];
    // 0: the pan, 1: the finish picture, 2 to 5: the cook marks of the ingredients
    /* 1c */ struct Picture *mPictures[6];
    /* 34 */ s32 pad_34[2];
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

struct SautePuffBurstWork {
    /* 00 */ s32 pad_00[4];
    /* 10 */ BOOL mRemoveRequested;
    /* 14 */ s32 pad_14[4];
    /* 24 */ s32 mStep;
    /* 28 */ s32 mStepFrames;
};

extern s32 gSauteRecipeIndex;
extern char *gSauteSeasoningNames[][24][4];
extern void (*gSauteNextScene)();
extern s32 gSauteSeasoningCount;
extern s32 gSauteIngredientCount;
extern struct PictureFiles gSauteFiles[6];
extern struct SauteRecipe gSauteRecipes[];
extern s32 gSauteCookFrameCounts[];
extern struct SauteRecipe *gSauteRecipe;

void SautePieceAppear(void);
void SautePieceCook(void);
void SautePieceRest(void);
void SauteEmitPuff(void);
void SautePuffInit(void);
void SautePuffUpdate(void);
void SautePuffBurst(void);
void SautePieceInit(void);
void SauteShowCookMark(s32 index, s32 cookLevel);
void SauteWaitEnd(void);
void SautePlay(void);
void SauteWaitStart(void);
void SauteCreatePictures(void);
void SauteStart(void);
void SauteRelease(void);
void SauteLoad(void);
s32 SauteLoadScreen(void);
void SauteExit(void);
void SauteUpdate(void);
void SauteInit(void);
