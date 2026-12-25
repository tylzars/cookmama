#pragma once

#include "types.h"
#include "animation_data_unpack.h"
#include "cell_data_unpack.h"
#include "code_020730bc.h"
#include "code_02076fc8.h"
#include "main/code_020187d8.h"

struct Unk02008cf8B;
struct SingleStep;
struct VramBlock;
struct Unk020780bc;
struct Unk0207a9cc;
struct PaletteProxy;
struct CharsData;
struct ImageProxy;
struct Unk0209ff90;
struct RecipeTexts;
struct RecipeText;
struct Unk020a2940;
struct Unk020a4060;
struct StepInfo;
struct Recipe;
struct PauseTextSlots;
struct CookingState;
struct PictureFiles;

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

struct Unk020780bc {
    /* 0 */ s32 mUnk_00;
    /* 4 */ s32 mUnk_04;
    /* 8 */ s32 mUnk_08;
    /* c */ void *mUnk_0c;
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
    /* 0c */ s32 mSizeS;
    /* 10 */ s32 mSizeT;
    /* 14 */ s32 mTexFormat;
    /* 18 */ s32 mExtendedPltt;
    /* 1c */ s32 mColor0Transparent;
    /* 20 */ s32 mMapping;
};

struct Unk0209ff90 {
    /* 0 */ char *mUnk_00[5];
};

struct RecipeText {
    /* 0 */ char *mName;
    /* 4 */ char *mUnk_04;
    /* 8 */ char *mUnk_08;
};

struct RecipeTexts {
    /* 0 */ struct RecipeText mLanguages[5];
};

struct Unk020a2940 {
    /* 0 */ char *mUnk_00[5];
};

struct Unk020a4060 {
    /* 0 */ char *mUnk_00[5];
};

// A recipe. mStepIds ends with 0; an id above 0x129 is a recipe change entry (id - 0x129).
struct Recipe {
    /* 00 */ char *mNumber;
    /* 04 */ char *mName;
    /* 08 */ char *mUnk_08;
    /* 0c */ char *mUnk_0c;
    /* 10 */ s8 mUnlockRecipeId;
    /* 11 */ s8 mMixGroup;
    /* 12 */ s8 mUnk_12;
    /* 13 */ s8 mUnk_13;
    /* 14 */ s8 mUnk_14;
    /* 15 */ u8 pad_15[0x3];
    /* 18 */ s32 mStepIds[20];
};

struct PauseTextSlots {
    /* 0 */ s32 mHeadingSlot;
    /* 4 */ s32 mInstructionSlot;
};

struct PictureFiles {
    /* 00 */ NNSFndList *mPaletteFile;
    /* 04 */ NNSFndList *mCharsFile;
    /* 08 */ s32 mScreenMapFile;
    /* 0c */ NNSG2dBinaryFileHeader *mCellsFile;
    /* 10 */ NNSG2dBinaryFileHeader *mCellAnimsFile;
    /* 14 */ struct Unk0207a9cc *mScreenMap;
    /* 18 */ struct Unk020780bc *mPalette;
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
extern struct Unk0209ff90 gSingleStepTexts[28];
extern struct Unk0209ff90 gSingleStepTitles[28];
extern struct RecipeChange gRecipeChanges[23];
extern char *gMixNames[1][100][7];
extern struct RecipeTexts gRecipeTexts[82];
extern struct Unk020a2940 gStepTitles[296];
extern struct Unk020a4060 gStepInstructions[296];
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
