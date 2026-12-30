#pragma once

#include "types.h"
#include "animation_controller_bind.h"

// Bits of NNSG2dSRTControl.mSRTEnableFlag: which of the values were set.
#define CELL_XFORM_SET_SCALE 2

#define CELL_XFORM_SET_ROT_Z 4

#define CELL_XFORM_SET_MOVE 8

void NNSi_G2dSrtcInitControl(NNSG2dSRTControl *pCtrl, u32 type);
void NNSi_G2dSrtcSetSRTScale(NNSG2dSRTControl *pCtrl, s32 x, s32 y);
void NNSi_G2dSrtcSetSRTRotZ(NNSG2dSRTControl *pCtrl, u16 rotZ);
void NNSi_G2dSrtcSetTrans(NNSG2dSRTControl *pCtrl, s16 x, s16 y);
