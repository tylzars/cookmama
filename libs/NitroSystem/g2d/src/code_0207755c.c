#include "code_0207755c.h"
#include "code_020775bc.h"
#include "main/code_0202bb04.h"
#include "sprite_animation_control.h"

void NNS_G2dResetAnimCtrlState(NNSG2dCellAnimation *pAnimCtrl) {
    NNSG2dAnimSequenceData *v1;
    NNSG2dAnimSequenceData *v2;

    if (((pAnimCtrl->mSpeed > 0) ^ pAnimCtrl->mReverse) != 0) {
        v1 = pAnimCtrl->mPAnimSequence;
        pAnimCtrl->mPCurrent = v1->mPAnmFrameArray + v1->mLoopStartFrameIdx;
    } else {
        v2 = pAnimCtrl->mPAnimSequence;
        pAnimCtrl->mPCurrent = v2->mPAnmFrameArray + v2->mNumFrames - 1;
    }
    pAnimCtrl->mCurrentTime = 0;
    NNS_G2dTickAnimCtrl(pAnimCtrl, 0);
}
