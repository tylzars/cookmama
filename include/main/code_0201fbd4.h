#pragma once

#include "types.h"
#include "main/code_020194b8.h"
#include "main/code_0201c690.h"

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
extern struct PictureFiles gSeparateStockFiles[];
extern u8 gSeparateStockSp00Files[];
extern u8 gSeparateStockYaji00Files[];
extern u8 gSeparateStockFontFiles[];

void StartSeparateStockControl(void);
void CreateSeparateStockPictures(struct PourWork *work);
void AdvanceSeparateStock(void);
void SeparateStockLoad(void);
void SeparateStockLoadBg(void);
s32 SeparateStockInitDisplay(void);
void SeparateStockExit(void);
void SeparateStockUpdate(void);
void SeparateStockInit(void);
