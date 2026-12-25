#pragma once

#include "types.h"
#include "main/code_020194b8.h"
#include "main/code_0201c690.h"
#include "main/code_0204ba60.h"

#define ROLL_COATING_PRESSED 1
#define ROLL_COATING_PIECE_ROLLING 8
#define ROLL_COATING_ROLL_LEFT 2
#define ROLL_COATING_ROLL_RIGHT 4
struct PictureFileNames;
struct SliceOnionInitWork;
struct RollCoatingRollWork;
struct RollCoatingVariant;
struct RollCoatingNewRollWork;
struct RollCoatingPiece;
struct RollCoatingPlayWork;
struct SliceOnionLayout;
struct CookingState;
struct PictureFiles;
struct Unk0210bc6c;

struct SliceOnionInitWork {
    /* 00 */ void (*mUpdateCallback)(void);
    /* 04 */ s32 pad_04[4];
    /* 14 */ void (*mExitCallback)(void);
    /* 18 */ s32 pad_18[6];
    /* 30 */ s32 mUnk_30;
    /* 34 */ u8 pad_34[0x6];
    /* 3a */ u16 mUnk_3a;
    /* 3c */ u16 mUnk_3c;
};

struct RollCoatingRollWork {
    /* 00 */ void (*mUpdateCallback)(void);
    /* 04 */ s32 pad_04[3];
    /* 10 */ BOOL mRemoveRequested;
    /* 14 */ s32 pad_14[3];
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

struct RollCoatingNewRollWork {
    /* 00 */ s32 pad_00[7];
    /* 1c */ s32 *mFlags;
    /* 20 */ s16 *mDoneCount;
    /* 24 */ u16 mPieceIndex;
    /* 26 */ u8 pad_26[0x2];
    /* 28 */ s16 *mRollingCount;
};

struct RollCoatingPiece {
    /* 00 */ s32 mFlags;
    /* 04 */ s32 mUnk_04;
    /* 08 */ s16 mUnk_08;
    /* 0a */ s16 mCoatSide;
    /* 0c */ s16 mCoats[2];
    /* 10 */ s16 mNextEffect;
    /* 12 */ u8 pad_12[0x2];
};

struct RollCoatingPlayWork {
    /* 00 */ void (*mUpdateCallback)(void);
    /* 04 */ s32 pad_04[8];
    /* 24 */ s32 mFlags;
    /* 28 */ s16 mPressX;
    /* 2a */ u8 pad_2a[0x2];
    /* 2c */ s16 mPieceIndex;
    /* 2e */ s16 mDoneCount;
    /* 30 */ s16 mRollingCount;
};

extern struct SliceOnionLayout gSliceOnionLayoutData[];
extern u8 gSliceOnionBgPaletteName[];
extern struct RollCoatingVariant gRollCoatingVariants[];
extern struct PictureFiles gSliceOnionMainFontFiles;
extern struct PictureFiles gSliceOnionFontFiles;
extern struct CookingState *gRollCoatingCooking;
extern s32 gRollCoatingVariant;
extern struct RollCoatingPiece gRollCoatingPieces[];
extern struct Unk0210bc6c *gRollCoatingPictures[0xb];
extern struct PictureFiles gRollCoatingSp10Files;

void SliceOnionRelease(void);
void SliceOnionLoad(void);
s32 SliceOnionLoadScreen(void);
void SliceOnionExit(void);
void SliceOnionInit(void);
void RollCoatingWaitEnd(void);
void RollCoatingLiftPiece(void);
void RollCoatingRollPiece(void);
void RollCoatingPlay(void);
