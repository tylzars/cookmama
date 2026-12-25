#pragma once

#include "types.h"
#include "main/code_0201d884.h"
#include "main/code_0201c690.h"

struct TitlePictureWork;
struct PictureSource;
struct Unk02027e18Z;

struct Unk02027e18Z {
    /* 0 */ s32 pad_00[1];
    /* 4 */ s32 mUnk_04;
    /* 8 */ s32 pad_08[2];
};

extern u8 gTopU01PalettePath[];
extern u8 gTopD01PalettePath[];
extern u8 gTopD01Bg02PalettePath[];
extern s32 gSingleStepPageCount;
extern s32 gSingleStepTableCount;
extern s32 gInfoMenuMode;
extern s32 gSingleStepPage;
extern s16 gSingleStepTable[];
extern u8 gLevelIconFiles[];

void OpeningLoad(void);
void OpeningLoadBg(s32 backgroundIndex);
s32 OpeningInitDisplay(void);
void OpeningExit(void);
void OpeningUpdate(void);
void OpeningInit(void);
void *GetLevelIconFiles(void);
s32 BuildSingleStepTable(void);
s32 GetInfoMenuSingleStepIndex(s32 stepId);
s32 GetEntrySingleStepIndex(struct TitlePictureWork *work);
