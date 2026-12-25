#pragma once

#include "types.h"
#include "main/code_02018efc.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c9a8.h"

#define STUFF_STATE_CIRCLE 0
#define STUFF_STATE_SHOW_FILLING 1
#define STUFF_STATE_SLIDE_OUT 2
#define STUFF_STATE_PUSH_DOWN 3
#define STUFF_STATE_SHAPE_WRAP 4
#define STUFF_STATE_ADD_GARNISH 5

struct PictureFileNames;
struct StuffWork;
struct PictureFiles;
struct Picture;

struct StuffWork {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[3];
    /* 10 */ BOOL mRemoveRequested;
    /* 14 */ s32 pad_14[2];
    /* 1c */ struct Picture *mBasePicture;
    /* 20 */ struct Picture *mWrapPicture;
    /* 24 */ struct Picture *mFillingPicture;
    /* 28 */ struct Picture *mGarnishSourcePicture;
    /* 2c */ struct Picture *mTapGuidePicture;
    /* 30 */ struct Picture *mGarnishPicture;
    /* 34 */ u16 mLastTouchX;
    /* 36 */ u16 mLastTouchY;
    /* 38 */ s32 mStep;
    /* 3c */ s32 mTrailCount;
    /* 40 */ s32 mPortionCount;
    /* 44 */ s32 mTakenCount;
    /* 48 */ s32 mState;
    /* 4c */ s32 mStuffedCount;
    /* 50 */ s32 mScore;
    /* 54 */ s32 mStateFrames;
    /* 58 */ BOOL mYajiShown;
    /* 5c */ BOOL mSoundPending;
};

extern void (*gStuffPlayFuncs[])();
extern u8 gStuffSp12CellAnimsName[];
extern void (*gStuffNextScene)();
extern struct PictureFiles gStuffSp00Files;
extern struct PictureFiles gStuffPieceBackFiles;
extern struct PictureFiles gStuffFontFiles[];
extern struct PictureFiles gPoundRiceSp00Files;

void AdvanceStuffShowFilling(void);
void AdvanceStuffCircle(void);
void StuffWaitEnd(void);
void StuffPlay(void);
void StuffWaitStart(void);
void StuffCreatePictures(void);
void StuffStart(void);
void StuffRelease(void);
void StuffLoad(void);
s32 StuffLoadScreen(void);
void StuffExit(void);
void StuffUpdate(void);
void StuffInit(void);
void PoundRiceCreateImpact(BOOL handHit);
