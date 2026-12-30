#pragma once

#include "cooking/cooking_state_and_save_data.h"
#include "types.h"
#include "cooking/recipes_and_cooking_progress.h"
#include "menu/step_select.h"
#include "menu/result.h"
#include "steps/pan_fry_egg.h"
#include "steps/slice_onion.h"

struct RollCoatingWork;
struct PictureFiles;
struct StageProgress;
struct Picture;
struct RollCoatingRollWork;
struct RollCoatingVariant;
struct RollCoatingPiece;
struct CookingState;

#define ROLL_COATING_PRESSED 1
#define ROLL_COATING_PIECE_ROLLING 8
#define ROLL_COATING_ROLL_LEFT 2
#define ROLL_COATING_ROLL_RIGHT 4

struct RollCoatingRollWork {
    /* 00 */ void (*mUpdateCallback)(void);
    /* 04 */ s32 pad_04[3];
    /* 10 */ BOOL mRemoveRequested;
    /* 14 */ s32 pad_14[2];
    /* 1c */ s32 *mFlags;
    /* 20 */ s16 *mDoneCount;
    /* 24 */ s16 mPieceIndex;
    /* 26 */ u8 pad_26[0x2];
    /* 28 */ s16 *mRollingCount;
};

struct RollCoatingVariant {
    /* 0 */ s16 mPieceCount;
    /* 2 */ s16 mGoal;
    /* 4 */ s16 mPictureNumber;
    /* 6 */ s16 mCoatPerLevel;
    /* 8 */ s16 mClockFrameCount;
};

struct RollCoatingPiece {
    /* 00 */ s32 mFlags;
    /* 04 */ s32 mRollFrames;
    /* 08 */ s16 mRollDirection;
    /* 0a */ s16 mCoatSide;
    /* 0c */ s16 mCoats[2];
    /* 10 */ s16 mNextEffect;
    /* 12 */ u8 pad_12[0x2];
};

struct RollCoatingWork {
    /* 00 */ void (*mUpdateCallback)(void);
    /* 04 */ s32 pad_04[3];
    /* 10 */ BOOL mRemoveRequested;
    /* 14 */ s32 pad_14[4];
    /* 24 */ s32 mFlags;
    /* 28 */ s16 mPressX;
    /* 2a */ u8 pad_2a[0x2];
    /* 2c */ s16 mPieceIndex;
    /* 2e */ s16 mDoneCount;
    /* 30 */ s16 mRollingCount;
};

extern struct RollCoatingVariant gRollCoatingVariants[];
extern struct CookingState *gRollCoatingCooking;
extern s32 gRollCoatingVariant;
extern struct RollCoatingPiece gRollCoatingPieces[];
extern struct Picture *gRollCoatingPictures[0xb];
extern struct PictureFiles gRollCoatingFiles[4];
extern struct StageProgress *gRollCoatingStage;

void RollCoatingPlay(void);
void RollCoatingRollPiece(void);
void RollCoatingLiftPiece(void);
void RollCoatingWaitEnd(void);
void RollCoatingCreatePictures(void);
s32 RollCoatingPrintTitle(void);
void RollCoatingWaitStart(void);
void RollCoatingStart(void);
void RollCoatingRelease(void);
void RollCoatingLoad(void);
s32 RollCoatingLoadScreen(void);
void RollCoatingExit(void);
void RollCoatingInit(void);
