#pragma once

#include "types.h"
#include "cell_data_unpack.h"
#include "screen_and_palette_unpack.h"
#include "offset_table_relocation.h"

struct ExtendedCellBlock {
    /* 00 */ u8 mHeader[8];
    /* 08 */ OffsetTable mTable;
};

BOOL UnpackCellBankFile(NNSG2dBinaryFileHeader *file, NNSG2dCellDataBank **bank);
void RelocateExtendedCellBlock(struct ExtendedCellBlock *block);
