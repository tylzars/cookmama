#pragma once

#include "types.h"
#include "cooking/recipes_and_cooking_progress.h"
#include "menu/step_select.h"
#include "menu/result.h"
#include "steps/tenderize.h"
#include "steps/stew.h"

struct Rect;
struct PictureFiles;
struct Picture;
struct DeepFryParams;
struct DeepFryWork;
struct DeepFryPictures;
struct DeepFryPiece;

#define DEEP_FRY_PIECE_WAITING 0
#define DEEP_FRY_PIECE_SINKING 1
#define DEEP_FRY_PIECE_RISING 2
#define DEEP_FRY_PIECE_SERVED 4
#define DEEP_FRY_PIECE_LOST 8
#define DEEP_FRY_PIECE_FRYING 0x10
#define DEEP_FRY_PIECE_SPLAT_DONE 0x20
#define DEEP_FRY_PIECE_GONE 0x40
#define DEEP_FRY_PIECE_BURNT 0x80
#define DEEP_FRY_PIECE_LET_GO 0x200
#define DEEP_FRY_SERVE_EFFECT 0x100
#define DEEP_FRY_SLOT_FIRST 1
#define DEEP_FRY_SLOT_SECOND 2

// The mDoneness of a fried piece that counts as a good one.
#define DEEP_FRY_DONENESS_PERFECT 2

struct DeepFryParams {
    /* 0 */ s16 mSp10Number;
    /* 2 */ s16 mPieceCount;
    /* 4 */ s32 mHasTwoKinds;
    /* 8 */ s16 mDonenessFrameCount[2];
};

struct DeepFryWork {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[3];
    /* 10 */ BOOL mRemoveRequested;
    /* 14 */ s32 pad_14[4];
    /* 24 */ s32 mHeldPieceIndex;
    /* 28 */ s16 mFloatedCount;
    /* 2a */ s16 mPieceCount;
    /* 2c */ s16 mDoneCount;
    /* 2e */ s16 mServedCount;
    /* 30 */ s16 mFryingCount;
    /* 32 */ s16 mInOilCount;
    /* 34 */ BOOL mDragging;
    /* 38 */ s16 mFrySlotMask;
    /* 3a */ s16 mSuppliedCount;
    /* 3c */ s16 mFlags;
};

struct DeepFryPictures {
    /* 00 */ struct Picture *mPictures[10];
    /* 28 */ struct Picture *mPanFrontPicture;
    /* 2c */ struct Picture *mHeatLowerLeft;
    /* 30 */ struct Picture *mHeatLowerRight;
    /* 34 */ struct Picture *mHeatOuterLeft;
    /* 38 */ struct Picture *mHeatOuterRight;
    /* 3c */ s32 pad_3c[20];
    /* 8c */ struct Picture *mPanPicture;
    /* 90 */ struct Picture *mLeftBubblesPicture;
    /* 94 */ struct Picture *mRightBubblesPicture;
    /* 98 */ struct Picture *mMiddleBubblesPicture;
    /* 9c */ struct Picture *mSplashPicture;
    /* a0 */ struct Picture *mRackPictures[2];
    /* a8 */ struct Picture *mServeEffectPicture;
    /* ac */ s32 pad_ac[1];
    /* b0 */ struct Picture *mSupplyPicture;
    /* b4 */ struct Picture *mServePicture;
    /* b8 */ struct Picture *mOilPicture;
    /* bc */ struct Picture *mSupplyCountPicture;
};

struct DeepFryPiece {
    /* 00 */ struct Picture *mPicture;
    /* 04 */ s32 mFryFrames;
    /* 08 */ s32 mState;
    /* 0c */ s16 mKind;
    /* 0e */ s16 mDoneness;
    /* 10 */ BOOL mSplashed;
    /* 14 */ s16 mSlotBit;
    /* 16 */ u8 pad_16[0x2];
};

extern struct DeepFryParams gDeepFryParams[];
extern s32 gDeepFryVariant;
extern struct DeepFryPictures gDeepFryPictures;
extern struct DeepFryPiece gDeepFryPieces[];
extern struct PictureFiles gDeepFryFiles[7];
extern struct Rect gDeepFryServeRect;

void DeepFryWaitEnd(void);
void DeepFryPlay(void);
void DeepFryCreatePictures(void);
s32 DeepFryPrintTitle(void);
void DeepFryWaitStart(void);
void DeepFryStart(void);
void DeepFryRelease(void);
void DeepFryLoad(void);
s32 DeepFryLoadScreen(void);
void DeepFryExit(void);
void DeepFryInit(void);
