#include "scale_rotate_translate_control.h"
#include "cell_transfer_state.h"
#include "animation_controller_frame_playback.h"
#include "cell_animation_sequence_and_frame.h"
#include "cell_animation_init_and_apply.h"

void ApplyCurrentAnimResult_(NNSG2dCellAnimation *pCellAnim) {
    NNSG2dAnimDataSRT *animResult;
    NNSG2dCellDataBank *cellBank;
    u32 animType;
    NNSG2dVramTransferData *pVramData;
    u32 valid;
    NNSG2dCellVramTransferData *pTransferData;

    if (pCellAnim->mPCurrent->mFrames == 0) {
        return;
    }
    animResult = NNS_G2dGetAnimCtrlCurrentElement(pCellAnim);
    cellBank = pCellAnim->mPCellDataBank;
    pCellAnim->mPCurrentCell = NNS_G2dGetCellDataByIdx(cellBank, animResult->mIndex);
    animType = pCellAnim->mPAnimSequence->mAnimType & CELL_ANIM_TYPE_MASK;
    NNSi_G2dSrtcInitControl(&pCellAnim->mSrtCtrl, 1);
    if (animType != 0) {
        if (animType == 2) {
            NNSi_G2dSrtcSetTrans(&pCellAnim->mSrtCtrl, ((NNSG2dAnimDataT *) animResult)->mPx,
                                 ((NNSG2dAnimDataT *) animResult)->mPy);
        } else {
            NNSi_G2dSrtcSetSRTScale(&pCellAnim->mSrtCtrl, animResult->mSx, animResult->mSy);
            NNSi_G2dSrtcSetSRTRotZ(&pCellAnim->mSrtCtrl, animResult->mRotZ);
            NNSi_G2dSrtcSetTrans(&pCellAnim->mSrtCtrl, animResult->mPx, animResult->mPy);
        }
    }
    pVramData = cellBank->mPVramTransferData;
    valid = pVramData != 0;
    if (valid == 0) {
        return;
    }
    valid = NNSi_G2dIsCellAnimVramTransferHandleValid(pCellAnim);
    if (valid == 0) {
        return;
    }
    pTransferData = &pVramData->mPCellTransferDataArray[animResult->mIndex];
    NNS_G2dSetCellTransferStateRequested(pCellAnim->mCellTransferStateHandle, pTransferData->mSrcDataOffset,
                                         pTransferData->mSzByte);
}

void NNS_G2dInitCellAnimation(NNSG2dCellAnimation *pCellAnim, NNSG2dAnimSequenceData *pAnimSeq,
                              NNSG2dCellDataBank *pCellDataBank) {
    pCellAnim->mPCellDataBank = pCellDataBank;
    pCellAnim->mCellTransferStateHandle = -1;
    NNSi_G2dSrtcInitControl(&pCellAnim->mSrtCtrl, 1);
    NNS_G2dInitAnimCtrl(pCellAnim);
    NNS_G2dSetCellAnimationSequence(pCellAnim, pAnimSeq);
}
