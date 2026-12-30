#include "cell_bank_file_unpack.h"
#include "cell_and_animation_bank_unpack.h"
#include "screen_and_palette_unpack.h"
#include "offset_table_relocation.h"
#include "binary_file_block_lookup.h"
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
