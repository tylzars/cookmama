#pragma once

#include "types.h"
#include "cell_data_unpack.h"
#include "code_02076fc8.h"
#include "code_0207705c.h"

struct ExtendedCellBlock {
    /* 00 */ u8 mHeader[8];
    /* 08 */ OffsetTable mTable;
};

BOOL UnpackCellBankFile(NNSG2dBinaryFileHeader *file, NNSG2dCellDataBank **bank);
void RelocateExtendedCellBlock(struct ExtendedCellBlock *block);
