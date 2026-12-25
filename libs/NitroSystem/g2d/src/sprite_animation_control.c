#include "sprite_animation_control.h"

void func_0207755c(NNSG2dCellAnimation *pAnimCtrl);

void NNS_G2dBindAnimCtrl(NNSG2dCellAnimation *pAnimCtrl, NNSG2dAnimSequenceData *pAnimSequence) {
    pAnimCtrl->mPAnimSequence = pAnimSequence;
    func_0207755c(pAnimCtrl);
}
