#pragma once

#include "types.h"
#include "cooking/recipes_and_cooking_progress.h"

struct PictureFiles;
struct Picture;

struct RemoveFoamWork {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[3];
    /* 10 */ BOOL mRemoveRequested;
    /* 14 */ s32 pad_14[2];
    /* 1c */ struct Picture *mFrontPicture;
    /* 20 */ struct Picture *mSpinPicture;
    /* 24 */ u16 mTrailX;
    /* 26 */ u16 mTrailY;
    /* 28 */ s32 mStroking;
    /* 2c */ s32 mFoamCount;
    /* 30 */ s32 mRemovedCount;
    /* 34 */ s32 mSpawnFrames;
    /* 38 */ s32 mReleasedFrames;
    /* 3c */ s32 mTrailCount;
};

struct RemoveFoamPieceWork {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[3];
    /* 10 */ BOOL mRemoveRequested;
    /* 14 */ s32 pad_14[2];
    /* 1c */ struct Picture *mPicture;
    /* 20 */ struct RemoveFoamWork *mWork;
    /* 24 */ s32 mAngle;
    /* 28 */ s32 mPrevAngle;
    /* 2c */ BOOL mHasPrevAngle;
    /* 30 */ s32 mStateFrames;
};

extern struct PictureFiles gRemoveFoamFiles[4];
extern s32 gRemoveFoamSpawnFrameCounts[];
extern void (*gRemoveFoamNextScene)();

void RemoveFoamPieceInit(void);
void AdvanceRemoveFoamDrift(void);
void AdvanceRemoveFoamCircle(void);
void AdvanceRemoveFoamFade(void);
void RemoveFoamWaitStart(void);
void RemoveFoamPlay(void);
void RemoveFoamWaitEnd(void);
void RemoveFoamAddTrailPicture(void);
void RemoveFoamCreatePictures(void);
void RemoveFoamStart(void);
void RemoveFoamRelease(void);
void RemoveFoamLoad(void);
s32 RemoveFoamLoadScreen(void);
void RemoveFoamExit(void);
void RemoveFoamUpdate(void);
void RemoveFoamInit(void);
