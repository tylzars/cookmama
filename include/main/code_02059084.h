#pragma once

#include "types.h"
#include "cooking/recipes_and_cooking_progress.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c9a8.h"

struct PictureFiles;
struct Picture;

struct TearLeafPieceWork {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[6];
    /* 1c */ struct Picture *mPicture;
    /* 20 */ s16 mX;
    /* 22 */ s16 mY;
    /* 24 */ s16 mPieceIndex;
    /* 26 */ u8 pad_26[0x2];
    /* 28 */ s32 mPullDistance;
    /* 2c */ s32 mStateFrames;
    /* 30 */ BOOL mIsRipped;
};

struct TearLeafWork {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[3];
    /* 10 */ BOOL mRemoveRequested;
    /* 14 */ s32 pad_14[2];
    /* 1c */ struct Picture *mPicture;
    /* 20 */ struct TearLeafPieceWork *mPieces[12];
    /* 50 */ s32 mTornCount;
    /* 54 */ s32 mGoodCount;
    /* 58 */ s32 mStateFrames;
    /* 5c */ s32 mRippedCount;
    /* 60 */ s32 mPrevTouchX;
};

extern void (*gTearLeafNextScene)();
extern struct PictureFiles gTearLeafFiles[3];

void AdvanceTearLeafPieceFadeOut(void);
void AdvanceTearLeafPieceSlideOff(void);
void AdvanceTearLeafPieceWait(void);
void AdvanceTearLeafPiecePull(void);
void TearLeafPieceInit(void);
void TearLeafWaitEnd(void);
void TearLeafPlay(void);
void TearLeafWaitStart(void);
void TearLeafCreatePictures(void);
void TearLeafStart(void);
void TearLeafRelease(void);
void TearLeafLoad(void);
s32 TearLeafLoadScreen(void);
void TearLeafExit(void);
void TearLeafUpdate(void);
void TearLeafInit(void);
