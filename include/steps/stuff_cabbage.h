#pragma once

#include "types.h"
#include "menu/step_select.h"
#include "menu/result.h"
#include "cooking/recipes_and_cooking_progress.h"

#define STUFF_CABBAGE_DRAG_IDLE 0
#define STUFF_CABBAGE_DRAG_ACTIVE 1
#define STUFF_CABBAGE_DRAG_DONE 2

struct GuideWork;
struct StuffCabbageLeafWork;
struct PictureFiles;
struct Picture;

// Values of GuideWork.mState.
#define STUFF_CABBAGE_GUIDE_BLINK 0
#define STUFF_CABBAGE_GUIDE_HIDE 1
#define STUFF_CABBAGE_GUIDE_HIDDEN 2
#define STUFF_CABBAGE_GUIDE_SHOW 3
#define STUFF_CABBAGE_GUIDE_DRAG_DOWN 5
#define STUFF_CABBAGE_GUIDE_ROLL_UP 6
#define STUFF_CABBAGE_GUIDE_ROLL_LEFT 7
#define STUFF_CABBAGE_GUIDE_ROLL_RIGHT 8
#define STUFF_CABBAGE_GUIDE_ROLL_DOWN 9

// Values of StuffCabbageWork.mState.
#define STUFF_CABBAGE_STATE_PLACE_LEAF 0
#define STUFF_CABBAGE_STATE_SLIDE_OUT 8

struct StuffCabbageWork {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[3];
    /* 10 */ BOOL mRemoveRequested;
    /* 14 */ s32 pad_14[2];
    /* 1c */ struct StuffCabbageLeafWork *mLeafTasks[5];
    /* 30 */ struct GuideWork *mGuideTask;
    /* 34 */ struct Picture *mLeafPicture;
    /* 38 */ struct Picture *mStuffingPicture;
    /* 3c */ struct Picture *mHintPicture;
    /* 40 */ s32 mRollCount;
    /* 44 */ s32 mState;
    /* 48 */ u16 mDragState;
    /* 4a */ u16 mPrevTouchX;
    /* 4c */ u16 mPrevTouchY;
    /* 4e */ u16 mStateFrames;
};

struct StuffCabbageLeafWork {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[6];
    /* 1c */ struct Picture *mPicture;
    /* 20 */ s32 mIndex;
    /* 24 */ BOOL mHideRequested;
};

extern void (*gStuffCabbageStateFuncs[])();
extern void (*gStuffCabbageNextScene)();
extern struct PictureFiles gStuffCabbageFiles[4];

void AdvanceStuffCabbageRollUp(void);
void AdvanceStuffCabbageRollLeft(void);
void AdvanceStuffCabbageRollRight(void);
void AdvanceStuffCabbageRollDown(void);
void AdvanceStuffCabbageSlideOut(void);
void NopStuffCabbageState(void);
void StuffCabbageGuideInit(void);
void AdvanceStuffCabbageGuide(void);
void StuffCabbageGuideExit(struct GuideWork *guide);
void AdvanceStuffCabbageDragDown(void);
void AdvanceStuffCabbageDragLeft(void);
void AdvanceStuffCabbageAddStuffing(void);
void AdvanceStuffCabbagePlaceLeaf(void);
void StuffCabbageWaitEnd(void);
void StuffCabbagePlay(void);
void StuffCabbageWaitStart(void);
void AdvanceStuffCabbageLeaf(void);
void StuffCabbageLeafInit(void);
void StuffCabbageCreatePictures(void);
void StuffCabbageStart(void);
void StuffCabbageRelease(void);
void StuffCabbageLoad(void);
s32 StuffCabbageLoadScreen(void);
void StuffCabbageExit(void);
void StuffCabbageUpdate(void);
void StuffCabbageInit(void);
