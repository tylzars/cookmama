#pragma once

#include "types.h"
#include "cooking/recipes_and_cooking_progress.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c9a8.h"

#define DRAW_SAUCE_DOT_FLAG 0x2000

struct Picture;

struct DrawSaucePoint {
    /* 0 */ u16 mX;
    /* 2 */ u16 mY;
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

extern struct PictureFiles gDrawSauceFontFiles;
extern void (*gDrawSauceNextScene)();
extern struct DrawSaucePoint *gDrawSauceDots;
extern struct PictureFiles gDrawSauceSp00Files;

void DrawSauceCreatePictures(void);
void DrawSauceWaitStart(void);
void DrawSaucePlay(void);
BOOL DrawSauceIsSpotBlocked(s32 spotX, s32 spotY);
void DrawSauceWaitEnd(void);
void DrawSauceAddDot(s32 x, s32 y);
void DrawSauceReleaseDrawing(void);
void DrawSauceStart(void);
void DrawSauceRelease(void);
void DrawSauceLoad(void);
s32 DrawSauceLoadScreen(void);
void DrawSauceExit(void);
void DrawSauceUpdate(void);
void DrawSauceInit(void);
