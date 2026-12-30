#pragma once

#include "types.h"
#include "touch_panel_calibration_and_sampling.h"
#include "wireless/wireless_session.h"
#include "system/touch.h"
#include "system/random_font_files_and_number_text.h"
#include "graphics/vram_pool.h"
#include "cooking/recipes_and_cooking_progress.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c9a8.h"

struct PictureFiles;
struct Picture;

struct CutParams {
    /* 00 */ s16 mClockFrameCount;
    /* 02 */ s16 mX;
    /* 04 */ s16 mY;
    /* 06 */ u16 mWidth;
    /* 08 */ u16 mHeight;
    /* 0a */ s16 mSecondX;
    /* 0c */ s16 mSecondY;
    /* 0e */ u16 mSecondWidth;
    /* 10 */ u16 mSecondHeight;
    /* 12 */ u16 mPaletteNumber;
    /* 14 */ u16 mSliceWidth;
    /* 16 */ u8 pad_16[0x2];
    /* 18 */ u16 mDistancePerCut;
    /* 1a */ u16 mUseRandomDistance;
    /* 1c */ u16 mCutLimit;
    /* 1e */ u16 mPieceOffsetY;
};

struct CutWork {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ u8 pad_04[0xc];
    /* 10 */ BOOL mRemoveRequested;
    /* 14 */ s32 pad_14[2];
    /* 1c */ struct Picture *mFoodPicture;
    /* 20 */ struct Picture *mSecondFoodPicture;
    /* 24 */ struct Picture *mCutterPicture;
    /* 28 */ struct Picture *mCutterShadowPicture;
    /* 2c */ struct Picture *mGripPicture;
    /* 30 */ s32 mDragDistance;
    /* 34 */ s32 mDistanceLimit;
    /* 38 */ s32 mNudgeY;
    /* 3c */ s32 mGripOffsetY;
    /* 40 */ s32 mDragState;
    /* 44 */ s32 mPrevTouchY;
    /* 48 */ s32 mCutCount;
    /* 4c */ s32 mStateFrames;
    /* 50 */ s32 mCutSoundDirection;
};

extern struct PictureFiles gCutFiles[3];
extern s32 gCutStageKinds[];
extern struct CutParams gCutStageParams[];
extern struct CutParams gCutKindParams[];
extern void (*gCutNextScene)();
extern s32 gCutKind;
extern struct CutParams *gCutParams;

void CutWaitEnd(void);
void CutSlice(void);
void CutPlay(void);
void CutWaitStart(void);
void CutCreatePictures(void);
void CutStart(void);
void CutRelease(void);
void CutLoad(void);
s32 CutLoadScreen(void);
void CutExit(void);
void CutUpdate(void);
void CutInit(void);
