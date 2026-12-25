#include "code_02078964.h"
#include "animation_data_unpack.h"
#include "code_020775bc.h"
#include "code_020789d0.h"
#include "sprite_animation_control.h"

void func_020789b4(NNSG2dCellAnimation *a0, NNSG2dAnimSequenceData *a1) {
    NNS_G2dBindAnimCtrl(((void *) a0), a1);
    ApplyCurrentAnimResult_(((void *) a0));
}

void func_0207898c(NNSG2dCellAnimation *a0, s32 a1) {
    if (NNS_G2dTickAnimCtrl(a0, a1) == 0) {
        return;
    }
    ApplyCurrentAnimResult_(a0);
}

void func_02078964(void *a0, s32 a1) {
    if (NNS_G2dSetAnimCtrlCurrentFrame(a0, a1) == 0) {
        return;
    }
    ApplyCurrentAnimResult_(a0);
}
