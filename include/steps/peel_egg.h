#pragma once

#include "cooking/cooking_state_and_save_data.h"
#include "types.h"
#include "cooking/recipes_and_cooking_progress.h"
#include "menu/step_select.h"
#include "menu/result.h"

struct PictureFiles;
struct Picture;

struct PeelEggSpotPosition {
    /* 0 */ s16 mX;
    /* 2 */ s16 mY;
};

struct PeelEggWork {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[3];
    /* 10 */ BOOL mRemoveRequested;
    /* 14 */ s32 pad_14[4];
    /* 24 */ s32 mFlags;
    /* 28 */ s32 mUnk_28;
    /* 2c */ s16 mPieceIndex;
    /* 2e */ s16 mRoundCount;
    /* 30 */ s16 mDoneCount;
    /* 32 */ s16 mTapCounts[9];
    /* 44 */ s16 mPeeled[8];
};

struct PeelEggDropWork {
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
    /* 00 */ struct Picture *mSprites[33];
    /* 84 */ struct Picture *mBaseSprite;
};

extern struct PeelEggSpotPosition gPeelEggSpotPositions[];
extern struct PeelEggPosition gPeelEggPiecePositions[];
extern struct PeelEggPieceSpots gPeelEggPieceSpots[8];
extern struct CookingState *gPeelEggCooking;
extern struct PeelEggCrumb gPeelEggCrumbs[0x10];
extern struct PeelEggSpriteList gPeelEggSprites;
extern struct PictureFiles gPeelEggFiles[3];

void PeelEggRelease(void);
void PeelEggStartRound(void);
void NopPeelEggRound(void);
void PeelEggCreatePictures(void);
void PeelEggPlay(void);
void PeelEggUpdateCrumbs(void);
void PeelEggDropPiece(void);
void PeelEggNextRound(void);
void PeelEggSetResult(void);
void PeelEggWaitEnd(void);
void PeelEggLoad(void);
s32 PeelEggLoadScreen(void);
void PeelEggExit(void);
void PeelEggWaitStart(void);
void PeelEggInit(void);
