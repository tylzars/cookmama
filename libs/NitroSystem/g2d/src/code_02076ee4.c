#include "code_02076ee4.h"
#include "shared_interrupt_callback.h"

NNSG2dCellOAMAttrData *GetPtrOamArrayHead_(NNSG2dCellDataBank *bank) {
    if (bank->mCellBankAttr & 1) {
        return OFFSET_PTR(NNSG2dCellOAMAttrData, bank->mPCellDataArrayHead,
                          bank->mNumCells * sizeof(NNSG2dCellDataWithBR));
    }
    return OFFSET_PTR(NNSG2dCellOAMAttrData, bank->mPCellDataArrayHead, bank->mNumCells * 8);
}
