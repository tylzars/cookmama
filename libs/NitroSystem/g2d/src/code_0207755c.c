#include "code_0207755c.h"
#include "code_020775bc.h"
#include "graphics/shapes_display_and_picture_setup.h"
#include "sprite_animation_control.h"

void NNS_G2dResetAnimCtrlState(NNSG2dCellAnimation *pAnimCtrl) {
    NNSG2dAnimSequenceData *forwardSequence;
    NNSG2dAnimSequenceData *backwardSequence;

    if (((pAnimCtrl->mSpeed > 0) ^ pAnimCtrl->mReverse) != 0) {
        forwardSequence = pAnimCtrl->mPAnimSequence;
        pAnimCtrl->mPCurrent = forwardSequence->mPAnmFrameArray + forwardSequence->mLoopStartFrameIdx;
    } else {
        backwardSequence = pAnimCtrl->mPAnimSequence;
        pAnimCtrl->mPCurrent = backwardSequence->mPAnmFrameArray + backwardSequence->mNumFrames - 1;
    }
    pAnimCtrl->mCurrentTime = 0;
    NNS_G2dTickAnimCtrl(pAnimCtrl, 0);
}
