#pragma once

#include "types.h"
#include "cell_data_lookup.h"
#include "animation_sequence_lookup.h"
#include "animation_controller_bind.h"

// Low byte of NNSG2dAnimSequenceData.mAnimType.
#define CELL_ANIM_TYPE_MASK 0xff

typedef struct NNSG2dAnimDataT {
    /* 00 */ u16 mIndex;
    /* 02 */ u16 mPad;
    /* 04 */ s16 mPx;
    /* 06 */ s16 mPy;
} NNSG2dAnimDataT;

static inline u32 NNSi_G2dIsCellAnimVramTransferHandleValid(const NNSG2dCellAnimation *pCellAnim) {
    return pCellAnim->mCellTransferStateHandle != -1;
}

void NNS_G2dInitCellAnimation(NNSG2dCellAnimation *pCellAnim, NNSG2dAnimSequenceData *pAnimSeq,
                              NNSG2dCellDataBank *pCellDataBank);
void ApplyCurrentAnimResult_(NNSG2dCellAnimation *pCellAnim);
