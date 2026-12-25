#pragma once

#include "types.h"
#include "main/code_020194b8.h"
#include "main/code_0201c690.h"

struct Unk0205e5ccY;
struct Unk0205e5ccZ;
struct PeelVariantInfo;
struct PeelStripRect;
struct PeelStripOffset;
struct PeelWork;
struct Unk0205edb0Z;
struct Unk0205f0e4Z;
struct Unk0205f1b0Z;
struct PictureFiles;
struct Picture;
#define PEEL_DRAG_IDLE 0
#define PEEL_DRAG_HELD 1
#define PEEL_DRAG_PEELING 2

struct Unk0205e5ccY {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[6];
    /* 1c */ struct Unk0205e5ccZ *mFoodPicture;
    /* 20 */ s32 pad_20[14];
    /* 58 */ s32 mPeeledCount;
    /* 5c */ s32 mStateFrames;
    /* 60 */ s32 mFoodCount;
};

struct Unk0205e5ccZ {
    /* 0 */ u8 pad_00[0x6];
    /* 6 */ u16 mUnk_06;
    /* 8 */ u16 mUnk_08;
};

struct PeelStripOffset {
    /* 0 */ s16 mX;
    /* 2 */ s16 mY;
};

struct PeelStripRect {
    /* 0 */ s16 mLeft;
    /* 2 */ s16 mTop;
    /* 4 */ u16 mWidth;
    /* 6 */ u16 mHeight;
};

struct PeelVariantInfo {
    /* 00 */ struct PeelStripOffset mOffsets[5];
    /* 14 */ struct PeelStripRect mRects[5];
};

struct PeelWork {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[6];
    /* 1c */ struct Picture *mPictures[6];
    /* 34 */ struct Picture *mPeelerPicture;
    /* 38 */ s32 pad_38[1];
    /* 3c */ s32 mPeelRemaining[5];
    /* 50 */ u8 mDragState;
    /* 51 */ u8 mStripIndex;
    /* 52 */ u8 mAnimPlaying;
    /* 53 */ u8 pad_53[0x1];
    /* 54 */ s32 mPassCount;
};

struct Unk0205edb0Z {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[23];
    /* 60 */ s32 mFoodCount;
};

struct Unk0205f0e4Z {
    /* 00 */ s32 pad_00[4];
    /* 10 */ s32 mRemoveRequested;
    /* 14 */ s32 pad_14[7];
    /* 30 */ s32 mGrilledCount;
    /* 34 */ s32 mStateFrames;
    /* 38 */ s32 pad_38[2];
    /* 40 */ s32 mFoodCount;
};

struct Unk0205f1b0Z {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[14];
    /* 3c */ s32 mFinishedCount;
    /* 40 */ s32 mFoodCount;
};

extern struct PeelVariantInfo gPeelVariants[];
extern u8 gPeelBgPaletteName[];
extern struct PeelVariantInfo *gPeelVariant;
extern struct PictureFiles gPeelSp00Files;
extern struct PictureFiles gPeelSp10Files;
extern struct PictureFiles gPeelFontFiles;
extern void (*gCharcoalGrillNextScene)();

void AdvancePeelSlideOut(void);
void PeelPlay(void);
void PeelWaitStart(void);
void PeelCreatePictures(void);
void PeelStart(void);
void PeelRelease(void);
void PeelLoad(void);
s32 PeelLoadScreen(void);
void PeelExit(void);
void PeelUpdate(void);
void PeelInit(void);
void CharcoalGrillWaitEnd(void);
void CharcoalGrillPlay(void);
void CharcoalGrillWaitStart(void);
