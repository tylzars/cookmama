#pragma once

#include "types.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c9a8.h"
#include "cooking/recipes_and_cooking_progress.h"

struct Picture;
struct MakeShapeWork;
struct MakeShapePieceWork;
struct PictureFiles;

#define MAKE_SHAPE_WAIT_GRAB 0
#define MAKE_SHAPE_SWIPE 1
#define MAKE_SHAPE_THROW 2
#define MAKE_SHAPE_IN_AIR 3
#define MAKE_SHAPE_CATCH 4
#define MAKE_SHAPE_FINISH 5

struct MakeShapePieceWork {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[3];
    /* 10 */ BOOL mRemoveRequested;
    /* 14 */ s32 pad_14[2];
    /* 1c */ struct Picture *mPicture;
    /* 20 */ struct Picture *mBackPicture;
    /* 24 */ struct MakeShapeWork *mWork;
    /* 28 */ s32 mIndex;
};

struct MakeShapeWork {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[3];
    /* 10 */ BOOL mRemoveRequested;
    /* 14 */ s32 pad_14[2];
    /* 1c */ struct Picture *mLeftHandPicture;
    /* 20 */ struct Picture *mRightHandPicture;
    /* 24 */ struct Picture *mFoodPicture;
    /* 28 */ struct Picture *mBackPicture;
    /* 2c */ s32 mTossCount;
    /* 30 */ s32 mState;
    /* 34 */ s32 mStateFrames;
    /* 38 */ s32 mShapeCount;
    /* 3c */ s32 mTouchStartX;
};

extern void (*gMakeShapeNextScene)();
extern struct PictureFiles gMakeShapeFiles[4];

void MakeShapeWaitStart(void);
void MakeShapePlay(void);
void MakeShapeWaitEnd(void);
void MakeShapePieceInit(void);
void AdvanceMakeShapePiece(void);
void MakeShapeCreatePictures(void);
void MakeShapeStart(void);
void MakeShapeRelease(void);
void MakeShapeLoad(void);
s32 MakeShapeLoadScreen(void);
void MakeShapeExit(void);
void MakeShapeUpdate(void);
void MakeShapeInit(void);
