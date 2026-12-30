#pragma once

#include "types.h"
#include "cell_data_lookup.h"
#include "animation_sequence_lookup.h"

typedef struct NNSG2dSRTControl {
    /* 00 */ u32 mType;
    /* 04 */ s32 mScaleX;
    /* 08 */ s32 mScaleY;
    /* 0c */ s16 mTransX;
    /* 0e */ s16 mTransY;
    /* 10 */ u16 mRotZ;
    /* 12 */ u16 mSRTEnableFlag;
    /* 14 */ u8 mUnk_14[8];
} NNSG2dSRTControl;

typedef void (*NNSG2dAnmCallBackPtr)(u32 data, s32 currentFrame);

typedef struct NNSG2dCallBackFunctor {
    /* 00 */ u32 mType;
    /* 04 */ u32 mParam;
    /* 08 */ NNSG2dAnmCallBackPtr mFunc;
    /* 0c */ u16 mFrameIdx;
} NNSG2dCallBackFunctor;

typedef struct NNSG2dCellAnimation {
    /* 00 */ NNSG2dAnimFrameData *mPCurrent;
    /* 04 */ u32 mReverse;
    /* 08 */ u32 mActive;
    /* 0c */ s32 mCurrentTime;
    /* 10 */ s32 mSpeed;
    /* 14 */ u32 mOverriddenPlayMode;
    /* 18 */ NNSG2dAnimSequenceData *mPAnimSequence;
    /* 1c */ NNSG2dCallBackFunctor mCallbackFunctor;
    /* 2c */ NNSG2dCellDataWithBR *mPCurrentCell;
    /* 30 */ NNSG2dCellDataBank *mPCellDataBank;
    /* 34 */ s32 mCellTransferStateHandle;
    /* 38 */ NNSG2dSRTControl mSrtCtrl;
} NNSG2dCellAnimation;

void NNS_G2dBindAnimCtrl(NNSG2dCellAnimation *pAnimCtrl, NNSG2dAnimSequenceData *pAnimSequence);
