#pragma once

#include "types.h"
#include "wireless/wireless_link_level_and_static_init.h"

void *FreeMultiBootFileBuffer(void);

u16 GetMultiBootChildMask(u32 index);

struct OwnerNickName;
struct MultiBootChildEvent;
struct MultiBootParentHeader;

struct MultiBootChildEvent {
    /* 0 */ u16 mErrorCode;
    /* 2 */ u8 pad_02[0x8];
    /* a */ u8 mMacAddress[6];
};

struct MultiBootParentHeader {
    /* 0 */ u8 pad_00[0x2];
    /* 2 */ u16 mMask;
    /* 4 */ u16 mRequestedMask;
    /* 6 */ u16 mDownloadPendingMask;
    /* 8 */ u16 mDownloadStartedMask;
    /* a */ u16 mSendCompleteMask;
    /* c */ u16 mBootedMask;
};

extern const u8 gZeroBytes[];
extern s32 gMultiBootAutoDownload;
extern struct MultiBootParentHeader gMultiBootHeader;
extern u8 gMultiBootWork[0xb100];

// Answers to a multiboot child (MB_CommResponseRequest).
#define MULTIBOOT_RESPONSE_SEND 2
#define MULTIBOOT_RESPONSE_BOOT 3
#define MULTIBOOT_RESPONSE_ACCEPT 1
#define MULTIBOOT_RESPONSE_REFUSE 0

// What GetMultiBootChildState returns.
#define MULTIBOOT_CHILD_NONE 0
#define MULTIBOOT_CHILD_CONNECTED 1
#define MULTIBOOT_CHILD_REQUESTED 2
#define MULTIBOOT_CHILD_DOWNLOAD_PENDING 3
#define MULTIBOOT_CHILD_DOWNLOADING 4
#define MULTIBOOT_CHILD_SENT 5
#define MULTIBOOT_CHILD_BOOTED 6
void StopDownloadWireless(void);
void BootMultiBootChild(s32 aid, s32 dropOthers);
void StartMultiBootDownloads(void);
void StartMultiBootChildDownload(s32 aid);
s32 StartDownloadWireless(s32 autoDownload);
void RefuseMultiBootChild(s32 aid);
s32 GetLowestSetBit(s32 mask);
BOOL RegisterMultiBootFile(u8 *registry);
s32 InitMultiBootParentComm(struct OwnerNickName *nickName, s32 nameLength, s32 favoriteColor);

#include "multiboot_communication.h"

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
    /* 4 */ u16 mRequestedMask;
    /* 6 */ u16 mDownloadPendingMask;
    /* 8 */ u16 mDownloadStartedMask;
    /* a */ u16 mSendCompleteMask;
    /* c */ u16 mBootedMask;
    /* e */ u8 pad_0e[0x2];
};

// How well a step went; the recipe score counts up from the worst.
#define STEP_RESULT_GOOD 0
#define STEP_RESULT_FAIR 1
#define STEP_RESULT_POOR 2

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

struct MultiBootChildRecord {
    /* 00 */ MBUserInfo mUser;
    /* 16 */ u8 mMacAddress[6];
    /* 1c */ u16 mAid;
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

extern s32 gMixSkippedGameKinds[];
extern struct MultiBootChildRecord gMultiBootChildren[];
extern s32 gErrorMessageIndex;
extern s32 gNewRecipeId;

void MultiBootParentStateCallback(s32 aid, s32 code, struct MultiBootChildEvent *event);
s32 GetMultiBootChildState(s32 aid);
void AcceptMultiBootChildRequest(s32 aid);
