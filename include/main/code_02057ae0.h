#pragma once

#include "types.h"
#include "wireless/multiboot.h"
#include "cooking/recipes_and_cooking_progress.h"
#include "main/code_02018d50.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c9a8.h"

struct PictureFiles;
struct Picture;

struct KneadWork {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[3];
    /* 10 */ BOOL mRemoveRequested;
    /* 14 */ s32 pad_14[2];
    /* 1c */ struct Picture *mPictures[19];
    /* 68 */ s32 mStrokeCount;
    /* 6c */ u16 mDragState;
    /* 6e */ u16 mPrevAngle;
    /* 70 */ s32 mPrevTouchX;
    /* 74 */ s32 mPrevTouchY;
    /* 78 */ s32 mTouchStartX;
    /* 7c */ s32 mTouchStartY;
    /* 80 */ s32 mStateFrames;
    /* 84 */ s32 mStrokeIndex;
};

extern s32 (*gKneadStrokes[])();
extern void (*gKneadNextScene)();
extern struct PictureFiles gKneadFiles[4];

BOOL AdvanceKneadStrokeDownRight(void);
BOOL AdvanceKneadStrokeDownLeft(void);
BOOL AdvanceKneadLastStrokeWait(void);
BOOL AdvanceKneadStrokeUnder(void);
void KneadWaitEnd(void);
void KneadPlay(void);
void KneadWaitStart(void);
void KneadCreatePictures(void);
void KneadStart(void);
void KneadRelease(void);
void KneadLoad(void);
s32 KneadLoadScreen(void);
void KneadExit(void);
void KneadUpdate(void);
void KneadInit(void);
