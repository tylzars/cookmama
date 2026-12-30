#pragma once

#include "cooking/cooking_state_and_save_data.h"
#include "types.h"
#include "cooking/recipes_and_cooking_progress.h"
#include "menu/step_select.h"
#include "menu/result.h"

struct Picture;
struct PictureFiles;

#define PLACE_ON_STICK_DRAGGING 1
#define PLACE_ON_STICK_FAILED 2

struct PlaceOnStickPictures {
    /* 000 */ struct Picture *mPictures[66];
    /* 108 */ struct Picture *mTrayPicture;
    /* 10c */ struct Picture *mPromptPicture;
};

struct PlaceOnStickPiece {
    /* 00 */ s16 mStickIndex;
    /* 02 */ s16 mStackPos;
    /* 04 */ s16 mKind;
    /* 06 */ s16 mTraySpot;
    /* 08 */ s32 mSpareAdded;
    /* 0c */ s32 mSnapLatch;
    /* 10 */ s32 mStacked;
    /* 14 */ s32 mTakenFromTray;
};

struct PlaceOnStickWork {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ u8 pad_04[0xc];
    /* 10 */ BOOL mRemoveRequested;
    /* 14 */ u8 pad_14[0x10];
    /* 24 */ s16 mFlags;
    /* 26 */ s16 mStateFrames;
    /* 28 */ s16 mHeldPieceIndex;
    /* 2a */ s16 mStickCount;
    /* 2c */ s16 mStackedCount;
    /* 2e */ s16 mSpareUsedCount;
    /* 30 */ s16 mCorrectLimit;
    /* 32 */ s16 mWantedKinds[3][4];
    /* 4a */ s16 mPlacedKinds[3][4];
    /* 62 */ s16 mStackCounts[3];
    /* 68 */ s16 mRoundCount;
    /* 6a */ s16 mCorrectCount;
};

extern struct PictureFiles gPlaceOnStickFiles[4];
extern struct CookingState *gPlaceOnStickCooking;
extern s16 gPlaceOnStickTraySpotTaken[];
extern struct PlaceOnStickPictures gPlaceOnStickPictures;
extern struct PlaceOnStickPiece gPlaceOnStickPieces[];
extern s16 gPlaceOnStickVariant;

void PlaceOnStickShowAnswer(void);
void PlaceOnStickSetResult(void);
void PlaceOnStickWaitEnd(void);
BOOL PlaceOnStickDoPicturesOverlap(struct Picture *first, struct Picture *second);
void PlaceOnStickJudge(void);
void PlaceOnStickPlay(void);
void PlaceOnStickWaitTouch(void);
void PlaceOnStickCreatePictures(void);
void PlaceOnStickPrintTitle(void);
void PlaceOnStickWaitStart(void);
void PlaceOnStickStart(void);
void PlaceOnStickRelease(void);
void PlaceOnStickLoad(void);
s32 PlaceOnStickLoadScreen(void);
void PlaceOnStickExit(void);
void PlaceOnStickInit(void);
