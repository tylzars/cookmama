#pragma once

#include "types.h"
#include "cooking/recipes_and_cooking_progress.h"
#include "steps/fry_dumpling.h"
#include "steps/sandwich.h"
#include "steps/pan_fry_egg.h"
#include "menu/step_select.h"
#include "menu/result.h"

struct SliceOnionInitWork;
struct SliceOnionLayout;
struct PictureFiles;
struct Picture;
struct SliceOnionCutBox;
struct SliceOnionLineOffset;
struct SliceOnionWork;
struct SliceOnionCutMarkWork;

#define SLICE_ONION_FLAG_LOW_END 4
#define SLICE_ONION_FLAG_HIGH_END 8
#define SLICE_ONION_FLAG_DONE 0x80

// Values of SliceOnionLayout.mLineKinds.
#define SLICE_ONION_LINE_VERTICAL 0
#define SLICE_ONION_LINE_HORIZONTAL 1
#define SLICE_ONION_LINE_DOWN_RIGHT 2

struct SliceOnionCutBox {
    /* 0 */ s16 mLeft;
    /* 2 */ s16 mTop;
    /* 4 */ s16 mRight;
    /* 6 */ s16 mBottom;
};

struct SliceOnionLineOffset {
    /* 0 */ s16 mX;
    /* 2 */ s16 mY;
};

struct SliceOnionWork {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[3];
    /* 10 */ BOOL mRemoveRequested;
    /* 14 */ s32 pad_14[4];
    /* 24 */ s32 mFlags;
    /* 28 */ s32 mCutCount;
    /* 2c */ s32 mStateFrames;
    /* 30 */ s32 mLastOnionIndex;
    /* 34 */ s16 mPieceIndex;
    /* 36 */ s16 mPrevTouchX;
    /* 38 */ s16 mPrevTouchY;
};

struct SliceOnionCutMarkWork {
    /* 00 */ s32 pad_00[4];
    /* 10 */ BOOL mRemoveRequested;
    /* 14 */ s32 pad_14[2];
    /* 1c */ s32 *mWorkFlags;
    /* 20 */ s32 mCutCount;
    /* 24 */ s32 mStateFrames;
};

struct SliceOnionLayout {
    /* 00 */ s32 mLineCount;
    /* 04 */ s32 mLineKinds[10];
    /* 2c */ struct SliceOnionLineOffset mLineOffsets[10];
};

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

extern struct SliceOnionLayout *gSliceOnionLayout;
extern s32 gSliceOnionTextIndex;
extern struct SliceOnionCutBox gSliceOnionCutBox;
extern struct Picture *gSliceOnionPictures[22];
extern struct PictureFiles gSliceOnionFiles[4];
extern struct SliceOnionLayout gSliceOnionLayoutData[];

void SliceOnionStart(void);
void SliceOnionWaitStart(void);
void SliceOnionPlayShowLines(void);
s32 NopSliceOnion();
void SliceOnionCreatePictures(void);
void SliceOnionPlayCut(void);
void AdvanceSliceOnionCutMark(void);
void SliceOnionPlayShowCut(void);
void SliceOnionWaitEnd(void);
void SliceOnionSetResult(void);
void SliceOnionSetCutBox(s32 kind);
void SliceOnionRelease(void);
void SliceOnionLoad(void);
s32 SliceOnionLoadScreen(void);
void SliceOnionExit(void);
void SliceOnionInit(void);
