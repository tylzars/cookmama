#pragma once

#include "types.h"
#include "wireless/multiboot.h"
#include "cooking/recipes_and_cooking_progress.h"
#include "menu/error_screen.h"
#include "menu/step_select.h"
#include "menu/result.h"
#include "menu/title_menu_and_step_intro.h"

struct PictureFileNames;
struct PictureFiles;
struct Picture;

struct PauseWork {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[6];
    /* 1c */ s32 mStateFrames;
    /* 20 */ s32 mState;
    /* 24 */ s32 mFirstWeight;
    /* 28 */ s32 mSecondWeight;
    /* 2c */ s32 mSavedClockState;
    /* 30 */ struct Picture *mPausePicture;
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

struct RecipeMarkerWork {
    /* 00 */ s32 pad_00[4];
    /* 10 */ BOOL mRemoveRequested;
    /* 14 */ s32 pad_14[2];
    /* 1c */ s32 mStateFrames;
    /* 20 */ s32 mState;
    /* 24 */ s32 mRecipeId;
    /* 28 */ s16 mX;
    /* 2a */ s16 mY;
    /* 2c */ s32 pad_2c[1];
    /* 30 */ struct Picture *mPicture;
    /* 34 */ struct Picture *mTrailPicture;
    /* 38 */ struct Picture *mTailPicture;
};

extern s32 gRecipeSelectState;
extern s32 gSelectedRecipe;
extern struct PictureFiles gRecipeSelectFiles[13];

void AdvancePause(void);
void AdvancePauseWait(void);
s32 GetRecipeChangeStatus(s32 recipeId);
BOOL SetPictureFileNumberOfRecipe(struct PictureFileNames *fileNames, s32 recipeId);
void SetBgFileNumberOfRecipe(struct BackgroundFileNames *fileNames, s32 recipeId);
s32 GetScoreRank(s32 useCurrent, s32 recipeId);
void AdvanceRecipeMarker(void);

struct NewRecipeWork {
    /* 00 */ s32 pad_00[4];
    /* 10 */ BOOL mRemoveRequested;
    /* 14 */ s32 pad_14[2];
    /* 1c */ s32 mStateFrames;
    /* 20 */ s32 mState;
    /* 24 */ s32 pad_24[1];
    /* 28 */ struct Picture *mFramePicture;
    /* 2c */ struct Picture *mRecipePicture;
};

extern s32 gRecipePage;
extern s32 gRecipePageCount;
extern s32 gRecipeCount;
extern s16 gRecipeTable[];

// every unlocked recipe
#define RECIPE_TABLE_ALL 0
// recipes of mix group 1, listed when a mix starts
#define RECIPE_TABLE_MIX_BASE 1
// recipes of mix group 2, mixed with the first one
#define RECIPE_TABLE_MIX_WITH 2
void AdvanceNewRecipePopup(void);
void BuildRecipeTable(s32 filter);

struct MenuButtonWork {
    /* 00 */ s32 pad_00[7];
    /* 1c */ s32 mStateFrames;
    /* 20 */ s32 mState;
    /* 24 */ s32 mKind;
    /* 28 */ s32 mDelayFrameCount;
    /* 2c */ s32 pad_2c[5];
    /* 40 */ void (*mNextSceneFunc)();
    /* 44 */ struct Picture *mPicture;
};

extern void (*gRecipeSelectNextScene)();
extern s32 gFirstMixRecipe;
extern s32 gNewRecipeShowing;
extern s32 gRecipePageTurning;
extern s32 gRecipeCloseRequested;
extern s32 gConfirmingMix;

// The list screen's state, shared by its tasks.
#define RECIPE_SCREEN_LIST 0
#define RECIPE_SCREEN_OPENING 1
#define RECIPE_SCREEN_RECIPE 2
#define RECIPE_SCREEN_CLOSING 3
#define RECIPE_SCREEN_SWITCHING 4
#define RECIPE_SCREEN_REOPENING 5
#define RECIPE_SCREEN_LEAVING 6

// Which button a button task is.
#define RECIPE_BUTTON_NO 0
#define RECIPE_BUTTON_PRACTICE 1
#define RECIPE_BUTTON_YES 2
#define RECIPE_BUTTON_BACK 3

void AdvanceRecipeButton(void);

void PrintRecipePrompt(void);
void PrintNewRecipeText(void);
void PrintMixName(void);

struct PromptWork {
    /* 00 */ s32 pad_00[4];
    /* 10 */ BOOL mRemoveRequested;
    /* 14 */ s32 pad_14[2];
    /* 1c */ s32 mStateFrames;
    /* 20 */ s32 mState;
    /* 24 */ s32 mPrevSelected;
    /* 28 */ s32 mPrevFirstMix;
    /* 2c */ s32 mPrevScreenState;
    /* 30 */ s32 pad_30[8];
    /* 50 */ struct Picture *mPicture;
};

struct RecipeIconWork {
    /* 00 */ s32 pad_00[4];
    /* 10 */ BOOL mRemoveRequested;
    /* 14 */ s32 pad_14[2];
    /* 1c */ s32 mStateFrames;
    /* 20 */ s32 mState;
    /* 24 */ s32 mSlot;
    /* 28 */ s32 mRecipeId;
    /* 2c */ s32 mShrinking;
    /* 30 */ s32 mScaleAxis;
    /* 34 */ s32 mScaleTurnCount;
    /* 38 */ s32 mUnk_38;
    /* 3c */ s32 mSwayBackward;
    /* 40 */ s32 mSwayAxis;
    /* 44 */ s32 mSwayTurnCount;
    /* 48 */ s32 mSwayFrames;
    /* 4c */ s16 mHomeX;
    /* 4e */ s16 mHomeY;
    /* 50 */ struct Picture *mPicture;
    /* 54 */ struct Picture *mRankPicture;
    /* 58 */ u8 mUnk_58[0x4];
    /* 5c */ u8 mUnk_5c[0x4];
};

void AdvanceRecipePrompt(void);
void SetupRecipeIconWobble(struct RecipeIconWork *work);
void PlaceRecipeIcon(struct RecipeIconWork *work);

struct RecipeMarkerWorkView {
    /* 00 */ s32 pad_00[9];
    /* 24 */ s32 mRecipeId;
    /* 28 */ u16 mX;
    /* 2a */ u16 mY;
};

void AdvanceRecipeIcon(void);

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
    /* 2c */ struct Picture *mFoodPicture;
    /* 30 */ struct Picture *mTranslucentPicture;
};

extern struct PictureFiles gRecipeFoodFiles[2];

void AdvanceFillerIcons(void);
void AddRecipeIcons(s32 page);
void AdvanceMixPicture(void);

struct MixBannerWork {
    /* 00 */ s32 pad_00[4];
    /* 10 */ BOOL mRemoveRequested;
    /* 14 */ s32 pad_14[2];
    /* 1c */ s32 mStateFrames;
    /* 20 */ s32 mState;
    /* 24 */ s32 pad_24[1];
    /* 28 */ struct Picture *mPicture;
};

struct RecipeSelectWork {
    /* 00 */ s32 pad_00[7];
    /* 1c */ s32 mStateFrames;
    /* 20 */ s32 mState;
    /* 24 */ struct Picture *mValancePicture;
    /* 28 */ struct Picture *mOpenClosePicture;
    /* 2c */ struct Picture *mLeftOpenClosePicture;
    /* 30 */ struct Picture *mListFrontPicture;
    /* 34 */ struct Picture *mListBackPicture;
    /* 38 */ s32 pad_38[3];
    /* 44 */ struct Picture *mModePicture;
    /* 48 */ struct Picture *mEyePicture;
    /* 4c */ struct Picture *mKitchenPicture;
};

void AdvanceMixBanner(void);
void AdvanceRecipePageArrow(void);
void AddRecipePageArrows(void);
void RefreshRecipeListPictures(struct RecipeSelectWork *work);
void CreateRecipeSelectPictures(struct RecipeSelectWork *work);
void AdvanceRecipeSelect(void);

extern s32 gMixBackgroundShown;

void AdvanceRecipeSelectScroll(void);
void ReleaseRecipeFoodFiles(void);
void LoadRecipeFoodFiles(void);
void RecipeSelectLoad(void);
void LoadMixRecipeBg(void);
// What RecipeSelectLoadBg loads.
#define RECIPE_BG_ALL 0
#define RECIPE_BG_LIST 1
#define RECIPE_BG_MIX_CONFIRM 2

void RecipeSelectLoadBg(s32 layout);
void RecipeSelectInitDisplay(void);
void RecipeSelectExit(void);
void RecipeSelectUpdate(void);
void RecipeSelectInit(void);

// What GetRecipeChangeStatus finds among a recipe's change entries.
#define RECIPE_CHANGE_STATUS_NONE 0
#define RECIPE_CHANGE_STATUS_ALL_UNLOCKED 1
#define RECIPE_CHANGE_STATUS_HAS_LOCKED 2
