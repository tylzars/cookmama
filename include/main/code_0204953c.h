#pragma once

#include "types.h"
#include "cooking/recipes_and_cooking_progress.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c9a8.h"

struct SandwichDropWork;
struct SandwichWork;
struct PictureFiles;
struct Picture;
struct SandwichPictures;

#define SANDWICH_FLAG_LANDED 4
#define SANDWICH_KIND_THICK 5
#define SANDWICH_MAX_THICK 4
#define SANDWICH_MAX_LAYERS 0x14
#define SANDWICH_BUTTON_REMOVE 6

struct SandwichPictures {
    /* 00 */ struct Picture *mLayerPictures[20];
    /* 50 */ struct Picture *mUnk_50;
    /* 54 */ struct Picture *mFinishPicture;
};

struct SandwichDropWork {
    /* 00 */ s32 pad_00[4];
    /* 10 */ BOOL mRemoveRequested;
    /* 14 */ s32 pad_14[2];
    /* 1c */ s16 mLayerIndex;
    /* 1e */ s16 mTargetY;
    /* 20 */ s16 *mDroppingCount;
    /* 24 */ s32 *mFlags;
};

struct SandwichWork {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[3];
    /* 10 */ BOOL mRemoveRequested;
    /* 14 */ s32 pad_14[4];
    /* 24 */ s32 mFlags;
    /* 28 */ s32 mLandedFrames;
    /* 2c */ s16 mLayerCount;
    /* 2e */ s16 mLayerKinds[20];
    /* 56 */ s16 mStackHeight;
    /* 58 */ s16 mThickLayerCount;
    /* 5a */ s16 mDroppingCount;
};

extern struct SandwichPictures gSandwichPictures;
extern struct PictureFiles gSandwichFiles[4];

void AdvanceSandwichDrop(void);
void SandwichWaitEnd(void);
void SandwichReleaseFixings(void);
void SandwichPlay(void);
void SandwichCreatePictures(void);
s32 SandwichPrintTitle(void);
void SandwichWaitStart(void);
void SandwichStart(void);
void SandwichLoad(void);
s32 SandwichLoadScreen(void);
void SandwichExit(void);
void SandwichInit(void);
