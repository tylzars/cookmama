#include "animation_controller_state_reset.h"
#include "animation_controller_frame_playback.h"
#include "graphics/shapes_display_and_picture_setup.h"
#include "animation_controller_bind.h"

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
