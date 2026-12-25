#pragma once

#include "types.h"
#include "main/code_02018efc.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c9a8.h"
#include "main/code_02031cc4.h"

struct RollDoughWork;
struct PictureFiles;
#define ROLL_DOUGH_FLAG_GRABBED 1
#define ROLL_DOUGH_FLAG_MIN_END 2
#define ROLL_DOUGH_FLAG_MAX_END 4

struct RollDoughWork {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[8];
    /* 24 */ s32 mFlags;
    /* 28 */ s32 mUnk_28;
    /* 2c */ s16 mLastX;
    /* 2e */ s16 mLastY;
    /* 30 */ s16 mWidthLevel;
    /* 32 */ s16 mHeightLevel;
    /* 34 */ s16 mSidewaysCellToggle;
    /* 36 */ s16 mUpDownCellToggle;
};

extern u8 gRollDoughBgPaletteName[];
extern struct PictureFiles gRollDoughSp10Files;
extern struct PictureFiles gRollDoughMainFontFiles;
extern struct PictureFiles gRollDoughFontFiles;

void RollDoughRollUpDown(void);
void RollDoughRollSideways(void);
void RollDoughPlay(void);
void RollDoughCreatePictures(void);
s32 RollDoughPrintTitle(void);
void RollDoughWaitStart(void);
void RollDoughStart(void);
void RollDoughRelease(void);
void RollDoughLoad(void);
s32 RollDoughLoadScreen(void);
void RollDoughExit(void);
