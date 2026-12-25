#include "code_0207755c.h"
#include "code_020775bc.h"
#include "main/code_0202bb04.h"
#include "sprite_animation_control.h"

void func_0207755c(NNSG2dCellAnimation *a0) {
    NNSG2dAnimSequenceData *v1;
    NNSG2dAnimSequenceData *v2;

    if (((a0->mSpeed > 0) ^ a0->mReverse) != 0) {
        v1 = a0->mPAnimSequence;
        a0->mPCurrent = v1->mPAnmFrameArray + v1->mLoopStartFrameIdx;
    } else {
        v2 = a0->mPAnimSequence;
        a0->mPCurrent = v2->mPAnmFrameArray + v2->mNumFrames - 1;
    }
    a0->mCurrentTime = 0;
    NNS_G2dTickAnimCtrl(a0, 0);
}
