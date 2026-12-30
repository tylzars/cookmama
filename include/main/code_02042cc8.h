#pragma once

#include "types.h"
#include "main/code_02031a8c.h"
#include "main/code_020323fc.h"
#include "cooking/recipes_and_cooking_progress.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c9a8.h"

struct PictureFiles;
struct Picture;

#define ROLL_DOUGH_FLAG_GRABBED 1
#define ROLL_DOUGH_FLAG_MIN_END 2
#define ROLL_DOUGH_FLAG_MAX_END 4

struct RollDoughLayout {
    /* 00 */ s16 mHalfWidth;
    /* 02 */ s16 mHalfHeight;
    /* 04 */ s16 mStartScaleX;
    /* 06 */ s16 mStartScaleY;
    /* 08 */ s16 mWidthLevelCount;
    /* 0a */ s16 mHeightLevelCount;
    /* 0c */ s16 mFrameHalfWidth;
    /* 0e */ s16 mFrameHalfHeight;
    /* 10 */ s16 mMaxHalfWidth;
    /* 12 */ s16 mMaxHalfHeight;
};

struct RollDoughPictures {
    /* 0 */ struct Picture *mDoughPicture;
    /* 4 */ struct Picture *mPinPicture;
    /* 8 */ struct Picture *mFramePicture;
    /* c */ struct Picture *mUnk_0c;
};

struct RollDoughWork {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[3];
    /* 10 */ BOOL mRemoveRequested;
    /* 14 */ s32 pad_14[4];
    /* 24 */ s32 mFlags;
    /* 28 */ s32 mUnk_28;
    /* 2c */ s16 mLastX;
    /* 2e */ s16 mLastY;
    /* 30 */ s16 mWidthLevel;
    /* 32 */ s16 mHeightLevel;
    /* 34 */ s16 mSidewaysCellToggle;
    /* 36 */ s16 mUpDownCellToggle;
};

extern struct RollDoughLayout gRollDoughLayouts[];
extern s16 gRollDoughVariant;
extern struct RollDoughPictures gRollDoughPictures;
extern struct PictureFiles gRollDoughFiles[3];

void RollDoughSetResult(void);
void RollDoughWaitEnd(void);
void RollDoughRollUpDown(void);
void RollDoughRollSideways(void);
void RollDoughPlay(void);
void RollDoughCreatePictures(void);
s32 RollDoughPrintTitle(void);
void RollDoughWaitStart(void);
void RollDoughStart(void);
void RollDoughRelease(void);
void RollDoughLoad(void);
s32 RollDoughLoadScreen(void);
void RollDoughExit(void);
void RollDoughInit(void);
