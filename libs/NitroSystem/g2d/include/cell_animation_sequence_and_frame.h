#pragma once

#include "types.h"
#include "animation_sequence_lookup.h"
#include "animation_controller_bind.h"

void NNS_G2dSetCellAnimationCurrentFrame(void *pCellAnim, s32 frameIndex);
void NNS_G2dTickCellAnimation(NNSG2dCellAnimation *pCellAnim, s32 frames);
void NNS_G2dSetCellAnimationSequence(NNSG2dCellAnimation *pCellAnim, NNSG2dAnimSequenceData *pAnimSeq);
