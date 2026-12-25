#pragma once

#include "multiboot_communication.h"
#include "types.h"

struct MultiBootChildEvent;
struct MultiBootHeaderCopy;
struct CookingStep;
struct BackgroundFileNames;
struct SingleStepRecord;
struct SaveData;
struct RecipeRecord;
struct RecipeChange;
struct RecipeChangeOption;
struct BackgroundSource;
struct TextParams;
struct StepInfo;
struct Recipe;
struct MultiBootChildRecord;
struct CookingState;
struct StageProgress;

struct MultiBootHeaderCopy {
    /* 0 */ s32 pad_00[1];
    /* 4 */ u16 mUnk_04;
    /* 6 */ u16 mUnk_06;
    /* 8 */ u16 mUnk_08;
    /* a */ u16 mUnk_0a;
    /* c */ u16 mUnk_0c;
    /* e */ u8 pad_0e[0x2];
};

struct CookingStep {
    /* 0 */ s32 mStepId;
    /* 4 */ s32 mResult;
};

struct BackgroundSource {
    /* 0 */ s32 mBg;
    /* 4 */ char *mCharsName;
    /* 8 */ char *mPaletteName;
    /* c */ char *mScreenMapName;
};

struct BackgroundFileNames {
    /* 00 */ struct BackgroundSource mSource;
    /* 10 */ s32 mKeepFiles;
    /* 14 */ s32 mScreenBase;
    /* 18 */ s32 mCharBase;
};

struct RecipeRecord {
    /* 0 */ u8 mUnlockOrder;
    /* 1 */ s8 mBestScore;
};

struct SingleStepRecord {
    /* 0 */ u8 mUnlockOrder;
    /* 1 */ s8 mPlayed;
    /* 2 */ s8 mRecord;
};
struct SaveData {
    /* 000 */ u16 mCrc;
    /* 002 */ u8 mUnk_02[0x2];
    /* 004 */ s32 mMagic;
    /* 008 */ s32 pad_08[1];
    /* 00c */ struct RecipeRecord mRecipes[0x51];
    /* 0ae */ struct SingleStepRecord mSingleSteps[0x1e];
};

struct RecipeChangeOption {
    /* 0 */ u8 mRecipeId;
    /* 1 */ u8 mRecipeStepIndex;
    /* 2 */ u8 pad_02[0x2];
    /* 4 */ char *mNames[5];
};

struct RecipeChange {
    /* 0 */ u8 mCount;
    /* 1 */ u8 pad_01[0x3];
    /* 4 */ char *mUnk_04;
    /* 8 */ struct RecipeChangeOption mOptions[4];
};

struct TextParams {
    /* 00 */ s32 mPictureKind;
    /* 04 */ s16 mX;
    /* 06 */ s16 mY;
    /* 08 */ s16 mPriority;
    /* 0a */ s16 mRevealDelay;
    /* 0c */ s16 mCharWidth;
    /* 0e */ u8 pad_0e[0x2];
    /* 10 */ s32 mCentered;
    /* 14 */ s32 mBounces;
    /* 18 */ char *mString;
};

struct StepInfo {
    /* 00 */ s32 mUnk_00;
    /* 04 */ s32 mGameKind;
    /* 08 */ void (*mSceneFunc)();
    /* 0c */ s16 mUnk_0c;
    /* 0e */ u8 pad_0e[0x2];
    /* 10 */ char *mTitle;
    /* 14 */ char *mInstructions;
};

struct MultiBootChildRecord {
    /* 00 */ MBUserInfo mUser;
    /* 16 */ u8 mMacAddress[6];
    /* 1c */ u16 mAid;
};

struct StageProgress {
    /* 0 */ u8 mStageIndex;
    /* 1 */ u8 mStageCount;
    /* 2 */ u8 mPoints;
    /* 3 */ u8 pad_03[0x1];
    /* 4 */ u16 mOutcome;
};

// The cooking in progress: recipe, mode (1 recipe, 2 practice, 3 mix, 4 single step), step list and results.
struct CookingState {
    /* 000 */ s32 mRecipeId;
    /* 004 */ s32 mMixRecipeId;
    /* 008 */ s32 mBaseRecipeId;
    /* 00c */ u8 mMixScore;
    /* 00d */ u8 pad_0d[0x3];
    /* 010 */ s32 mStepId;
    /* 014 */ s16 mUnk_14;
    /* 016 */ s16 mCookMode;
    /* 018 */ s16 mStarted;
    /* 01a */ s16 mStepStatus;
    /* 01c */ s16 mUnk_1c;
    /* 01e */ u16 mRecipeChangeIndex;
    /* 020 */ s16 mRecipeStepIndex;
    /* 022 */ s16 mRecipeStepCount;
    /* 024 */ struct Recipe *mRecipe;
    /* 028 */ struct StepInfo *mStepInfo;
    /* 02c */ struct RecipeChange *mRecipeChange;
    /* 030 */ struct StageProgress mStage;
    /* 036 */ u16 mGoalWithoutRecord;
    /* 038 */ s16 mStepIndex;
    /* 03a */ s16 mStepCount;
    /* 03c */ struct CookingStep mSteps[0x28];
    /* 17c */ void (*mExitCallback)();
};

extern s32 gMixSkippedGameKinds[];
extern struct MultiBootChildRecord gMultiBootChildren[];
extern s32 gErrorMessageIndex;
extern s32 gNewRecipeId;

void MultiBootParentStateCallback(s32 aid, s32 code, struct MultiBootChildEvent *event);
s32 GetMultiBootChildState(s32 aid);
void AcceptMultiBootChildRequest(s32 aid);
void NopErrorScreenUpdate(void);
void SetupSaveWriteErrorScreen(void);
void SetupSaveReadErrorScreen(void);
void NopErrorScreenExit(void);
void LoadErrorScreen(void);
void NopErrorScreenLoad(void);
void LoadErrorMessageBg(void);
s32 InitErrorScreenDisplay(void);
void SetNewRecipeId(s32 a0);
s32 GetNewRecipeId(void);
void ResetSaveData(void);
BOOL IsStepKeptInMix(s32 position, s32 stepId);
void UnlockSingleSteps(void);
void UnlockRecipes(void);
s32 ComputeRecipeScore(void);
s32 RecordRecipeScore(s32 score);
BOOL SetRecipeBgFileNumber(struct BackgroundFileNames *background);
s32 GetSingleStepIndexByOrder(s32 order);
s32 GetSingleStepCount(void);
s32 GetUnlockedSingleStepCount(void);
s32 GetRecipeIdByOrder(s32 order);
