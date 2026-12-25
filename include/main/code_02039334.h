#pragma once

#include "types.h"
#include "main/code_02018efc.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c9a8.h"
#include "main/code_02038748.h"

struct PictureSource;
struct Unk02039430Z;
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
