#pragma once

#include "types.h"
#include "main/code_0203468c.h"
#include "main/code_02031a8c.h"
#include "main/code_020323fc.h"
#include "cooking/recipes_and_cooking_progress.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c9a8.h"

struct PictureFiles;
struct Picture;

#define MELT_BUTTER_DRAGGING 1
#define MELT_BUTTER_USED_UP 2

struct MeltButterSprites {
    /* 0 */ struct Picture *mButterSprite;
    /* 4 */ struct Picture *mBaseSprite;
    /* 8 */ struct Picture *mButterAnimSprite;
};

struct MeltButterWork {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[3];
    /* 10 */ BOOL mRemoveRequested;
    /* 14 */ s32 pad_14[4];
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

extern struct MeltButterSprites gMeltButterSprites;
extern struct Picture *gMeltButterMarkSprites[0x12];
extern s16 gMeltButterCells[0x50];
extern struct Picture *gMeltButterTrailSprites[0x168];
extern struct MeltButterFileNumbers gMeltButterFileNumbers[];
extern s32 gMeltButterVariant;
extern struct PictureFiles gMeltButterFiles[4];

void MeltButterWaitEnd(void);
void MeltButterAddTrailSprite(void);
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
