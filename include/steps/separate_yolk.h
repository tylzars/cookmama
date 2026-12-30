#pragma once

#include "cooking/cooking_state_and_save_data.h"
#include "types.h"
#include "cooking/recipes_and_cooking_progress.h"

struct PictureFiles;
struct Picture;

#define SEPARATE_YOLK_DRAGGING 1
#define SEPARATE_YOLK_DROPPED 2

struct SeparateYolkWork {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[3];
    /* 10 */ BOOL mRemoveRequested;
    /* 14 */ s32 pad_14[4];
    /* 24 */ s32 mFlags;
    /* 28 */ s32 mStateFrames;
    /* 2c */ s32 mGoal;
    /* 30 */ s32 mAmount;
    /* 34 */ s16 mSide;
};

extern struct StageProgress *gSeparateYolkStage;
extern struct Picture *gSeparateYolkSprites[4];
extern s16 gSeparateYolkClockFrameCounts[];
extern struct PictureFiles gSeparateYolkFiles[4];

void SeparateYolkWaitPour(void);
void SeparateYolkTiltBack(void);
void SeparateYolkSlideBack(void);
void SeparateYolkWaitEnd(void);
void SeparateYolkSetResult(void);
void SeparateYolkPour(void);
void SeparateYolkPlay(void);
void SeparateYolkCreatePictures(void);
s32 SeparateYolkPrintTitle(void);
void SeparateYolkWaitStart(void);
void SeparateYolkStart(void);
void SeparateYolkRelease(void);
void SeparateYolkLoad(void);
s32 SeparateYolkLoadScreen(void);
void SeparateYolkExit(void);
void SeparateYolkInit(void);
