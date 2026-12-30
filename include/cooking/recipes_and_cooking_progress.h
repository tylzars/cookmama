#pragma once

#include "multiboot_communication.h"
#include "types.h"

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

s32 GetRecipeIdByOrder(s32 order);
s32 GetUnlockedSingleStepCount(void);
s32 GetSingleStepCount(void);
s32 GetSingleStepIndexByOrder(s32 order);
BOOL SetRecipeBgFileNumber(struct BackgroundFileNames *background);
s32 RecordRecipeScore(s32 score);
s32 ComputeRecipeScore(void);
void UnlockRecipes(void);
void UnlockSingleSteps(void);
BOOL IsStepKeptInMix(s32 position, s32 stepId);
void ResetSaveData(void);
s32 GetNewRecipeId(void);
void SetNewRecipeId(s32 recipeId);

#include "animation_sequence_lookup.h"
#include "cell_data_lookup.h"
#include "sound_system_init_and_update.h"
#include "screen_and_palette_unpack.h"
#include "cooking/cooking_state_and_save_data.h"
#include "menu/error_screen.h"
#include "background_setup_and_oam_quads.h"
struct ImageProxy;
struct CharsData;
struct PaletteProxy;

extern s32 gMixSkippedGameKinds[];
extern s32 gNewRecipeId;

struct SingleStep;
struct VramBlock;
struct ScreenData;
struct LanguageStrings;
struct RecipeTexts;
struct RecipeText;
struct StepInfo;
struct Recipe;
struct PauseTextSlots;
struct CookingState;
struct PictureFiles;

// SingleStep.mRecordKind: what the record counts, the stages cleared or the points made in the time limit.
#define RECORD_KIND_STAGES 0
#define RECORD_KIND_POINTS 1
#define RECORD_KIND_END -1
struct SingleStep {
    /* 0 */ s32 mRecordKind;
    /* 4 */ s32 mStepId;
    /* 8 */ s32 mPointGoal;
    /* c */ char *mText;
};

struct VramBlock {
    /* 00 */ struct VramBlock *mPrev;
    /* 04 */ struct VramBlock *mNext;
    /* 08 */ s32 mOffset;
    /* 0c */ s32 mSize;
    /* 10 */ s32 mUsed;
};

struct LanguageStrings {
    /* 0 */ char *mLanguages[5];
};

struct RecipeText {
    /* 0 */ char *mName;
    /* 4 */ char *mNameQuestion;
    /* 8 */ char *mAltName;
};

struct RecipeTexts {
    /* 0 */ struct RecipeText mLanguages[5];
};

// Recipe change entries of Recipe.mStepIds: the change index is the step id minus this.
#define RECIPE_CHANGE_ID_BASE 0x129

// Recipe.mMixGroup: which pick of a mixed dish the recipe can be.
#define MIX_GROUP_NONE 0
#define MIX_GROUP_BASE 1
#define MIX_GROUP_WITH 2

// A recipe. mStepIds ends with 0.
struct Recipe {
    /* 00 */ char *mNumber;
    /* 04 */ char *mName;
    /* 08 */ char *mNameQuestion;
    /* 0c */ char *mAltName;
    /* 10 */ s8 mUnlockRecipeId;
    /* 11 */ s8 mMixGroup;
    /* 12 */ s8 mUnk_12;
    /* 13 */ s8 mUnk_13;
    /* 14 */ s8 mSteamAreaIndex;
    /* 15 */ u8 pad_15[0x3];
    /* 18 */ s32 mStepIds[20];
};

struct PauseTextSlots {
    /* 0 */ s32 mHeadingSlot;
    /* 4 */ s32 mInstructionSlot;
};

struct PaletteProxy {
    /* 0 */ s32 mFormat;
    /* 4 */ s32 mExtendedPltt;
    /* 8 */ s32 mAddresses[1];
};

struct CharsData {
    /* 00 */ u16 mHeight;
    /* 02 */ u16 mWidth;
    /* 04 */ s32 mTexFormat;
    /* 08 */ s32 mMapping;
    /* 0c */ u32 mCharFormatBits;
    /* 10 */ s32 mSize;
    /* 14 */ void *mData;
};

struct ImageProxy {
    /* 00 */ s32 mAddresses[3];
    /* 0c */ struct TexImageInfo mTexInfo;
};

struct PictureFiles {
    /* 00 */ NNSFndList *mPaletteFile;
    /* 04 */ NNSFndList *mCharsFile;
    /* 08 */ s32 mScreenMapFile;
    /* 0c */ NNSG2dBinaryFileHeader *mCellsFile;
    /* 10 */ NNSG2dBinaryFileHeader *mCellAnimsFile;
    /* 14 */ struct ScreenData *mScreenMap;
    /* 18 */ NNSG2dPaletteData *mPalette;
    /* 1c */ struct CharsData *mChars;
    /* 20 */ NNSG2dCellDataBank *mCells;
    /* 24 */ AnimBank *mCellAnims;
    /* 28 */ struct ImageProxy mCharsVram;
    /* 4c */ struct PaletteProxy mPaletteVram;
    /* 58 */ u8 pad_58[0x8];
    /* 60 */ struct VramBlock *mCharsBlock;
    /* 64 */ struct VramBlock *mPaletteBlock;
};

extern s32 gMixRecipeIds[];
extern s32 gStarterRecipeIds[];
extern s32 gMixBaseRecipeIds[];
extern struct SingleStep gSingleSteps[29];
extern struct LanguageStrings gSingleStepTexts[28];
extern struct LanguageStrings gSingleStepTitles[28];
extern struct RecipeChange gRecipeChanges[23];
extern char *gMixNames[1][100][7];
extern struct RecipeTexts gRecipeTexts[82];
extern struct LanguageStrings gStepTitles[296];
extern struct LanguageStrings gStepInstructions[296];
extern struct StepInfo gStepInfos[297];
extern struct Recipe gRecipes[81];
extern void (*gCookingNextScene)();
extern s32 gStepTitleUnused;
extern struct PauseTextSlots gPauseTextSlots;
extern struct CookingState gCooking;

s32 GetUnlockedRecipeCount(void);
s32 GetSingleStepIndex(s32 stepId);
struct SingleStep *GetSingleStepByStepId(s32 stepId);
struct SingleStep *GetSingleStep(s32 index);
void *GetRecipeChange(s32 index);
struct StepInfo *GetStepInfo(s32 stepId);
s32 *GetStarterRecipeIds(s32 first);
char *GetMixName(s32 mixRecipeId, s32 baseRecipeId);
struct Recipe *GetRecipe(s32 recipeId);
struct CookingState *GetCooking(void);
s32 GetStepStatus(void);
void RecordStepResult(s32 result);
void HidePauseTexts(void);
void ShowPauseTexts(void);
s32 PrintStepTitle(void *files);
s32 RefreshCurrentStep(void);
void AdvanceCooking(void);
