#pragma once

#include "types.h"
#include "cooking/recipes_and_cooking_progress.h"
#include "menu/step_select.h"
#include "menu/result.h"

struct Picture;
struct PourWork;
struct PictureFiles;

// Values of the mState of AdvancePourPot.
#define POUR_POT_STATE_SETUP 0
#define POUR_POT_STATE_INTRO 1
#define POUR_POT_STATE_PLAY 2
#define POUR_POT_STATE_GRADE 3
#define POUR_POT_STATE_WAIT_END 4
#define POUR_POT_STATE_DONE 0x63

// Values of the mState of AdvancePourPotControl.
#define POUR_POT_CONTROL_SETUP 0
#define POUR_POT_CONTROL_INTRO 1
#define POUR_POT_CONTROL_WAIT_GRAB 3
#define POUR_POT_CONTROL_POUR 4
#define POUR_POT_CONTROL_END 0x63

struct PourPotControlWork {
    /* 00 */ u8 pad_00[0x10];
    /* 10 */ BOOL mRemoveRequested;
    /* 14 */ u8 pad_14[0xc];
    /* 20 */ s32 mState;
    /* 24 */ u8 pad_24[0x8];
    /* 2c */ s32 mTouchStartX;
    /* 30 */ s32 mTouchStartY;
    /* 34 */ s32 mMidPieceCount;
    /* 38 */ s32 mPieceCount;
    /* 3c */ s32 mFlowFrames;
    /* 40 */ s32 mLevelFrames;
    /* 44 */ struct Picture *mPictures[10];
};

void AdvancePourPotControl(void);

extern s32 gPourPotRunning;
extern s32 gPourMidPieceCount;
extern void (*gPourPotNextScene)();
extern struct PictureFiles gPourPotFiles[5];

void StartPourPotControl(void);
void CreatePourPotPictures(struct PourWork *work);
void AdvancePourPot(void);
void PourPotLoad(void);
void PourPotLoadBg(void);
s32 PourPotInitDisplay(void);
void PourPotExit(void);
void PourPotUpdate(void);

struct TouchState {
    /* 00 */ u16 mX;
    /* 02 */ u16 mY;
    /* 04 */ u16 mTouch;
    /* 06 */ u16 mValidity;
    /* 08 */ u16 mPrevX;
    /* 0a */ u16 mPrevY;
    /* 0c */ u16 mPrevTouch;
    /* 0e */ u16 mPrevValidity;
    /* 10 */ u16 mPressedX;
    /* 12 */ u16 mPressedY;
    /* 14 */ u16 mPressed;
    /* 16 */ u16 mUnk_16;
};

extern s32 gPourPotRemaining;
extern s32 gPourPotScore;

void PourPotInit(void);
