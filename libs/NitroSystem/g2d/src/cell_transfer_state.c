#include "cell_transfer_state.h"

extern NNSG2dCellTransferState *s_pCellStateArray;

NNSG2dCellTransferState *NNSi_G2dGetCellTransferState(u32 handle) {
    return s_pCellStateArray + handle;
}

void NNS_G2dSetCellTransferStateRequested(u32 handle, u32 srcOffset, u32 szByte) {
    NNSG2dCellTransferState *state;

    state = NNSi_G2dGetCellTransferState(handle);
    state->mTransferRequested = ~0;
    state->mSrcOffset = srcOffset;
    state->mSzByte = szByte;
}
