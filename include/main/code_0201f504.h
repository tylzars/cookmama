#pragma once

#include "types.h"
#include "cooking/recipes_and_cooking_progress.h"

struct Picture;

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

#include "main/code_0201a04c.h"
#include "main/code_0201c9a8.h"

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
