#pragma once

#include "types.h"
#include "main/code_0201803c.h"
#include "main/code_02018efc.h"
#include "main/code_02018d50.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c9a8.h"

struct PictureSource;
struct Unk02057b18X;
struct Picture;

struct Unk02057b18X {
    /* 00 */ s32 pad_00[7];
    /* 1c */ struct Picture *mPictures[1];
    /* 20 */ struct Picture *mStrokePicture;
    /* 24 */ s32 pad_24[17];
    /* 68 */ s32 mStrokeCount;
    /* 6c */ u16 mDragState;
    /* 6e */ u8 pad_6e[0x2];
    /* 70 */ s32 mPrevTouchX;
    /* 74 */ s32 mPrevTouchY;
    /* 78 */ s32 mTouchStartX;
    /* 7c */ s32 mTouchStartY;
    /* 80 */ s32 mStateFrames;
};

extern struct PictureFiles gDrawSauceFontFiles;

void DrawSauceStart(void);
void DrawSauceRelease(void);
void DrawSauceLoad(void);
s32 DrawSauceLoadScreen(void);
void DrawSauceExit(void);
void DrawSauceUpdate(void);
void DrawSauceInit(void);
BOOL AdvanceKneadLastStrokeWait(void);
BOOL AdvanceKneadStrokeDownLeft(void);
BOOL AdvanceKneadStrokeDownRight(void);
