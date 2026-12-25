#pragma once

#include "types.h"

struct TitlePictureWork;
struct Unk0202907cU;
struct Unk0202907cV;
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

struct Unk0202907cV {
    /* 0 */ s32 mUnk_00;
    /* 4 */ s32 pad_04[1];
    /* 8 */ s32 mUnk_08;
};

struct NoSingleStepsWork {
    /* 00 */ s32 pad_00[4];
    /* 10 */ s32 mRemoveRequested;
    /* 14 */ s32 pad_14[3];
    /* 20 */ s32 mState;
};

extern void (*gInfoMenuSceneFuncs[])();
extern s32 gSingleStepPageTurning;
extern u8 gInfoMenuEntryFiles[];
extern u8 gInfoMenuFontFiles[];
extern u8 gInfoMenuBubbleFiles[];

void AdvanceInfoMenuPrompt(void);
void SetupInfoMenuWobble(struct TitlePictureWork *work, s32 centered);
void PlaceInfoMenuEntry(struct TitlePictureWork *work, s32 centered);
void AdvanceInfoMenuEntry(void);
void AdvanceNoSingleStepsMessage(void);
