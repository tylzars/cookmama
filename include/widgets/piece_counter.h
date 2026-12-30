#pragma once

#include "types.h"
#include "cooking/recipes_and_cooking_progress.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c9a8.h"

struct Picture;

struct ButtonWork {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[3];
    /* 10 */ BOOL mRemoveRequested;
    /* 14 */ void (*mExitCallback)();
    /* 18 */ u8 pad_18[0x4];
    /* 1c */ struct Picture *mPicture;
    /* 20 */ s32 mSlot;
    /* 24 */ s32 mStateFrames;
    /* 28 */ s32 mStatus;
    /* 2c */ BOOL mDisabled;
};

struct PieceCounterWork {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[4];
    /* 14 */ void (*mExitCallback)();
    /* 18 */ s32 pad_18[1];
    /* 1c */ struct Picture *mPictures[20];
    /* 6c */ s32 mMax;
    /* 70 */ s32 mCount;
    /* 74 */ s32 mMode;
};

extern char *gPieceCounterPaletteName;
extern struct PieceCounterWork *gPieceCounterWork;
extern struct PictureFiles gPieceCounterFiles;

void IncrementPieceCounter(void);
void NopPieceCounterUpdate(void);
void CreatePieceCounterPictures(void);
void PieceCounterStart(void);
void ReleasePieceCounter(void);
void LoadPieceCounter(s32 stepNumber);
void PieceCounterExit(void);
void ShowPieceCounterEx(s32 stepNumber, s32 max, s32 mode);
void ShowPieceCounter(s32 stepNumber, s32 max);
