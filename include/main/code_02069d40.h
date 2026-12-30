#pragma once

#include "types.h"
#include "cooking/recipes_and_cooking_progress.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c9a8.h"

struct Picture;

struct PoundRiceWork {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[3];
    /* 10 */ BOOL mRemoveRequested;
    /* 14 */ s32 pad_14[2];
    /* 1c */ struct Picture *mRicePicture;
    /* 20 */ struct Picture *mMalletPicture;
    /* 24 */ struct Picture *mHandPicture;
    /* 28 */ s32 mStruckTarget;
    /* 2c */ s32 mPaceLevel;
    /* 30 */ s32 mHandDurationPercent;
    /* 34 */ s32 mMalletDurationPercent;
    /* 38 */ s32 mHandState;
    /* 3c */ s32 mHandFrames;
    /* 40 */ s32 mMalletState;
    /* 44 */ s32 mMalletFrames;
    /* 48 */ s32 mPoundCount;
    /* 4c */ s32 mHandHitCount;
};

extern void (*gPoundRiceNextScene)();
extern struct PictureFiles gPoundRiceFiles[2];

void PoundRiceCreateImpact(BOOL handHit);
void PoundRiceUpdateMallet(void);
void PoundRiceUpdateHand(void);
void PoundRiceWaitEnd(void);
void PoundRicePlay(void);
void PoundRiceWaitStart(void);
void PoundRiceCreatePictures(void);
void PoundRiceStart(void);
void PoundRiceRelease(void);
void PoundRiceLoad(void);
s32 PoundRiceLoadScreen(void);
void PoundRiceExit(void);
void PoundRiceUpdate(void);
void PoundRiceInit(void);
