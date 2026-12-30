#pragma once

#include "types.h"
#include "menu/clamp_press_helpers_and_info_menu.h"
#include "steps/tenderize.h"
#include "steps/stew.h"
#include "steps/slice.h"
#include "cooking/recipes_and_cooking_progress.h"
#include "menu/step_select.h"
#include "menu/result.h"

struct PictureSource;
struct PictureFiles;
struct Picture;

// Values of SliceUpPattern.mGuideKinds.
#define SLICE_UP_GUIDE_VERTICAL 0
#define SLICE_UP_GUIDE_HORIZONTAL 1
#define SLICE_UP_GUIDE_DOWN_RIGHT 2
#define SLICE_UP_GUIDE_HORIZONTAL_OWN_GUIDE_ANIM 4

struct SliceUpWork {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[3];
    /* 10 */ BOOL mRemoveRequested;
    /* 14 */ s32 pad_14[4];
    /* 24 */ s32 mFlags;
    /* 28 */ s32 mCutCount;
    /* 2c */ s32 mStateFrames;
    /* 30 */ s32 mPatternIndex;
    /* 34 */ s16 mPieceIndex;
    /* 36 */ s16 mPrevTouchX;
    /* 38 */ s16 mPrevTouchY;
    /* 3a */ s16 mChoiceIndex;
    /* 3c */ s16 mDoneCount;
};

struct SliceUpItem {
    /* 00 */ s16 mClockFrameCount;
    /* 02 */ s16 mPatternCount;
    /* 04 */ s16 mPatterns[2];
    /* 08 */ s16 mCells[2];
    /* 0c */ s16 mPieceCounts[2];
    /* 10 */ s16 mHalfSpacing;
    /* 12 */ u8 pad_12[0x2];
    /* 14 */ s32 mSoundEffect;
};

struct SliceUpGuideOffset {
    /* 0 */ s16 mX;
    /* 2 */ s16 mY;
};

struct SliceUpPattern {
    /* 00 */ s32 mCutCount;
    /* 04 */ s32 mGuideKinds[1];
    /* 08 */ u8 pad_08[0x24];
    /* 2c */ struct SliceUpGuideOffset mGuideOffsets[1];
    /* 30 */ u8 pad_30[0x24];
};

struct SliceUpGuideWork {
    /* 00 */ s32 pad_00[4];
    /* 10 */ BOOL mRemoveRequested;
    /* 14 */ s32 pad_14[2];
    /* 1c */ s32 *mWorkCutCount;
    /* 20 */ s32 mCutCount;
    /* 24 */ s32 mStateFrames;
};

struct SliceUpChoiceSet {
    /* 00 */ s16 mCount;
    /* 02 */ s16 mItemIndices[3];
};

struct SliceUpPosition {
    /* 0 */ s16 mX;
    /* 2 */ s16 mY;
};

extern struct SliceUpPattern gSliceUpPatterns[];
extern struct PictureFiles gSliceUpFiles[5];
extern struct SliceUpItem *gSliceUpItem;
extern struct SliceUpPattern *gSliceUpPattern;
extern s32 gSliceUpVariant;
extern struct SliceUpChoiceSet gSliceUpChoices;
extern struct Rect gSliceUpBox;
extern struct Picture *gSliceUpSprites[0x1b];
extern struct SliceUpPosition gSliceUpButtonPositions[];
extern struct SliceUpChoiceSet gSliceUpChoiceTable[];
extern struct SliceUpItem gSliceUpItems[];

void SliceUpWaitTouch(void);
void SliceUpAdvancePiece(void);
void SliceUpFreeSprites(void);
void SliceUpWaitEnd(void);
void SliceUpTimeUp(void);
void SliceUpShowGuideAndSetBox(s32 guideKind);
void SliceUpFinishPiece(void);
void SliceUpRecreateGuide(void);
void SliceUpPlay(void);
void SliceUpCreatePieces(void);
s32 NopSliceUpPattern();
void SliceUpCreateGuides(void);
void SliceUpStartPattern(void);
void SliceUpLoadItem(void);
void SliceUpWaitChoice(void);
void SliceUpRelease(void);
void SliceUpLoad(void);
s32 SliceUpLoadScreen(void);
void SliceUpExit(void);
void SliceUpWaitStart(void);
void SliceUpInit(void);
