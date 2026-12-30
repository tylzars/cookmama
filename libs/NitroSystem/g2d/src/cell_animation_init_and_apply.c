#include "cell_animation_init_and_apply.h"

void NNSi_G2dSrtcSetSRTRotZ(NNSG2dSRTControl *pCtrl, u16 rotZ);
NNSG2dAnimDataSRT *NNS_G2dGetAnimCtrlCurrentElement(NNSG2dCellAnimation *pAnimCtrl);
void NNSi_G2dSrtcSetSRTScale(NNSG2dSRTControl *pCtrl, s32 x, s32 y);
void NNSi_G2dSrtcSetTrans(NNSG2dSRTControl *pCtrl, s16 x, s16 y);
void NNSi_G2dSrtcInitControl(NNSG2dSRTControl *pCtrl, u32 type);
void NNS_G2dSetCellTransferStateRequested(u32 handle, u32 srcOffset, u32 szByte);
void NNS_G2dSetCellAnimationSequence(NNSG2dCellAnimation *pCellAnim, NNSG2dAnimSequenceData *pAnimSeq);
void NNS_G2dInitAnimCtrl(NNSG2dCellAnimation *pAnimCtrl);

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
