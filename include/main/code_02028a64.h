#pragma once

#include "types.h"
#include "main/code_020194b8.h"

struct TitlePictureWork;
struct Unk0202907cU;
struct Unk0202907cY;
struct NoSingleStepsWork;

struct Unk0202907cY {
    /* 0 */ u8 pad_00[0x1];
    /* 1 */ s8 mUnk_01;
    /* 2 */ s8 mUnk_02;
};

struct Unk0202907cU {
    /* 00 */ u8 pad_00[0xae];
    /* ae */ struct Unk0202907cY mUnk_ae;
};

struct NoSingleStepsWork {
    /* 00 */ s32 pad_00[4];
    /* 10 */ BOOL mRemoveRequested;
    /* 14 */ s32 pad_14[3];
    /* 20 */ s32 mState;
};

extern void (*gInfoMenuSceneFuncs[])();
extern s32 gSingleStepPageTurning;
extern struct PictureFiles gInfoMenuEntryFiles;
extern struct PictureFiles gInfoMenuFontFiles;
extern struct PictureFiles gInfoMenuBubbleFiles;

void AdvanceInfoMenuPrompt(void);
void SetupInfoMenuWobble(struct TitlePictureWork *work, s32 centered);
void PlaceInfoMenuEntry(struct TitlePictureWork *work, s32 centered);
void AdvanceInfoMenuEntry(void);
void AdvanceNoSingleStepsMessage(void);
