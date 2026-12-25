#pragma once

#include "types.h"
#include "main/code_02018efc.h"

struct PlaceOnStickWork;
struct PictureFiles;

struct PlaceOnStickWork {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ u8 pad_04[0x20];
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

extern struct PictureFiles gPlaceOnStickSp00Files;
extern struct PictureFiles gPlaceOnStickSp10Files;

void PlaceOnStickJudge(void);
