#pragma once

#include "types.h"
#include "main/code_020194b8.h"
#include "main/code_0201c690.h"

struct PictureFileNames;
struct SandwichDropWork;
struct SandwichWork;
struct PanFryEggDropWork;
struct PictureFiles;
struct Unk0210bc6c;
struct PanFryEggPictures;

#define SANDWICH_FLAG_LANDED 4
#define SANDWICH_KIND_THICK 5
#define SANDWICH_MAX_THICK 4
#define SANDWICH_MAX_LAYERS 0x14
#define SANDWICH_BUTTON_REMOVE 6
#define PANFRYEGG_FLAG_FINISHED 1
#define PANFRYEGG_FLAG_MISTAKE 2
#define PANFRYEGG_FLAG_THROWN 4
#define PANFRYEGG_FLAG_RAISED 8
#define PANFRYEGG_FLAG_GRABBED 0x10
#define PANFRYEGG_FLAG_SHORT_TOSS 0x20
#define PANFRYEGG_FLAG_ADD_DUE 0x80
#define PANFRYEGG_FLAG_TOSSING 0x100
#define PANFRYEGG_FLAG_DRAG_HELD 0x200
#define PANFRYEGG_FLAG_HAS_FOOD 0x800
#define PANFRYEGG_FLAG_DRAGS_ON 0x2000
#define PANFRYEGG_FLAG_DRAGGED_DOWN 0x4000
#define PANFRYEGG_FLAG_DRAGGED_UP 0x8000
#define PANFRYEGG_PRESS_ADD 1
#define PANFRYEGG_PRESS_FOOD 2
#define PANFRYEGG_NOTE_HIT 1
#define PANFRYEGG_NOTE_PASSED 2
struct SandwichDropWork {
    /* 00 */ s32 pad_00[7];
    /* 1c */ u16 mLayerIndex;
    /* 1e */ u16 mTargetY;
    /* 20 */ s16 *mDroppingCount;
    /* 24 */ s32 *mFlags;
};

struct SandwichWork {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[8];
    /* 24 */ s32 mFlags;
    /* 28 */ s32 mLandedFrames;
    /* 2c */ s16 mLayerCount;
    /* 2e */ s16 mLayerKinds[20];
    /* 56 */ s16 mStackHeight;
    /* 58 */ s16 mThickLayerCount;
    /* 5a */ s16 mDroppingCount;
};

struct PanFryEggDropWork {
    /* 00 */ s32 pad_00[4];
    /* 10 */ s32 mRemoveRequested;
    /* 14 */ s32 pad_14[4];
    /* 24 */ s32 *mFlags;
    /* 28 */ s16 mLandAnimStarted;
    /* 2a */ u8 pad_2a[0x2];
    /* 2c */ s16 mHasLandAnim;
    /* 2e */ u8 pad_2e[0x2];
    /* 30 */ s16 *mHeatLevel;
};

struct PanFryEggPictures {
    /* 000 */ struct Unk0210bc6c *mPictures[1];
    /* 004 */ struct Unk0210bc6c *mPanPicture;
    /* 008 */ struct Unk0210bc6c *mJudgePicture;
    /* 00c */ struct Unk0210bc6c *mTargetPicture;
    /* 010 */ u8 pad_10[0xa0];
    /* 0b0 */ struct Unk0210bc6c *mUnk_b0;
    /* 0b4 */ struct Unk0210bc6c *mUnk_b4;
    /* 0b8 */ u8 pad_b8[0x18];
    /* 0d0 */ struct Unk0210bc6c *mHandlePicture;
    /* 0d4 */ struct Unk0210bc6c *mHeatLowerLeft;
    /* 0d8 */ struct Unk0210bc6c *mHeatLowerRight;
    /* 0dc */ struct Unk0210bc6c *mHeatOuterLeft;
    /* 0e0 */ struct Unk0210bc6c *mHeatOuterRight;
    /* 0e4 */ struct Unk0210bc6c *mHeatUpperLeft;
    /* 0e8 */ struct Unk0210bc6c *mHeatUpperRight;
    /* 0ec */ struct Unk0210bc6c *mHeatMiddleLeft;
    /* 0f0 */ struct Unk0210bc6c *mHeatMiddleRight;
    /* 0f4 */ struct Unk0210bc6c *mTossGuidePicture;
    /* 0f8 */ struct Unk0210bc6c *mHeatTrackPicture;
    /* 0fc */ struct Unk0210bc6c *mHeatKnobPicture;
    /* 100 */ struct Unk0210bc6c *mDropPicture;
    /* 104 */ struct Unk0210bc6c *mDragPicture;
    /* 108 */ struct Unk0210bc6c *mDropSourcePicture;
    /* 10c */ struct Unk0210bc6c *mWrongHeatPicture;
};

extern struct PictureFiles gSandwichKsp02Files;
extern struct PictureFiles gSandwichMainFontFiles;
extern struct PictureFiles gSandwichFontFiles;
extern struct PanFryEggPictures gPanFryEggPictures;

void SandwichPlay(void);
void SandwichCreatePictures(void);
s32 SandwichPrintTitle(void);
void SandwichWaitStart(void);
void SandwichStart(void);
void SandwichLoad(void);
s32 SandwichLoadScreen(void);
void SandwichExit(void);
void SandwichInit(void);
void PanFryEggWaitEnd(void);
void AdvancePanFryEggDrop(void);
void PanFryEggThrowPan(void);
