#pragma once

#include "types.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c690.h"

struct Task;
struct Unk020654ecW;
struct Unk020654ecX;
struct Unk020654ecY;
struct Unk020654ecZ;
struct Unk0206565cZ;
struct Unk020656c4Y;
struct Unk020656c4Z;
struct Unk02065820Z;
struct Unk02065864Z;
struct SpringRollTrailWork;
struct Unk02065d74X;
struct Unk02065e78Z;
struct PictureFiles;
struct Picture;

struct Unk020654ecW {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[6];
    /* 1c */ struct Unk020654ecZ *mFirstPicture;
    /* 20 */ s32 pad_20[5];
    /* 34 */ struct Unk020654ecY *mLastPicture;
    /* 38 */ struct Unk020654ecX *mGuideTask;
    /* 3c */ s32 mState;
    /* 40 */ s32 pad_40[5];
    /* 54 */ s32 mDoneCount;
    /* 58 */ s32 mStateFrames;
    /* 5c */ s32 mRoundCount;
};

struct Unk020654ecX {
    /* 00 */ s32 pad_00[4];
    /* 10 */ s32 mRemoveRequested;
};

struct Unk020654ecY {
    /* 0 */ u8 pad_00[0x6];
    /* 6 */ u16 mX;
    /* 8 */ u16 mY;
};

struct Unk020654ecZ {
    /* 0 */ u8 pad_00[0x6];
    /* 6 */ s16 mX;
    /* 8 */ s16 mY;
};

struct Unk0206565cZ {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[14];
    /* 3c */ s32 mState;
    /* 40 */ s32 pad_40[1];
    /* 44 */ s32 mStep;
};

struct Unk020656c4Y {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[6];
    /* 1c */ struct Unk020656c4Z *mPictures[7];
    /* 38 */ struct Task *mGuideTask;
    /* 3c */ s32 pad_3c[7];
    /* 58 */ s32 mStateFrames;
};

struct Unk020656c4Z {
    /* 0 */ u8 pad_00[0x6];
    /* 6 */ u16 mX;
    /* 8 */ u16 mY;
};

struct Unk02065820Z {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[13];
    /* 38 */ struct Task *mGuideTask;
};

struct Unk02065864Z {
    /* 00 */ s32 pad_00[7];
    /* 1c */ struct Picture *mPictures[7];
};

struct SpringRollTrailWork {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[6];
    /* 1c */ struct Picture *mPicture;
    /* 20 */ s32 pad_20[2];
    /* 28 */ u16 mX;
    /* 2a */ u16 mY;
};

struct Unk02065d74X {
    /* 00 */ s32 pad_00[12];
    /* 30 */ struct Picture *mWrapPicture;
    /* 34 */ struct Picture *mFillingPicture;
    /* 38 */ s32 mDoneCount;
    /* 3c */ s32 mState;
    /* 40 */ u16 mStep;
    /* 42 */ u8 pad_42[0x4];
    /* 46 */ u16 mStateFrames;
};

struct Unk02065e78Z {
    /* 00 */ s32 pad_00[12];
    /* 30 */ struct Picture *mWrapPicture;
    /* 34 */ s32 pad_34[2];
    /* 3c */ s32 mState;
    /* 40 */ u16 mStep;
    /* 42 */ u16 mPrevTouchX;
    /* 44 */ u8 pad_44[0x2];
    /* 46 */ u16 mStateFrames;
};

extern void (*gPeelShrimpStateFuncs[])(void);
extern u8 gPeelShrimpBgPaletteName[];
extern struct PictureFiles gPeelShrimpFontFiles;
extern struct PictureFiles gSpringRollSp00Files;

void AdvancePeelShrimpSlideOut(void);
void PeelShrimpPlay(void);
void AdvancePeelShrimpSlideIn(void);
void PeelShrimpWaitStart(void);
void PeelShrimpCreatePictures(void);
void PeelShrimpStart(void);
void PeelShrimpRelease(void);
void PeelShrimpLoad(void);
s32 PeelShrimpLoadScreen(void);
void PeelShrimpExit(void);
void PeelShrimpUpdate(void);
void PeelShrimpInit(void);
void AdvanceSpringRollTrail(void);
void SpringRollTrailInit(void);
void NopSpringRollState(void);
void AdvanceSpringRollSlideOut(void);
void AdvanceSpringRollFoldOver(void);
