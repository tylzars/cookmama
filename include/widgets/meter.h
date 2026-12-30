#pragma once

#include "types.h"
#include "cooking/recipes_and_cooking_progress.h"

struct Picture;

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

extern struct MeterWork *gMeterWork;
extern struct PictureFiles gMeterFiles;

void ShowMeter(void *value, s32 goal);
void ShowMeterEx(s32 *value, s32 goal, BOOL immediate);
void MeterExit(void);
void LoadMeter(void);
void ReleaseMeter(void);
void MeterStart(void);
struct Picture *CreateMeterPictures(void);
void AdvanceMeter(void);
BOOL IsMeterCaughtUp(void);
