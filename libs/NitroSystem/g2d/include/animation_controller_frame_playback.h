#pragma once

#include "types.h"
#include "animation_sequence_lookup.h"
#include "animation_controller_bind.h"

// Whole number to fixed-point and back (12 fraction bits).
#define TO_FIXED12(x) ((x) << 12)

#define MUL_FIXED12_ROUNDED(a, b) ((s32) (((s64) (a) * (b) + 0x800) >> 12))

// Values of NNSG2dAnimSequenceData.mPlayMode and NNSG2dCellAnimation.mOverriddenPlayMode; 0 in mOverriddenPlayMode
// means use the sequence's mPlayMode. The ping-pong modes turn around after the last frame and end or loop only back at
// the loop start frame.
#define CELL_ANIM_PLAY_FROM_SEQUENCE 0

#define CELL_ANIM_PLAY_REPEAT 2

#define CELL_ANIM_PLAY_BOUNCE_ONCE 3

#define CELL_ANIM_PLAY_BOUNCE_REPEAT 4

// Values of NNSG2dCallBackFunctor.mType: when mFunc is called.
#define CELL_ANIM_CALLBACK_OFF 0

#define CELL_ANIM_CALLBACK_ON_END 1

#define CELL_ANIM_CALLBACK_ON_FRAME_INDEX 2

#define CELL_ANIM_CALLBACK_EACH_FRAME 3

static inline void CallbackFuncHandling_(const NNSG2dCellAnimation *pAnimCtrl, u16 currentFrameIdx) {
    switch (pAnimCtrl->mCallbackFunctor.mType) {
        case CELL_ANIM_CALLBACK_ON_FRAME_INDEX:
            if (currentFrameIdx == pAnimCtrl->mCallbackFunctor.mFrameIdx) {
                pAnimCtrl->mCallbackFunctor.mFunc(pAnimCtrl->mCallbackFunctor.mParam, currentFrameIdx);
            }
            break;
        case CELL_ANIM_CALLBACK_EACH_FRAME:
            pAnimCtrl->mCallbackFunctor.mFunc(pAnimCtrl->mCallbackFunctor.mParam, currentFrameIdx);
            break;
    }
}

static inline u32 ShouldAnmCtrlMoveNext_(NNSG2dCellAnimation *pAnimCtrl) {
    if (pAnimCtrl->mActive != 0 && pAnimCtrl->mCurrentTime >= TO_FIXED12(pAnimCtrl->mPCurrent->mFrames)) {
        return 1;
    }
    return 0;
}

void NNS_G2dInitAnimCallBackFunctor(NNSG2dCallBackFunctor *pCallBack);
void NNS_G2dInitAnimCtrl(NNSG2dCellAnimation *pAnimCtrl);
u16 NNS_G2dGetAnimCtrlCurrentFrame(const NNSG2dCellAnimation *pAnimCtrl);
u32 NNS_G2dSetAnimCtrlCurrentFrame(NNSG2dCellAnimation *pAnimCtrl, u32 index);
u32 NNS_G2dTickAnimCtrl(NNSG2dCellAnimation *pAnimCtrl, s32 frames);
NNSG2dAnimDataSRT *NNS_G2dGetAnimCtrlCurrentElement(NNSG2dCellAnimation *pAnimCtrl);
u32 SetAnimCtrlCurrentFrameImpl_(NNSG2dCellAnimation *pAnimCtrl, u32 index);
void SequenceEdgeHandle_(NNSG2dCellAnimation *pAnimCtrl);
