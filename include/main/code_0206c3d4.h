#pragma once

#include "types.h"
#include "main/code_02018efc.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c9a8.h"

struct Picture;
struct PictureSource;
struct Task;
struct RollSushiItemWork;
struct RollSushiPickView;
struct RollSushiStartView;
struct PictureFiles;
struct MeterWork;

struct RollSushiItemWork {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[3];
    /* 10 */ BOOL mRemoveRequested;
    /* 14 */ s32 pad_14[2];
    /* 1c */ struct Picture *mPicture;
    /* 20 */ struct RollSushiPickView *mRollWork;
    /* 24 */ s32 mUnk_24;
    /* 28 */ s32 mKind;
};

struct RollSushiPickView {
    /* 00 */ s32 pad_00[18];
    /* 48 */ s32 mWantedKind;
    /* 4c */ s32 mPickedKind;
};

struct RollSushiStartView {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[6];
    /* 1c */ struct Task *mGuideTask;
};

struct MeterWork {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[4];
    /* 14 */ void (*mExitCallback)();
    /* 18 */ s32 pad_18[1];
    /* 1c */ struct Picture *mBarPictures[3];
    /* 28 */ s32 *mValuePtr;
    /* 2c */ s32 mShownWidth;
    /* 30 */ s32 mGoal;
    /* 34 */ BOOL mImmediate;
};

extern u8 gMeterPaletteName[];
extern struct PictureFiles gRollSushiSp10Files;
extern struct PictureFiles gRollSushiSp11Files;
extern struct PictureFiles gRollSushiKspFiles;
extern struct PictureFiles gRollSushiFontFiles;
extern struct MeterWork *gMeterWork;
extern struct PictureFiles gMeterFiles;

void AdvanceRollSushiItem(void);
void RollSushiItemInit(void);
void RollSushiCreatePictures(void);
void RollSushiStart(void);
void RollSushiRelease(void);
void RollSushiLoad(void);
s32 RollSushiLoadScreen(void);
void RollSushiExit(void);
void RollSushiUpdate(void);
void RollSushiInit(void);
BOOL IsMeterCaughtUp(void);
void AdvanceMeter(void);
struct Picture *CreateMeterPictures(void);
void MeterStart(void);
void ReleaseMeter(void);
void LoadMeter(void);
void MeterExit(void);
void ShowMeterEx(s32 *value, s32 goal, BOOL immediate);
void ShowMeter(void *value, s32 goal);
