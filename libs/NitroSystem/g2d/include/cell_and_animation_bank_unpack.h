#pragma once

#include "types.h"
#include "animation_sequence_lookup.h"
#include "cell_data_lookup.h"
#include "screen_and_palette_unpack.h"

typedef struct ExtendedAnimGroup {
    /* 00 */ u16 mCount;
    /* 02 */ u16 mUnk_02;
    /* 04 */ u32 *mUnk_04;
    /* 08 */ u32 *mEntries;
} ExtendedAnimGroup;

typedef struct ExtendedAnimTable {
    /* 00 */ u16 mCount;
    /* 02 */ u16 mUnk_02;
    /* 04 */ ExtendedAnimGroup *mGroups;
} ExtendedAnimTable;

struct ExtendedAnimBlock {
    /* 00 */ u8 mHeader[8];
    /* 08 */ ExtendedAnimTable mTable;
};

void NNS_G2dUnpackNAN(AnimBank *bank);
void UnpackAnimBankFileWrapper(NNSG2dBinaryFileHeader *file, AnimBank **bank);
BOOL UnpackAnimBankFile(NNSG2dBinaryFileHeader *file, AnimBank **bank);
void NNS_G2dUnpackNCE(NNSG2dCellDataBank *bank);
