#pragma once

#include "cooking/cooking_state_and_save_data.h"
#include "types.h"
#include "cooking/recipes_and_cooking_progress.h"
#include "menu/step_select.h"
#include "menu/result.h"

struct Picture;
struct StageProgress;
struct PictureFiles;

#define NOTE_HIT 1
#define NOTE_MISSED 0x80
#define STEW_FLAG_SWIPED 2
#define STEW_FLAG_STARTED 8
#define STEW_FLAG_STIR_HELD 0x20
#define STEW_FLAG_MISTAKE 0x80
#define STEW_FLAG_STIRRING 0x100
#define STEW_FLAG_BLOWN 0x200
#define STEW_FLAG_SOUP_CHANGED 0x800
#define STEW_FLAG_ADD_TAPPED 0x1000
#define STEW_FLAG_ADD_DUE 0x2000

// Values of StewNote.mKind.
#define STEW_NOTE_HEAT_TWO 0
#define STEW_NOTE_HEAT_ONE 1
#define STEW_NOTE_HEAT_ZERO 2
#define STEW_NOTE_STIR 3
#define STEW_NOTE_BLOW 4
#define STEW_NOTE_ADD_SOUP 5
#define STEW_NOTE_ADD 6
#define STEW_NOTE_ADD_PIECES 7

struct StewStirWork {
    /* 00 */ s32 pad_00[4];
    /* 10 */ BOOL mRemoveRequested;
    /* 14 */ s32 pad_14[2];
    /* 1c */ s16 mStirFrames;
};

struct StewDropPiecesWork {
    /* 00 */ s32 pad_00[4];
    /* 10 */ BOOL mRemoveRequested;
    /* 14 */ s32 pad_14[4];
    /* 24 */ s32 *mFlags;
    /* 28 */ s32 pad_28[3];
    /* 34 */ s16 *mShownSetCount;
};

struct StewRecipe {
    /* 0 */ s16 mNoteCount;
    /* 2 */ s16 mFileNumber;
    /* 4 */ s16 mKind;
    /* 6 */ s16 mFirstIngredient;
    /* 8 */ s16 mSurfaceOffsetY;
    /* a */ s16 mSetCount;
    /* c */ s16 mStartSetCount;
    /* e */ s16 mUnk_0e;
    /* 10 */ const char *mUnk_10[5];
};

struct StewPictureSet {
    /* 000 */ struct Picture *mJudgePicture;
    /* 004 */ struct Picture *mTargetPicture;
    /* 008 */ s32 pad_08[40];
    /* 0a8 */ struct Picture *mGaugePicture;
    /* 0ac */ struct Picture *mGaugeFramePicture;
    /* 0b0 */ struct Picture *mPotPicture;
    /* 0b4 */ struct Picture *mPotBackPicture;
    /* 0b8 */ struct Picture *mHeatLowerLeft;
    /* 0bc */ struct Picture *mHeatLowerRight;
    /* 0c0 */ struct Picture *mHeatOuterLeft;
    /* 0c4 */ struct Picture *mHeatOuterRight;
    /* 0c8 */ struct Picture *mHeatUpperLeft;
    /* 0cc */ struct Picture *mHeatUpperRight;
    /* 0d0 */ s32 pad_d0[2];
    /* 0d8 */ struct Picture *mHeatTrackPicture;
    /* 0dc */ struct Picture *mHeatKnobPicture;
    /* 0e0 */ struct Picture *mStirPicture;
    /* 0e4 */ s32 pad_e4[21];
    /* 138 */ struct Picture *mSurfacePicture;
    /* 13c */ s32 pad_13c[2];
    /* 144 */ struct Picture *mAddedPicture;
    /* 148 */ struct Picture *mWrongHeatPicture;
};

struct StewNote {
    /* 0 */ s16 mKind;
    /* 2 */ s16 mDelay;
    /* 4 */ u16 mLength;
};

struct StewWork {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[3];
    /* 10 */ BOOL mRemoveRequested;
    /* 14 */ s32 pad_14[4];
    /* 24 */ s32 mFlags;
    /* 28 */ s16 mNoteFrames;
    /* 2a */ u8 pad_2a[0x2];
    /* 2c */ s32 mUnk_2c;
    /* 30 */ u16 mUnk_30;
    /* 32 */ s16 mHeatLevel;
    /* 34 */ s16 mTargetHeatLevel;
    /* 36 */ s16 mSpawnedCount;
    /* 38 */ s16 mNoteCount;
    /* 3a */ s16 mFirstNoteIndex;
    /* 3c */ s16 mSpeed;
    /* 3e */ s16 mShownSetCount;
    /* 40 */ s16 mNextButtonIndex;
    /* 42 */ s16 mIngredientIndex;
    /* 44 */ s16 mBoilStage;
    /* 46 */ s16 mNextBoilStage;
    /* 48 */ s16 mButtonIds[24];
};

extern s16 gStewNoteCells[];
extern u8 *gStewIngredientNames[5][36][5];
extern struct StageProgress *gStewStage;
extern struct StewNote *gStewNoteList;
extern s16 gStewNoteStates[];
extern struct PictureFiles gStewFiles[6];
extern s16 gStewRecipeIndex;
extern struct StewRecipe *gStewRecipe;
extern struct Picture *gStewPictures[0x53];
extern struct StewRecipe gStewRecipes[36];
extern struct StewNote gStewNotes[36][20];

void AdvanceStewStir(void);
void AdvanceStewDropSoup(void);
void AdvanceStewDrop(void);
void AdvanceStewDropPieces(void);
void StewScatterPiece(s32 slot);
void StewStopHeatSound(void);
void StewWaitEnd(void);
void StewSortPieces(s32 count);
BOOL IsStewAddNote(s32 kind);
void StewCheckStir(void);
void StewPlay(void);
void StewCreatePictures(void);
void StewCreateNotePictures(void);
void StewWaitStart(void);
void StewStart(void);
void StewRelease(void);
void StewLoad(void);
s32 StewLoadScreen(void);
void StewExit(void);
void StewInit(void);
