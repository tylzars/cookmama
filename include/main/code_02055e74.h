#pragma once

#include "types.h"
#include "main/code_0201c690.h"

struct PictureSource;
struct Unk02055e74X;
struct Unk020562d8Y;
struct Unk020562d8Z;
struct MakeShapePieceWork;
struct Unk020564bcZ;
struct MakeShapeWork;
struct Picture;

struct Unk02055e74X {
    /* 00 */ s32 pad_00[7];
    /* 1c */ struct Picture *mFoodPicture;
    /* 20 */ struct Picture *mBoxPicture;
    /* 24 */ struct Picture *mGraterPicture;
    /* 28 */ struct Picture *mGratedAmountPicture;
};

struct Unk020562d8Y {
    /* 00 */ s32 pad_00[4];
    /* 10 */ BOOL mRemoveRequested;
    /* 14 */ s32 pad_14[2];
    /* 1c */ struct Picture *mPicture;
    /* 20 */ struct Picture *mBackPicture;
    /* 24 */ struct Unk020562d8Z *mWork;
    /* 28 */ s32 mIndex;
};

struct Unk020562d8Z {
    /* 00 */ s32 pad_00[14];
    /* 38 */ s32 mShapeCount;
};

struct MakeShapePieceWork {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[6];
    /* 1c */ struct Picture *mPicture;
    /* 20 */ struct Picture *mBackPicture;
    /* 24 */ s32 pad_24[1];
    /* 28 */ s32 mIndex;
};

struct Unk020564bcZ {
    /* 00 */ s32 pad_00[4];
    /* 10 */ BOOL mRemoveRequested;
    /* 14 */ s32 pad_14[8];
    /* 34 */ s32 mStateFrames;
    /* 38 */ s32 mShapeCount;
};

struct MakeShapeWork {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[6];
    /* 1c */ struct Picture *mLeftHandPicture;
    /* 20 */ struct Picture *mRightHandPicture;
    /* 24 */ struct Picture *mFoodPicture;
    /* 28 */ s32 pad_28[1];
    /* 2c */ s32 mTossCount;
    /* 30 */ s32 mState;
    /* 34 */ s32 mStateFrames;
    /* 38 */ s32 mShapeCount;
    /* 3c */ s32 mTouchStartX;
};

extern struct PictureFiles gGrateFontFiles;
extern void (*gMakeShapeNextScene)();
extern struct PictureFiles gMakeShapeSp10Files;

void GrateCreatePictures(void);
void GrateStart(void);
void GrateRelease(void);
void GrateLoad(void);
s32 GrateLoadScreen(void);
void GrateExit(void);
void GrateUpdate(void);
void GrateInit(void);
void AdvanceMakeShapePiece(void);
void MakeShapePieceInit(void);
void MakeShapeWaitEnd(void);
void MakeShapePlay(void);
void MakeShapeWaitStart(void);
