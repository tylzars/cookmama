#pragma once

#include "types.h"

struct Recipe;

// How well a step went; the recipe score counts up from the worst.
#define STEP_RESULT_GOOD 0
#define STEP_RESULT_FAIR 1
#define STEP_RESULT_POOR 2

struct CookingStep {
    /* 0 */ s32 mStepId;
    /* 4 */ s32 mResult;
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
    /* 002 */ u8 mCrcStart[0x2];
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

// StepInfo.mGameKind
#define GAME_KIND_DRAW_SAUCE 0xb
#define GAME_KIND_ARRANGE_PLATE 0x38
#define GAME_KIND_SANDWICH 0x43

struct StepInfo {
    /* 00 */ s32 mUnk_00;
    /* 04 */ s32 mGameKind;
    /* 08 */ void (*mSceneFunc)();
    /* 0c */ s16 mVariant;
    /* 0e */ u8 pad_0e[0x2];
    /* 10 */ char *mTitle;
    /* 14 */ char *mInstructions;
};

// How a single step's run of stages stands.
#define STAGE_OUTCOME_NEXT 0
#define STAGE_OUTCOME_OVER 1
#define STAGE_OUTCOME_CLEARED 2

struct StageProgress {
    /* 0 */ u8 mStageIndex;
    /* 1 */ u8 mStageCount;
    /* 2 */ u8 mPoints;
    /* 3 */ u8 pad_03[0x1];
    /* 4 */ u16 mOutcome;
};

#define COOK_MODE_RECIPE 1
#define COOK_MODE_PRACTICE 2
#define COOK_MODE_MIX 3
#define COOK_MODE_SINGLE_STEP 4

#define STEP_STATUS_IDLE 0
#define STEP_STATUS_PLAYING 1
#define STEP_STATUS_SCORED 2
#define STEP_STATUS_DONE 3

// The cooking in progress: recipe, mode, step list and results.
struct CookingState {
    /* 000 */ s32 mRecipeId;
    /* 004 */ s32 mMixRecipeId;
    /* 008 */ s32 mBaseRecipeId;
    /* 00c */ u8 mMixScore;
    /* 00d */ u8 pad_0d[0x3];
    /* 010 */ s32 mStepId;
    /* 014 */ s16 mStepVariant;
    /* 016 */ s16 mCookMode;
    /* 018 */ s16 mStarted;
    /* 01a */ s16 mStepStatus;
    /* 01c */ s16 mHoldIntro;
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
