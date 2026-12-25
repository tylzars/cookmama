#include "code_02078964.h"
#include "animation_data_unpack.h"
#include "code_020775bc.h"
#include "code_020789d0.h"
#include "sprite_animation_control.h"

void NNS_G2dSetCellAnimationSequence(NNSG2dCellAnimation *pCellAnim, NNSG2dAnimSequenceData *pAnimSeq) {
    NNS_G2dBindAnimCtrl(pCellAnim, pAnimSeq);
    ApplyCurrentAnimResult_(pCellAnim);
}

void NNS_G2dTickCellAnimation(NNSG2dCellAnimation *pCellAnim, s32 frames) {
    if (NNS_G2dTickAnimCtrl(pCellAnim, frames) == 0) {
        return;
    }
    ApplyCurrentAnimResult_(pCellAnim);
}

void NNS_G2dSetCellAnimationCurrentFrame(void *pCellAnim, s32 frameIndex) {
    if (NNS_G2dSetAnimCtrlCurrentFrame(pCellAnim, frameIndex) == 0) {
        return;
    }
    ApplyCurrentAnimResult_(pCellAnim);
}
