#pragma once

#include "types.h"
#include "main/code_020194b8.h"
#include "main/code_0201c690.h"

struct PictureSource;
struct Task;
struct Unk02066014X;
struct Unk02066014Z;
struct Unk02066218Z;
struct Unk02066550Z;
struct Unk020666f8W;
struct Unk020666f8Y;
struct Unk020666f8Z;
struct Unk020667c8X;
struct Unk020667c8Y;
struct Unk020667c8Z;
struct Unk020668f4Z;
struct SpringRollWork;
struct Unk02066a10X;
struct PictureFiles;
struct Picture;

struct Unk02066014X {
    /* 00 */ s32 pad_00[10];
    /* 28 */ u16 mX;
    /* 2a */ u16 mY;
};

struct Unk02066014Z {
    /* 00 */ s32 pad_00[15];
    /* 3c */ s32 mState;
    /* 40 */ u16 mStep;
    /* 42 */ u8 pad_42[0x2];
    /* 44 */ u16 mPrevTouchY;
    /* 46 */ u16 mStateFrames;
};

struct Unk02066218Z {
    /* 00 */ s32 pad_00[12];
    /* 30 */ struct Picture *mWrapPicture;
    /* 34 */ s32 pad_34[2];
    /* 3c */ s32 mState;
    /* 40 */ u16 mStep;
    /* 42 */ u8 pad_42[0x2];
    /* 44 */ u16 mPrevTouchY;
    /* 46 */ u16 mStateFrames;
};

struct Unk02066550Z {
    /* 00 */ s32 pad_00[12];
    /* 30 */ struct Picture *mWrapPicture;
    /* 34 */ struct Picture *mFillingPicture;
    /* 38 */ s32 pad_38[1];
    /* 3c */ s32 mState;
    /* 40 */ u16 mStep;
    /* 42 */ u16 mPrevTouchX;
    /* 44 */ u8 pad_44[0x2];
    /* 46 */ u16 mStateFrames;
};

struct Unk020666f8W {
    /* 0 */ u16 mLeft;
    /* 2 */ u16 mTop;
    /* 4 */ u16 mRight;
    /* 6 */ u16 mBottom;
    /* 8 */ s32 pad_08[1];
};

struct Unk020666f8Y {
    /* 00 */ s32 pad_00[13];
    /* 34 */ struct Unk020666f8Z *mFillingPicture;
    /* 38 */ s32 pad_38[1];
    /* 3c */ s32 mState;
    /* 40 */ u8 pad_40[0x6];
    /* 46 */ u16 mStateFrames;
};

struct Unk020666f8Z {
    /* 00 */ u8 pad_00[0x1a];
    /* 1a */ u16 mAlpha;
};

struct Unk020667c8X {
    /* 00 */ s32 pad_00[7];
    /* 1c */ struct Unk020667c8Z *mWrapTasks[5];
    /* 30 */ struct Unk020667c8Y *mWrapPicture;
    /* 34 */ s32 pad_34[1];
    /* 38 */ s32 mDoneCount;
    /* 3c */ s32 mState;
    /* 40 */ u8 pad_40[0x6];
    /* 46 */ u16 mStateFrames;
};

struct Unk020667c8Y {
    /* 00 */ u8 pad_00[0x1a];
    /* 1a */ u16 mAlpha;
};

struct Unk020667c8Z {
    /* 00 */ s32 pad_00[7];
    /* 1c */ void *mPicture;
    /* 20 */ s32 pad_20[1];
    /* 24 */ s32 mHideRequested;
};

struct Unk020668f4Z {
    /* 00 */ s32 pad_00[4];
    /* 10 */ s32 mRemoveRequested;
    /* 14 */ s32 pad_14[9];
    /* 38 */ s32 mDoneCount;
    /* 3c */ u8 pad_3c[0xa];
    /* 46 */ u16 mStateFrames;
};

struct SpringRollWork {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[13];
    /* 38 */ s32 mDoneCount;
    /* 3c */ s32 mState;
    /* 40 */ u16 mStep;
    /* 42 */ u8 pad_42[0x4];
    /* 46 */ u16 mStateFrames;
};

struct Unk02066a10X {
    /* 00 */ s32 pad_00[7];
    /* 1c */ struct Task *mWrapTasks[5];
    /* 30 */ struct Picture *mWrapPicture;
    /* 34 */ struct Picture *mFillingPicture;
};

extern void (*gSpringRollStateFuncs[])(void);
extern void (*gSpringRollNextScene)();
extern struct PictureFiles gSpringRollKsp02Files;
extern struct PictureFiles gSpringRollFontFiles;

void AdvanceSpringRollDrawLine(void);
void AdvanceSpringRollFoldBottom(void);
void AdvanceSpringRollFoldTop(void);
void AdvanceSpringRollFoldRight(void);
void AdvanceSpringRollAddFilling(void);
void AdvanceSpringRollPlaceWrap(void);
void AdvanceSpringRollWrap(void);
void SpringRollWrapInit(void);
void SpringRollWaitEnd(void);
void SpringRollPlay(void);
void SpringRollWaitStart(void);
void SpringRollCreatePictures(void);
void SpringRollStart(void);
void SpringRollRelease(void);
void SpringRollLoad(void);
s32 SpringRollLoadScreen(void);
