#pragma once

#include "types.h"
#include "main/code_02018efc.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c9a8.h"

#define DRAW_SAUCE_DOT_FLAG 0x2000
struct Unk02056b40Y;
struct Unk02056c6cZ;
struct DrawSauceWork;
struct PictureFiles;
struct Picture;
struct DrawSaucePoint;

struct Unk02056b40Y {
    /* 00 */ s32 pad_00[7];
    /* 1c */ struct Picture *mLeftHandPicture;
    /* 20 */ struct Picture *mRightHandPicture;
    /* 24 */ struct Picture *mFoodPicture;
    /* 28 */ struct Picture *mBackPicture;
};

struct Unk02056c6cZ {
    /* 00 */ s32 pad_00[9];
    /* 24 */ void (**mWork)();
    /* 28 */ s32 mIndex;
};

struct DrawSauceWork {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[3];
    /* 10 */ BOOL mRemoveRequested;
    /* 14 */ s32 pad_14[2];
    /* 1c */ struct Picture *mSaucePicture;
    /* 20 */ struct Picture *mFinishPicture;
    /* 24 */ BOOL mDrawing;
    /* 28 */ u16 mPrevTouchX;
    /* 2a */ u16 mPrevTouchY;
    /* 2c */ s32 mDotCount;
    /* 30 */ s32 mResultRecorded;
    /* 34 */ s32 mSoundFrames;
};

struct DrawSaucePoint {
    /* 0 */ u16 mX;
    /* 2 */ u16 mY;
};

extern struct PictureFiles gMakeShapeSp00Files;
extern struct PictureFiles gMakeShapeKsp01Files;
extern struct PictureFiles gMakeShapeFontFiles;
extern void (*gDrawSauceNextScene)();
extern struct DrawSaucePoint *gDrawSauceDots;
extern struct PictureFiles gDrawSauceSp00Files;

void MakeShapeCreatePictures(void);
void MakeShapeStart(void);
void MakeShapeRelease(void);
void MakeShapeLoad(void);
s32 MakeShapeLoadScreen(void);
void MakeShapeExit(void);
void MakeShapeUpdate(void);
void MakeShapeInit(void);
void DrawSauceReleaseDrawing(void);
void DrawSauceAddDot(s32 x, s32 y);
void DrawSauceWaitEnd(void);
BOOL DrawSauceIsSpotBlocked(s32 spotX, s32 spotY);
void DrawSaucePlay(void);
void DrawSauceWaitStart(void);
void DrawSauceCreatePictures(void);
