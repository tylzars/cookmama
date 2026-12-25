#pragma once

#include "types.h"
#include "main/code_020194b8.h"
#include "main/code_0201c690.h"
#include "main/code_02031cc4.h"

struct PictureFileNames;
struct MeltButterWork;
struct Unk020812e8B;
struct MeltButterFileNumbers;
struct PictureFiles;
struct Unk0210bc6c;

struct MeltButterWork {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[8];
    /* 24 */ s32 mFlags;
    /* 28 */ s32 pad_28[1];
    /* 2c */ s16 mTrailX;
    /* 2e */ s16 mTrailY;
    /* 30 */ s32 mMeltCount;
    /* 34 */ s32 mTrailCount;
    /* 38 */ s32 mMarkCount;
};

struct MeltButterFileNumbers {
    /* 0 */ s16 mKspNumber;
    /* 2 */ s16 mSpNumber;
};

extern struct MeltButterFileNumbers gMeltButterFileNumbers[];
extern s32 gMeltButterVariant;
extern struct PictureFiles gMeltButterFiles[4];

void MeltButterPlay(void);
void MeltButterCreatePictures(void);
s32 MeltButterPrintTitle(void);
void MeltButterWaitStart(void);
void MeltButterStart(void);
void MeltButterRelease(void);
void MeltButterLoad(void);
s32 MeltButterLoadScreen(void);
void MeltButterExit(void);
void MeltButterInit(void);
void RecordStepResultWrapper(s32 result);
void SetPicturePrioritiesByY(struct Unk0210bc6c **pictures, s32 count, s32 first, s32 priority);
BOOL IsNearPicturePressed(struct Unk0210bc6c *picture, s32 halfWidth, s32 halfHeight);
BOOL IsNearPictureDown(struct Unk0210bc6c *picture, s32 halfWidth, s32 halfHeight);
void SetPictureFileNumber(struct PictureFileNames *names, s32 numberPos, s32 number);
