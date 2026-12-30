#pragma once

#include "cooking/cooking_state_and_save_data.h"
#include "types.h"
#include "cooking/recipes_and_cooking_progress.h"
#include "menu/step_select.h"
#include "menu/result.h"

struct RemoveTendonWork;
struct RemoveTendonPictures;
struct RemoveTendonOffset;
struct RemoveTendonRowValue;
struct PictureFiles;
struct Picture;
struct RemoveTendonCutWork;
struct RemoveTendonTendon;
struct StageProgress;

#define REMOVE_TENDON_CUT 1
#define REMOVE_TENDON_TOP_OR_LEFT_END 4
#define REMOVE_TENDON_BOTTOM_OR_RIGHT_END 8
#define REMOVE_TENDON_WAIT_RELEASE 2

struct RemoveTendonCutWork {
    /* 00 */ s32 pad_00[4];
    /* 10 */ BOOL mRemoveRequested;
    /* 14 */ s32 pad_14[4];
    /* 24 */ s32 mTendonIndex;
};

struct RemoveTendonTendon {
    /* 00 */ struct Picture *mPicture;
    /* 04 */ s16 mLeft;
    /* 06 */ s16 mTop;
    /* 08 */ s16 mRight;
    /* 0a */ s16 mBottom;
    /* 0c */ BOOL mIsSideways;
    /* 10 */ s32 mFlags;
};

struct RemoveTendonWork {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[3];
    /* 10 */ BOOL mRemoveRequested;
    /* 14 */ s32 pad_14[4];
    /* 24 */ s32 mFlags;
    /* 28 */ s32 mExampleFrames;
    /* 2c */ s32 mTendonCount;
    /* 30 */ s32 mCutCount;
    /* 34 */ s16 mIsOffsetUsed[8];
    /* 44 */ s16 mExampleFrameCount;
};

struct RemoveTendonPictures {
    /* 0 */ struct Picture *mPictures[2];
};

struct RemoveTendonOffset {
    /* 0 */ s16 mX;
    /* 2 */ s16 mY;
};

struct RemoveTendonRowValue {
    /* 0 */ s16 mValue;
    /* 2 */ s16 mClockFrameCount;
    /* 4 */ s16 mTendonCount;
};

extern struct StageProgress *gRemoveTendonStage;
extern struct RemoveTendonTendon gRemoveTendonTendons[];
extern struct PictureFiles gRemoveTendonFiles[5];
extern struct RemoveTendonRowValue gRemoveTendonExampleFrameCounts[];
extern struct RemoveTendonOffset gRemoveTendonOffsets[];
extern struct RemoveTendonPictures gRemoveTendonPictures;

void RemoveTendonCreateCutPicture(void);
void RemoveTendonSetResult(void);
void RemoveTendonWaitEnd(void);
void RemoveTendonPlay(void);
void RemoveTendonCreatePictures(void);
s32 RemoveTendonPrintTitle(void);
void RemoveTendonWaitStart(void);
void RemoveTendonWaitExample(void);
void RemoveTendonStart(void);
void RemoveTendonRelease(void);
void RemoveTendonLoad(void);
s32 RemoveTendonLoadScreen(void);
void RemoveTendonExit(void);
void RemoveTendonInit(void);
