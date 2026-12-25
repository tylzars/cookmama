#include "code_02076bd8.h"
#include "cell_data_unpack.h"
#include "code_02076e84.h"
#include "code_02076ee4.h"
#include "code_02076fc8.h"
#include "screen_data_unpack.h"

void func_02076dac(NNSG2dCellDataBank *a0) {
    u32 v1;
    u16 v2;
    NNSG2dCellDataWithBR *v3;
    NNSG2dVramTransferData *v4;

    a0->mPCellDataArrayHead += (u32) a0;
    v1 = (u32) GetPtrOamArrayHead_(a0);
    for (v2 = 0; v2 < a0->mNumCells; v2++) {
        v3 = NNS_G2dGetCellDataByIdx(a0, v2);
        v3->mPOamAttrArray = (NNSG2dCellOAMAttrData *) ((u8 *) v3->mPOamAttrArray + v1);
    }
    if (a0->mPVramTransferData != 0) {
        a0->mPVramTransferData = (NNSG2dVramTransferData *) ((u8 *) a0->mPVramTransferData + (u32) a0);
        v4 = a0->mPVramTransferData;
        v4->mPCellTransferDataArray = (NNSG2dCellVramTransferData *) ((u8 *) v4->mPCellTransferDataArray + (u32) v4);
        a0->mPVramTransferData = v4;
    }
    if (a0->mUnk_14 == 0) {
        return;
    }
    a0->mUnk_14 = (struct Unk02076ed4 *) ((u8 *) a0->mUnk_14 + (u32) a0);
    func_02076ed4(a0->mUnk_14);
}

s32 func_02076d5c(NNSG2dBinaryFileHeader *a0, AnimBank **a1) {
    NNSG2dBinaryBlockHeader *v1;

    v1 = FindPartByTag(a0, 0x41424e4b);
    if (v1 == 0) {
        *a1 = 0;
        return 0;
    }
    func_02076bd8((AnimBank *) (v1 + 1));
    *a1 = (AnimBank *) (v1 + 1);
    return 1;
}

void func_02076d50(NNSG2dBinaryFileHeader *a0, AnimBank **a1) {
    func_02076d5c(a0, a1);
}

void func_02076bd8(AnimBank *a0) {
    u16 i;
    u16 j;
    NNSG2dAnimSequenceData *s;
    NNSG2dAnimFrameData *f;
    NNSG2dAnimDataSRT *c;
    u32 k;
    u32 l;
    Unk02076bd8B *t;
    Unk02076bd8 *x;

    a0->mPSequenceArrayHead = (NNSG2dAnimSequenceData *) ((u8 *) a0->mPSequenceArrayHead + (u32) a0);
    a0->mPFrameArrayHead = (NNSG2dAnimFrameData *) ((u8 *) a0->mPFrameArrayHead + (u32) a0);
    a0->mPAnimContents = (NNSG2dAnimDataSRT *) ((u8 *) a0->mPAnimContents + (u32) a0);
    s = a0->mPSequenceArrayHead;
    f = a0->mPFrameArrayHead;
    c = a0->mPAnimContents;
    for (i = 0; i < a0->mNumSequences; i++) {
        s[i].mPAnmFrameArray = (NNSG2dAnimFrameData *) ((u8 *) f + (u32) s[i].mPAnmFrameArray);
        for (j = 0; j < s[i].mNumFrames; j++) {
            s[i].mPAnmFrameArray[j].mPContent = (u32) ((u8 *) c + s[i].mPAnmFrameArray[j].mPContent);
        }
    }
    if (a0->mUnk_14 != 0) {
        a0->mUnk_14 = (Unk02076bd8C *) ((u8 *) a0->mUnk_14 + (u32) a0);
        t = &a0->mUnk_14->mUnk_08;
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
