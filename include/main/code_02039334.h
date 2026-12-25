#pragma once

#include "types.h"
#include "main/code_020194b8.h"
#include "main/code_0201c690.h"
#include "main/code_02038748.h"

struct PictureSource;
struct Unk02039430Z;
struct Unk02039550Z;
struct Unk02039ad4Z;
struct Unk02039d00Z;
struct Unk02039e84Z;
struct Unk02039ef0Y;
struct Unk02082324;
struct SliceUpPattern;
struct PictureFiles;

struct Unk02039430Z {
    /* 00 */ s32 pad_00[4];
    /* 10 */ BOOL mRemoveRequested;
    /* 14 */ s32 pad_14[2];
    /* 1c */ s32 *mWorkCutCount;
    /* 20 */ s32 mCutCount;
    /* 24 */ s32 mStateFrames;
};

struct Unk02039550Z {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[8];
    /* 24 */ s32 mFlags;
    /* 28 */ s32 mCutCount;
    /* 2c */ s32 mStateFrames;
    /* 30 */ u8 pad_30[0x6];
    /* 36 */ s16 mPrevTouchX;
    /* 38 */ s16 mPrevTouchY;
};

struct Unk02039ad4Z {
    /* 00 */ s32 pad_00[12];
    /* 30 */ s32 mPatternIndex;
};

struct Unk02039d00Z {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[10];
    /* 2c */ s32 mStateFrames;
    /* 30 */ s32 pad_30[1];
    /* 34 */ s16 mPieceIndex;
};

struct Unk02039e84Z {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[8];
    /* 24 */ s32 mFlags;
    /* 28 */ s32 mCutCount;
    /* 2c */ s32 mStateFrames;
    /* 30 */ s32 mPatternIndex;
    /* 34 */ u16 mPieceIndex;
};

struct Unk02039ef0Y {
    /* 00 */ u8 pad_00[0x3a];
    /* 3a */ s16 mChoiceIndex;
};

struct Unk02082324 {
    /* 0 */ struct PictureSource mUnk_00;
};

extern struct SliceUpPattern gSliceUpPatterns[];
extern struct PictureFiles gSliceUpSp00Files;

void SliceUpFinishPiece(void);
void SliceUpRecreateGuide(void);
void SliceUpPlay(void);
void SliceUpCreatePieces(void);
s32 NopSliceUpPattern();
void SliceUpCreateGuides(void);
void SliceUpStartPattern(void);
void SliceUpLoadItem(void);
