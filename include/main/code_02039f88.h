#pragma once

#include "types.h"
#include "main/code_020194b8.h"
#include "main/code_0201c690.h"

struct PictureFileNames;
struct Unk02039f88Z;
struct SliceUpChoiceSet;
struct SliceUpPosition;
struct Unk0203a200X;
struct Unk0203a624Z;
struct Unk0203aa48Y;
struct PeelEggWork;
struct SliceUpItem;
struct PeelEggPosition;
struct PeelEggPieceSpots;
struct CookingState;
struct PictureFiles;
struct Unk0210bc6c;
struct PeelEggCrumb;
struct PeelEggSpriteList;

struct Unk02039f88Z {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ u8 pad_04[0x36];
    /* 3a */ u16 mChoiceIndex;
};

struct SliceUpChoiceSet {
    /* 0 */ s16 mCount;
    /* 2 */ s16 mItemIndices[3];
};

struct SliceUpPosition {
    /* 0 */ s16 mX;
    /* 2 */ s16 mY;
};

struct Unk0203a200X {
    /* 00 */ s32 pad_00[12];
    /* 30 */ s32 mPatternIndex;
    /* 34 */ u8 pad_34[0x6];
    /* 3a */ s16 mChoiceIndex;
    /* 3c */ u16 mDoneCount;
};

struct Unk0203aa48Y {
    /* 0 */ s16 mX;
    /* 2 */ s16 mY;
};

struct PeelEggWork {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[8];
    /* 24 */ s32 mFlags;
    /* 28 */ s32 mUnk_28;
    /* 2c */ s16 mPieceIndex;
    /* 2e */ s16 mRoundCount;
    /* 30 */ s16 mDoneCount;
    /* 32 */ s16 mTapCounts[9];
    /* 44 */ s16 mPeeled[8];
};

struct Unk0203a624Z {
    /* 00 */ s32 pad_00[4];
    /* 10 */ BOOL mRemoveRequested;
    /* 14 */ s32 pad_14[4];
    /* 24 */ s16 mSpeed;
    /* 26 */ s16 mPieceIndex;
};

struct PeelEggPosition {
    /* 0 */ s16 mX;
    /* 2 */ s16 mY;
};

struct PeelEggPieceSpots {
    /* 0 */ s16 mSpots[5];
};

struct PeelEggCrumb {
    /* 0 */ BOOL mFalling;
    /* 4 */ s16 mSpeed;
    /* 6 */ u8 pad_06[0x2];
};

struct PeelEggSpriteList {
    /* 00 */ struct Unk0210bc6c *mSprites[33];
    /* 84 */ struct Unk0210bc6c *mBaseSprite;
};

extern struct SliceUpPosition gSliceUpButtonPositions[];
extern struct SliceUpChoiceSet gSliceUpChoiceTable[];
extern struct SliceUpItem gSliceUpItems[];
extern u8 gSliceUpBgPaletteName[];
extern struct PeelEggPosition gPeelEggPiecePositions[];
extern struct Unk0203aa48Y gPeelEggSpotPositions[];
extern struct PeelEggPieceSpots gPeelEggPieceSpots[8];
extern struct PictureFiles gSliceUpIc00Files;
extern struct PictureFiles gSliceUpMainFontFiles;
extern struct PictureFiles gSliceUpFontFiles;
extern struct CookingState *gPeelEggCooking;
extern struct PeelEggCrumb gPeelEggCrumbs[0x10];
extern struct PeelEggSpriteList gPeelEggSprites;
extern struct PictureFiles gPeelEggSp00Files;

void SliceUpWaitChoice(void);
void SliceUpRelease(void);
void SliceUpLoad(void);
s32 SliceUpLoadScreen(void);
void SliceUpExit(void);
void SliceUpWaitStart(void);
void SliceUpInit(void);
void PeelEggWaitEnd(void);
void PeelEggSetResult(void);
void PeelEggNextRound(void);
void PeelEggDropPiece(void);
void PeelEggUpdateCrumbs(void);
void PeelEggPlay(void);
void PeelEggCreatePictures(void);
void NopPeelEggRound(void);
void PeelEggStartRound(void);
void PeelEggRelease(void);
