#include "code_02076bd8.h"
#include "cell_data_unpack.h"
#include "code_02076e84.h"
#include "code_02076ee4.h"
#include "code_02076fc8.h"
#include "screen_data_unpack.h"

void NNS_G2dUnpackNCE(NNSG2dCellDataBank *bank) {
    u32 v1;
    u16 v2;
    NNSG2dCellDataWithBR *v3;
    NNSG2dVramTransferData *v4;

    bank->mPCellDataArrayHead += (u32) bank;
    v1 = (u32) GetPtrOamArrayHead_(bank);
    for (v2 = 0; v2 < bank->mNumCells; v2++) {
        v3 = NNS_G2dGetCellDataByIdx(bank, v2);
        v3->mPOamAttrArray = (NNSG2dCellOAMAttrData *) ((u8 *) v3->mPOamAttrArray + v1);
    }
    if (bank->mPVramTransferData != 0) {
        bank->mPVramTransferData = (NNSG2dVramTransferData *) ((u8 *) bank->mPVramTransferData + (u32) bank);
        v4 = bank->mPVramTransferData;
        v4->mPCellTransferDataArray = (NNSG2dCellVramTransferData *) ((u8 *) v4->mPCellTransferDataArray + (u32) v4);
        bank->mPVramTransferData = v4;
    }
    if (bank->mUnk_14 == 0) {
        return;
    }
    bank->mUnk_14 = (struct Unk02076ed4 *) ((u8 *) bank->mUnk_14 + (u32) bank);
    func_02076ed4(bank->mUnk_14);
}

s32 func_02076d5c(NNSG2dBinaryFileHeader *a0, AnimBank **a1) {
    NNSG2dBinaryBlockHeader *v1;

    v1 = FindPartByTag(a0, 0x41424e4b);
    if (v1 == 0) {
        *a1 = 0;
        return 0;
    }
    NNS_G2dUnpackNAN((AnimBank *) (v1 + 1));
    *a1 = (AnimBank *) (v1 + 1);
    return 1;
}

void func_02076d50(NNSG2dBinaryFileHeader *a0, AnimBank **a1) {
    func_02076d5c(a0, a1);
}

void NNS_G2dUnpackNAN(AnimBank *bank) {
    u16 i;
    u16 j;
    NNSG2dAnimSequenceData *s;
    NNSG2dAnimFrameData *f;
    NNSG2dAnimDataSRT *c;
    u32 k;
    u32 l;
    Unk02076bd8B *t;
    Unk02076bd8 *x;

    bank->mPSequenceArrayHead = (NNSG2dAnimSequenceData *) ((u8 *) bank->mPSequenceArrayHead + (u32) bank);
    bank->mPFrameArrayHead = (NNSG2dAnimFrameData *) ((u8 *) bank->mPFrameArrayHead + (u32) bank);
    bank->mPAnimContents = (NNSG2dAnimDataSRT *) ((u8 *) bank->mPAnimContents + (u32) bank);
    s = bank->mPSequenceArrayHead;
    f = bank->mPFrameArrayHead;
    c = bank->mPAnimContents;
    for (i = 0; i < bank->mNumSequences; i++) {
        s[i].mPAnmFrameArray = (NNSG2dAnimFrameData *) ((u8 *) f + (u32) s[i].mPAnmFrameArray);
        for (j = 0; j < s[i].mNumFrames; j++) {
            s[i].mPAnmFrameArray[j].mPContent = (u32) ((u8 *) c + s[i].mPAnmFrameArray[j].mPContent);
        }
    }
    if (bank->mUnk_14 != 0) {
        bank->mUnk_14 = (Unk02076bd8C *) ((u8 *) bank->mUnk_14 + (u32) bank);
        t = &bank->mUnk_14->mUnk_08;
        t->mUnk_04 = (Unk02076bd8 *) ((u8 *) t->mUnk_04 + (u32) t);
        for (k = 0; k < t->mUnk_00; k++) {
            x = &t->mUnk_04[k];
            x->mUnk_04 = (u32 *) ((u8 *) x->mUnk_04 + (u32) t);
            x->mUnk_08 = (u32 *) ((u8 *) x->mUnk_08 + (u32) t);
            for (l = 0; l < x->mUnk_00; l++) {
                *(u32 *) ((u8 *) x->mUnk_08 + l * 4) += (u32) t;
            }
        }
    }
}
