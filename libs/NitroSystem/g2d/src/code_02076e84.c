#include "code_02076e84.h"
#include "code_02076bd8.h"
#include "code_02076fc8.h"
#include "code_0207705c.h"
#include "screen_data_unpack.h"
#define BLOCK_TAG_CELL_BANK 0x4345424b

void RelocateExtendedCellBlock(struct ExtendedCellBlock *block) {
    RelocateOffsetTable(&block->mTable);
}

BOOL UnpackCellBankFile(NNSG2dBinaryFileHeader *file, NNSG2dCellDataBank **bank) {
    NNSG2dBinaryBlockHeader *block;

    block = FindPartByTag(file, BLOCK_TAG_CELL_BANK);
    if (block == NULL) {
        *bank = NULL;
        return FALSE;
    }
    NNS_G2dUnpackNCE((NNSG2dCellDataBank *) (block + 1));
    *bank = (NNSG2dCellDataBank *) (block + 1);
    return TRUE;
}
