#pragma once

#include "types.h"
#include "animation_data_unpack.h"
#include "cell_data_unpack.h"
#include "main/code_020194b8.h"

#define PICTURE_SCALED 1
#define PICTURE_ROTATED 2
#define PICTURE_FREE 4
#define PICTURE_SUB_OBJ_MODE 8
#define PICTURE_FLIP_X 0x10
#define PICTURE_FLIP_Y 0x20
#define PICTURE_FREE_AT_END 0x40
#define PICTURE_CELL_BOUNDS 0x80
#define PICTURE_ANIM_PAUSED 0x100
#define PICTURE_HIDDEN 0x200
#define PICTURE_KEEP_LOOK 0x800

#define PICTURE_KIND_3D_CELL 1
#define PICTURE_KIND_3D_IMAGE 2
#define PICTURE_KIND_MAIN 3
#define PICTURE_KIND_SUB 4

struct StepPickEffectWork;
struct CheerBubbleWork;
struct BackButtonWork;
struct ImageQuad;
struct Unk0202beb4;
struct Unk0207754c;
struct Unk020775bc;
struct Unk02077834;
struct Unk020788f8;
struct PictureFiles;
struct Picture;

struct StepPickEffectWork {
    /* 00 */ s32 pad_00[4];
    /* 10 */ BOOL mRemoveRequested;
    /* 14 */ s32 pad_14[2];
    /* 1c */ s32 mStateFrames;
    /* 20 */ s32 mState;
    /* 24 */ s32 pad_24[3];
    /* 30 */ struct Picture *mFrontPicture;
    /* 34 */ struct Picture *mMiddlePicture;
    /* 38 */ struct Picture *mBackPicture;
};

struct CheerBubbleWork {
    /* 00 */ s32 pad_00[4];
    /* 10 */ BOOL mRemoveRequested;
    /* 14 */ s32 pad_14[2];
    /* 1c */ s32 mStateFrames;
    /* 20 */ s32 mState;
    /* 24 */ s32 mTextSlot;
    /* 28 */ s32 mShownCheerRequest;
    /* 2c */ s32 pad_2c[5];
    /* 40 */ struct Picture *mPicture;
};

struct BackButtonWork {
    /* 00 */ s32 pad_00[7];
    /* 1c */ s32 mStateFrames;
    /* 20 */ s32 mState;
    /* 24 */ s32 pad_24[1];
    /* 28 */ s32 mPopDelay;
    /* 2c */ void (*mNextSceneFunc)();
    /* 30 */ struct Picture *mPicture;
};

struct Unk0202beb4 {
    /* 0 */ u8 pad_00[0x4];
    /* 4 */ u16 mUnk_04;
};

struct Unk020775bc {
    /* 0 */ s32 mUnk_00;
    /* 4 */ s32 mUnk_04;
    /* 8 */ void (*mUnk_08)();
    /* c */ u16 mUnk_0c;
    /* e */ u8 pad_0e[0x2];
};

struct Unk020788f8 {
    /* 00 */ s32 mUnk_00;
    /* 04 */ s32 mUnk_04;
    /* 08 */ s32 mUnk_08;
    /* 0c */ s16 mUnk_0c;
    /* 0e */ s16 mUnk_0e;
    /* 10 */ u16 mUnk_10;
    /* 12 */ u16 mUnk_12;
    /* 14 */ u8 pad_14[0x8];
};

struct Unk0207754c {
    /* 00 */ u32 mUnk_00;
    /* 04 */ s32 mUnk_04;
    /* 08 */ s32 mUnk_08;
    /* 0c */ s32 mUnk_0c;
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 mUnk_14;
    /* 18 */ struct Unk02077834 *mUnk_18;
    /* 1c */ struct Unk020775bc mUnk_1c;
    /* 2c */ NNSG2dCellDataWithBR *mUnk_2c;
    /* 30 */ s32 mUnk_30;
    /* 34 */ s32 mUnk_34;
    /* 38 */ struct Unk020788f8 mUnk_38;
};

struct Unk02077834 {
    /* 0 */ u16 mUnk_00;
    /* 2 */ u16 mUnk_02;
    /* 4 */ u8 pad_04[0x4];
    /* 8 */ s32 mUnk_08;
    /* c */ struct Unk0202beb4 *mUnk_0c;
};

struct Picture {
    /* 00 */ s32 mKind;
    /* 04 */ u16 mFlags;
    /* 06 */ s16 mX;
    /* 08 */ s16 mY;
    /* 0a */ s16 mPriority;
    /* 0c */ u16 mScaleX;
    /* 0e */ u16 mScaleY;
    /* 10 */ u16 mAngle;
    /* 12 */ u8 pad_12[0x2];
    /* 14 */ u16 mWidth;
    /* 16 */ u16 mHeight;
    /* 18 */ u16 mImageIndex;
    /* 1a */ u16 mAlpha;
    /* 1c */ u16 mColor;
    /* 1e */ u8 pad_1e[0x2];
    /* 20 */ struct PictureFiles *mFiles;
    /* 24 */ struct ImageQuad *mQuad;
    /* 28 */ struct Unk0207754c *mCellAnim;
};

extern s32 gRecipeChangePick;
extern s32 gStepCheerRequest;
// Values of gStepSelectState.
#define STEP_SELECT_LOADING -1
#define STEP_SELECT_READY 0
#define STEP_SELECT_LEAVING 2
#define STEP_SELECT_PICKED 1
extern s32 gStepSelectState;
extern void (*gStepSelectNextScene)();
extern struct PictureFiles gStepSelectFiles;
extern struct PictureFiles gCheerBubbleFiles;
extern struct PictureFiles gStepSelectSubFontFiles;

void AdvanceStepPickEffect(void);
void PrintStepCheer(struct CheerBubbleWork *work);
void AdvanceCheerBubble(void);
void AdvanceBackButton(void);
