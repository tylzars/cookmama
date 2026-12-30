#include "cell_animation_sequence_and_frame.h"
#include "animation_sequence_lookup.h"
#include "animation_controller_frame_playback.h"
#include "cell_animation_init_and_apply.h"
#include "animation_controller_bind.h"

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
