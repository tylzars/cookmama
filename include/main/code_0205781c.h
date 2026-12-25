#pragma once

#include "types.h"
#include "main/code_020187d8.h"
#include "main/code_0201c690.h"

struct PictureSource;
struct Unk02057ae0Z;
struct Unk02057b18X;
struct Unk02057b18Z;
struct Picture;

struct Unk02057ae0Z {
    /* 00 */ s32 pad_00[27];
    /* 6c */ u16 mDragState;
    /* 6e */ u8 pad_6e[0x12];
    /* 80 */ s32 mStateFrames;
};

struct Unk02057b18X {
    /* 00 */ s32 pad_00[7];
    /* 1c */ struct Unk02057b18Z *mPictures[1];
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

struct Unk02057b18Z {
    /* 0 */ u8 pad_00[0x6];
    /* 6 */ s16 mX;
    /* 8 */ s16 mY;
    /* a */ u8 pad_0a[0x2];
    /* c */ u16 mScaleX;
    /* e */ u16 mScaleY;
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
