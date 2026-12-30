#pragma once

#include "types.h"
#include "cooking/recipes_and_cooking_progress.h"

struct Picture;

// Values of the mState of AdvanceSeparateStock.
#define SEPARATE_STOCK_STATE_SETUP 0
#define SEPARATE_STOCK_STATE_INTRO 1
#define SEPARATE_STOCK_STATE_PLAY 2
#define SEPARATE_STOCK_STATE_GRADE 3
#define SEPARATE_STOCK_STATE_WAIT_END 4
#define SEPARATE_STOCK_STATE_DONE 0x63

// Values of the mState of AdvanceSeparateStockControl.
#define SEPARATE_STOCK_CONTROL_SETUP 0
#define SEPARATE_STOCK_CONTROL_INTRO 1
#define SEPARATE_STOCK_CONTROL_WAIT_GRAB 3
#define SEPARATE_STOCK_CONTROL_POUR 4
#define SEPARATE_STOCK_CONTROL_END 0x63

struct SeparateStockControlWork {
    /* 00 */ s32 pad_00[4];
    /* 10 */ BOOL mRemoveRequested;
    /* 14 */ s32 pad_14[3];
    /* 20 */ s32 mState;
    /* 24 */ s32 pad_24[2];
    /* 2c */ s32 mTouchStartX;
    /* 30 */ s32 mTouchStartY;
    /* 34 */ s32 mLevelFrames;
    /* 38 */ struct Picture *mPictures[9];
};

void AdvanceSeparateStockControl(void);

#include "menu/step_select.h"
#include "menu/result.h"

struct PourWork;
struct PictureFileNames;
struct PictureFiles;
struct Picture;

struct PourWork {
    /* 00 */ s32 pad_00[8];
    /* 20 */ s32 mState;
    /* 24 */ struct Picture *mKsp00Picture;
    /* 28 */ struct Picture *mSp00Picture;
    /* 2c */ struct Picture *mYaji00Picture;
};

extern s32 gSeparateStockRunning;
extern void (*gSeparateStockNextScene)();
extern s32 gSeparateStockRemaining;
extern s32 gSeparateStockScore;
extern s32 gSeparateStockPictureShown[];
extern struct PictureFiles gSeparateStockFiles[5];

void StartSeparateStockControl(void);
void CreateSeparateStockPictures(struct PourWork *work);
void AdvanceSeparateStock(void);
void SeparateStockLoad(void);
void SeparateStockLoadBg(void);
s32 SeparateStockInitDisplay(void);
void SeparateStockExit(void);
void SeparateStockUpdate(void);
void SeparateStockInit(void);
