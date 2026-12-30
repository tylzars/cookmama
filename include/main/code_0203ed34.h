#pragma once

#include "types.h"
#include "main/code_02031a8c.h"
#include "main/code_020323fc.h"
#include "cooking/recipes_and_cooking_progress.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c9a8.h"

struct PictureFiles;
struct Picture;

#define TOSS_PAN_SWITCHED_ON 1
#define TOSS_PAN_GROW_DONE 2
#define TOSS_PAN_FRIED 4
#define TOSS_PAN_SERVE_SLID 0x20
#define TOSS_PAN_SERVE_TIPPED 0x40
#define TOSS_PAN_ON_TARGET 0x100
#define TOSS_PAN_MISSED 0x200
#define TOSS_PAN_BURNT 0x800
#define TOSS_PAN_RAISED 0x1000
#define TOSS_PAN_DRAGGING 0x2000

struct TossPanPictures {
    /* 00 */ struct Picture *mPictures[10];
    /* 28 */ struct Picture *mPanPicture;
    /* 2c */ u8 pad_2c[0x28];
    /* 54 */ struct Picture *mSwitchPicture;
    /* 58 */ struct Picture *mFryFadePicture;
    /* 5c */ struct Picture *mSwitchFrontPicture;
    /* 60 */ struct Picture *mFoodPicture;
    /* 64 */ struct Picture *mUnk_64;
    /* 68 */ struct Picture *mUnk_68;
    /* 6c */ struct Picture *mUnk_6c;
    /* 70 */ struct Picture *mUnk_70;
    /* 74 */ struct Picture *mUnk_74;
    /* 78 */ struct Picture *mUnk_78;
    /* 7c */ struct Picture *mUnk_7c;
    /* 80 */ struct Picture *mUnk_80;
    /* 84 */ struct Picture *mUnk_84;
    /* 88 */ struct Picture *mUnk_88;
};

struct TossPanWork {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[3];
    /* 10 */ BOOL mRemoveRequested;
    /* 14 */ s32 pad_14[4];
    /* 24 */ s32 mFlags;
    /* 28 */ s16 mStateFrames;
    /* 2a */ s16 mShakeCount;
    /* 2c */ s16 mNoShakeCount;
    /* 2e */ s16 mPieceCount;
    /* 30 */ s16 mSlideXPerFrame;
};

extern s16 gTossPanPieceOffsetY[];
extern struct TossPanPictures gTossPanPictures;
extern struct PictureFiles gTossPanFiles[5];

void TossPanUpdateEffects(void);
BOOL TossPanIsInPan(s32 xPos, s32 yPos);
void TossPanWaitEnd(void);
void TossPanDropFood(void);
void TossPanServe(void);
void TossPanPlay(void);
void TossPanCreatePictures(void);
s32 TossPanPrintTitle(void);
void TossPanWaitStart(void);
void TossPanStart(void);
void TossPanRelease(void);
void TossPanLoad(void);
s32 TossPanLoadScreen(void);
void TossPanExit(void);
void TossPanInit(void);
