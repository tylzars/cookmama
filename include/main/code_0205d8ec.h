#pragma once

#include "types.h"
#include "main/code_02018efc.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c9a8.h"

struct GuideWork;
struct StuffCabbageWork;
struct StuffCabbageLeafWork;
struct Unk0205e4d8Y;
struct PictureFiles;
struct Picture;
#define STUFF_CABBAGE_DRAG_IDLE 0
#define STUFF_CABBAGE_DRAG_ACTIVE 1
#define STUFF_CABBAGE_DRAG_DONE 2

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

struct Unk0205e4d8Y {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[3];
    /* 10 */ BOOL mRemoveRequested;
    /* 14 */ s32 pad_14[2];
    /* 1c */ struct Picture *mFoodPicture;
    /* 20 */ s32 pad_20[14];
    /* 58 */ s32 mPeeledCount;
    /* 5c */ s32 mStateFrames;
    /* 60 */ s32 mFoodCount;
};

extern void (*gStuffCabbageStateFuncs[])();
extern void (*gStuffCabbageNextScene)();
extern struct PictureFiles gStuffCabbageSp10Files;
extern struct PictureFiles gStuffCabbageKsp02Files;
extern struct PictureFiles gStuffCabbageFontFiles;
extern void (*gPeelNextScene)();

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
void PeelWaitEnd(void);
void AdvancePeelSlideIn(void);
