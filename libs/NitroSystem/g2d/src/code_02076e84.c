#include "code_02076e84.h"
#include "code_02076bd8.h"
#include "code_02076fc8.h"
#include "code_0207705c.h"
#include "screen_data_unpack.h"

void func_02076ed4(struct Unk02076ed4 *a0) {
    func_0207705c(&a0->mUnk_08);
}

s32 func_02076e84(NNSG2dBinaryFileHeader *a0, NNSG2dCellDataBank **a1) {
    NNSG2dBinaryBlockHeader *v1;

    v1 = FindPartByTag(a0, 0x4345424b);
    if (v1 == 0) {
        *a1 = 0;
        return 0;
    }
    NNS_G2dUnpackNCE((NNSG2dCellDataBank *) (v1 + 1));
    *a1 = (NNSG2dCellDataBank *) (v1 + 1);
    return 1;
}
