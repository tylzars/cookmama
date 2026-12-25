#pragma once

#include "types.h"
#include "main/code_020194b8.h"
#include "main/code_0201c690.h"

struct MashPotatoPieceWork;
struct MashPotatoPosition;
struct GratePileWork;
struct GrateShavingWork;
struct GrateWork;
struct PictureFiles;
struct Picture;

struct MashPotatoPieceWork {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[6];
    /* 1c */ struct Picture *mPicture;
    /* 20 */ struct Picture *mMashedPicture;
    /* 24 */ s32 mBaseCell;
    /* 28 */ s32 mMashLevel;
    /* 2c */ s16 mX;
    /* 2e */ s16 mY;
    /* 30 */ s16 mPriority;
};

struct MashPotatoPosition {
    /* 0 */ s16 mX;
    /* 2 */ s16 mY;
};

struct GratePileWork {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[6];
    /* 1c */ struct Picture *mPicture;
    /* 20 */ struct GrateWork *mGrate;
    /* 24 */ s32 mDropFrames;
};

struct GrateShavingWork {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[3];
    /* 10 */ BOOL mRemoveRequested;
    /* 14 */ s32 pad_14[2];
    /* 1c */ struct Picture *mPicture;
    /* 20 */ s16 mX;
    /* 22 */ s16 mY;
};

struct GrateWork {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[3];
    /* 10 */ BOOL mRemoveRequested;
    /* 14 */ s32 pad_14[2];
    /* 1c */ struct Picture *mFoodPicture;
    /* 20 */ void *mBoxPicture;
    /* 24 */ s32 pad_24[1];
    /* 28 */ struct Picture *mGratedAmountPicture;
    /* 2c */ s32 mGratedAmount;
    /* 30 */ s32 mGrabOffsetX;
    /* 34 */ s32 mEndFrames;
    /* 38 */ s32 mPileAmount;
    /* 3c */ s32 mSoundDirection;
    /* 40 */ s32 mGoalAmount;
};

extern struct MashPotatoPosition gMashPotatoPiecePositions[];
extern u8 gMashPotatoBgPaletteName[];
extern struct PictureFiles gMashPotatoSp00Files;
extern struct PictureFiles gMashPotatoFontFiles;
extern struct PictureFiles gMashPotatoKsp01Files;
extern s32 gGrateVariant;
extern void (*gGrateNextScene)();
extern struct PictureFiles gGrateSp00Files;

void MashPotatoPieceInit(void);
void MashPotatoCreatePictures(void);
void MashPotatoStart(void);
void MashPotatoRelease(void);
void MashPotatoLoad(void);
s32 MashPotatoLoadScreen(void);
void MashPotatoExit(void);
void MashPotatoUpdate(void);
void MashPotatoInit(void);
void AdvanceGratePileDrop(void);
void AdvanceGratePile(void);
void GratePileInit(void);
void AdvanceGrateShaving(void);
void GrateShavingInit(void);
void GrateWaitEnd(void);
void GrateDragFood(void);
void GratePlay(void);
void GrateWaitStart(void);
