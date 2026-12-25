#pragma once

#include "types.h"
#include "main/code_02018efc.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c9a8.h"

struct PieceCounterWork;
struct Picture;
struct ButtonWork;
struct YajiWork;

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

struct YajiWork {
    /* 00 */ s32 pad_00[5];
    /* 14 */ void (*mExitCallback)();
    /* 18 */ s32 pad_18[1];
    /* 1c */ void *mFiles;
    /* 20 */ struct Picture *mPicture;
    /* 24 */ s32 mState;
    /* 28 */ s32 mStateFrames;
    /* 2c */ s32 mSlot;
};

extern char *gPieceCounterPaletteName;
extern char gPieceCounterCharsFormat[];
extern char gPieceCounterCellsFormat[];
extern char gPieceCounterPaletteFormat[];
extern struct PieceCounterWork *gPieceCounterWork;
extern struct PictureFiles gPieceCounterFiles;
extern struct ButtonWork *gButtonTasks[0x10];
extern struct YajiWork *gYajiTasks[0xa];
extern struct PictureFiles gYajiFiles[];

void IncrementPieceCounter(void);
void NopPieceCounterUpdate(void);
void CreatePieceCounterPictures(void);
void PieceCounterStart(void);
void ReleasePieceCounter(void);
void LoadPieceCounter(s32 stepNumber);
void PieceCounterExit(void);
void ShowPieceCounterEx(s32 stepNumber, s32 max, s32 mode);
void ShowPieceCounter(s32 stepNumber, s32 max);
void ButtonExit(struct ButtonWork *work);
void AdvanceButtonShrink(void);
void AdvanceButtonPulse(void);
void AdvanceButtonGrow(void);
void AdvanceButtonDelay(void);
void EnableButton(s32 slot);
void CloseButton(s32 slot);
s32 GetAndClosePressedButton(void);
s32 FindFreeButtonSlot(s32 slot);
void ShowDisabledButton(s32 slot, void *files, s32 x, s32 y, s32 cell);
struct ButtonWork *ShowKeptButton(s32 slot, void *files, s32 x, s32 y, s32 cell);
void ShowButton(s32 slot, void *files, s32 x, s32 y, s32 cell);
void FirstYajiExit(struct YajiWork *work);
void YajiExit(struct YajiWork *work);
