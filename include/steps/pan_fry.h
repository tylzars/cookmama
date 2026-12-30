#pragma once

#include "cooking/cooking_state_and_save_data.h"
#include "types.h"
#include "steps/stew.h"
#include "cooking/recipes_and_cooking_progress.h"

struct Picture;
struct StageProgress;
struct PictureFiles;

#define PANFRY_FLAG_FINISHED 1
#define PANFRY_FLAG_THROWN 2
#define PANFRY_FLAG_HAS_FOOD 4
#define PANFRY_FLAG_RAISED 8
#define PANFRY_FLAG_GRABBED 0x10
#define PANFRY_FLAG_SHORT_TOSS 0x20
#define PANFRY_FLAG_MISTAKE 0x80
#define PANFRY_FLAG_TOSSING 0x100
#define PANFRY_FLAG_ADD_DUE 0x400
#define PANFRY_FLAG_HAS_FOOD_DROP 0x800
#define PANFRY_FLAG_ADD_TAPPED 0x1000
#define PANFRY_FLAG_HAS_PAN_DROP 0x2000
#define PANFRY_FLAG_HAS_ADDED 0x4000
#define PANFRY_FLAG_PRESSED 0x8000

// Values of the mKind of a pan fry note.
#define PANFRY_NOTE_HEAT_TWO 0
#define PANFRY_NOTE_HEAT_ONE 1
#define PANFRY_NOTE_HEAT_ZERO 2
#define PANFRY_NOTE_PRESS_FOOD 3
#define PANFRY_NOTE_TOSS 4
#define PANFRY_NOTE_ADD_ONTO_FOOD 5
#define PANFRY_NOTE_ADD_SPREAD 6
#define PANFRY_NOTE_ADD_ONTO_PAN 7
#define PANFRY_NOTE_ADD_FOOD 8
#define PANFRY_NOTE_ADD_SPREAD_MISS_SETS_CELL 9
#define PANFRY_NOTE_ADD_FADES 10
#define PANFRY_NOTE_ADD_SPREAD_FOOD 11

struct PanFryDropWork {
    /* 00 */ s32 pad_00[4];
    /* 10 */ BOOL mRemoveRequested;
    /* 14 */ s32 pad_14[4];
    /* 24 */ s32 *mFlags;
    /* 28 */ s16 mLandedFrames;
};

struct PanFryPictureSet {
    /* 000 */ struct Picture *mFoodPicture;
    /* 004 */ struct Picture *mFoodFrontPicture;
    /* 008 */ struct Picture *mPanBottomPicture;
    /* 00c */ struct Picture *mFoodUnderPicture;
    /* 010 */ struct Picture *mJudgePicture;
    /* 014 */ struct Picture *mTargetPicture;
    /* 018 */ struct Picture *mNoteIcons[20];
    /* 068 */ struct Picture *mNoteBars[20];
    /* 0b8 */ struct Picture *mGaugePicture;
    /* 0bc */ struct Picture *mGaugeFramePicture;
    /* 0c0 */ struct Picture *mUnk_c0[6];
    /* 0d8 */ struct Picture *mPanPicture;
    /* 0dc */ struct Picture *mHeatLowerLeft;
    /* 0e0 */ struct Picture *mHeatLowerRight;
    /* 0e4 */ struct Picture *mHeatOuterLeft;
    /* 0e8 */ struct Picture *mHeatOuterRight;
    /* 0ec */ struct Picture *mHeatUpperLeft;
    /* 0f0 */ struct Picture *mHeatUpperRight;
    /* 0f4 */ struct Picture *mHeatMiddleLeft;
    /* 0f8 */ struct Picture *mHeatMiddleRight;
    /* 0fc */ struct Picture *mTossGuidePicture;
    /* 100 */ struct Picture *mHeatTrackPicture;
    /* 104 */ struct Picture *mHeatKnobPicture;
    /* 108 */ u8 pad_108[0x4];
    /* 10c */ struct Picture *mFoodDropPicture;
    /* 110 */ u8 pad_110[0x4];
    /* 114 */ struct Picture *mPanDropPicture;
    /* 118 */ struct Picture *mAddedPicture;
    /* 11c */ struct Picture *mWrongHeatPicture;
};

struct PanFryTossWork {
    /* 00 */ s32 pad_00[4];
    /* 10 */ BOOL mRemoveRequested;
    /* 14 */ s32 pad_14[4];
    /* 24 */ s32 *mFlags;
    /* 28 */ s16 mTossFrames;
    /* 2a */ s16 mTossCount;
};

struct PanFryWork {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[3];
    /* 10 */ BOOL mRemoveRequested;
    /* 14 */ s32 pad_14[4];
    /* 24 */ s32 mFlags;
    /* 28 */ s16 mNoteFrames;
    /* 2a */ s16 mCookFrames;
    /* 2c */ s16 mPressTimer;
    /* 2e */ s16 mHeatLevel;
    /* 30 */ s16 mTargetHeatLevel;
    /* 32 */ s16 mSpawnedCount;
    /* 34 */ s16 mNoteCount;
    /* 36 */ s16 mFirstNoteIndex;
    /* 38 */ s16 mTossCount;
    /* 3a */ s16 mCookStage;
    /* 3c */ s16 mSpeed;
    /* 3e */ s16 mButtonCount;
    /* 40 */ s16 mIngredientIndex;
    /* 42 */ s16 mButtonIds[3];
};

struct PanFryRecipe {
    /* 0 */ s32 mStartsWithFood;
    /* 4 */ s16 mNoteCount;
    /* 6 */ s16 mCookStageMax;
    /* 8 */ s16 mSp10Number;
    /* a */ s16 mSp00Number;
    /* c */ s16 mIc01Number;
    /* e */ u8 pad_0e[0x2];
    /* 10 */ char *mUnk_10;
    /* 14 */ char *mUnk_14;
    /* 18 */ u8 pad_18[0xc];
};

struct PanFryNote {
    /* 0 */ s16 mKind;
    /* 2 */ u8 pad_02[0x2];
    /* 4 */ u16 mLength;
};

struct PanFryNoteList {
    /* 0 */ struct PanFryNote mNotes[20];
};

extern struct StageProgress *gPanFryStage;
extern s32 gPanFryTossTopY;
extern s32 gPanFryTossGrabY;
extern s16 gPanFryNoteDelays[];
extern s16 gPanFryNoteCells[];
extern u8 *gPanFryIngredientNames[5][12][5];
extern struct PanFryRecipe *gPanFryRecipe;
extern struct PanFryNoteList *gPanFryNoteList;
extern s16 gPanFryNoteStates[];
extern struct PictureFiles gPanFryFiles[7];
extern s32 gPanFryRecipeIndex;
extern struct PanFryPictureSet gPanFryPictures;
extern struct PanFryRecipe gPanFryRecipes[];
extern struct PanFryNoteList gPanFryNotes[];

void AdvancePanFryDropOnPan(void);
void AdvancePanFrySpread(void);
void AdvancePanFryAddFood(void);
void AdvancePanFryDropOnFood(void);
void AdvancePanFryFadeDrop(void);
void AdvancePanFrySpreadFood(void);
BOOL IsPanFryAddNote(s32 kind);
void PanFryWaitEnd(void);
void PanFryThrowPan(void);
void AdvancePanFryToss(void);
void PanFryCheckToss(void);
void PanFryPlay(void);
void PanFryCreatePictures(void);
void PanFryCreateNotePictures(void);
void PanFryWaitStart(void);
void PanFryStart(void);
void PanFryRelease(void);
void PanFryLoad(void);
s32 PanFryLoadScreen(void);
void PanFryExit(void);
void PanFryInit(void);
