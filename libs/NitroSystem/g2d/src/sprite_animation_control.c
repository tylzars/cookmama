#include "sprite_animation_control.h"

void NNS_G2dResetAnimCtrlState(NNSG2dCellAnimation *pAnimCtrl);

void NNS_G2dBindAnimCtrl(NNSG2dCellAnimation *pAnimCtrl, NNSG2dAnimSequenceData *pAnimSequence) {
    pAnimCtrl->mPAnimSequence = pAnimSequence;
    NNS_G2dResetAnimCtrlState(pAnimCtrl);
}
