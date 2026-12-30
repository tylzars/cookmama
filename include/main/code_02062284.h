#pragma once

#include "types.h"
#include "cell_data_unpack.h"
#include "main/code_0201a04c.h"
#include "cooking/recipes_and_cooking_progress.h"

#define PEEL_POTATO_STATE_PLACE 0
#define PEEL_POTATO_STATE_PEEL 1
#define PEEL_POTATO_STATE_PEELED 2
#define PEEL_POTATO_STATE_BURNED 3

struct Picture;
struct PictureFiles;

struct PeelPotatoPuffWork {
    /* 00 */ s32 pad_00[4];
    /* 10 */ BOOL mRemoveRequested;
    /* 14 */ s32 pad_14[2];
    /* 1c */ struct Picture *mPicture;
    /* 20 */ s32 mStateFrames;
};

struct PeelPotatoWork {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[3];
    /* 10 */ BOOL mRemoveRequested;
    /* 14 */ s32 pad_14[2];
    /* 1c */ struct Picture *mPictures[11];
    /* 48 */ s32 mGrabbedHandle;
    /* 4c */ s32 mPeeledBits;
    /* 50 */ s32 mGripOffsetX;
    /* 54 */ s32 mGripOffsetY;
    /* 58 */ s32 mGrabX;
    /* 5c */ s32 mGrabY;
    /* 60 */ s32 mPeeledCount;
    /* 64 */ s32 mBurnedCount;
    /* 68 */ s32 mState;
    /* 6c */ s32 mStateFrames;
};

extern s32 gPeelPotatoStageFrameCount;
extern struct PictureFiles gPeelPotatoFiles[5];
extern void (*gPeelPotatoStateFuncs[])(void);
extern void (*gPeelPotatoNextScene)();

void AdvancePeelPotatoPuff(void);
void PeelPotatoAddPuffs(s32 signedIndex);
void PeelPotatoAddStagePuffs(s32 frames);
void AdvancePeelPotatoBurned(void);
void AdvancePeelPotatoPeeled(void);
void AdvancePeelPotatoPeel(void);
void AdvancePeelPotatoPlace(void);
void PeelPotatoWaitEnd(void);
void PeelPotatoPlay(void);
void PeelPotatoWaitStart(void);
void PeelPotatoCreatePictures(void);
void PeelPotatoStart(void);
void PeelPotatoRelease(void);
void PeelPotatoLoad(void);
s32 PeelPotatoLoadScreen(void);
void PeelPotatoExit(void);
void PeelPotatoUpdate(void);
void PeelPotatoInit(void);
