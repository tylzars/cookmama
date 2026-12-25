#pragma once

#include "types.h"
#include "main/code_020194b8.h"
#include "main/code_0201c690.h"

struct PictureFileNames;
struct Unk02048194Z;
struct Unk020481f0Z;
struct PictureFiles;
struct Unk0210bc6c;

#define FRY_DUMPLING_FLAG_HELD 1
#define FRY_DUMPLING_FLAG_RAISED 2
#define FRY_DUMPLING_SPOILED 0
#define FRY_DUMPLING_POURED 1
#define FRY_DUMPLING_READY 2
#define FRY_DUMPLING_TURNED 4
struct Unk02048194Z {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[12];
    /* 34 */ s16 mDumplingStates[1];
};

struct Unk020481f0Z {
    /* 00 */ s32 pad_00[9];
    /* 24 */ s32 mFlags;
    /* 28 */ s32 pad_28[3];
    /* 34 */ s16 mDumplingStates[14];
    /* 50 */ s16 mHeldIndex;
    /* 52 */ s16 mTurnedCount;
    /* 54 */ s32 pad_54[7];
    /* 70 */ s16 mTurnY;
};

extern struct PictureFiles gRiceBallSp00Files;
extern struct PictureFiles gRiceBallAKsp01Files;
extern struct PictureFiles gRiceBallUp00Files;
extern struct PictureFiles gRiceBallMainFontFiles;
extern struct PictureFiles gRiceBallFontFiles;
extern struct Unk0210bc6c *gFryDumplingPictures[0x40];

void RiceBallPlayChoose(void);
void RiceBallPlayPrepare(void);
void RiceBallCreatePictures(void);
void RiceBallPrintTitleAndPictures(void);
void RiceBallWaitStart(void);
void RiceBallStart(void);
void RiceBallRelease(void);
void RiceBallLoad(void);
s32 RiceBallLoadScreen(void);
void RiceBallExit(void);
void RiceBallInit(void);
void AdvanceFryDumplingEffects(void);
void FryDumplingWaitEnd(void);
void FryDumplingSetResult(void);
void FryDumplingCheckTurn(void);
