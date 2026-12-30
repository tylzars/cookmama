#include "cell_and_animation_bank_unpack.h"
#include "cell_data_lookup.h"
#include "cell_bank_file_unpack.h"
#include "cell_oam_array_lookup.h"
#include "screen_and_palette_unpack.h"
#include "binary_file_block_lookup.h"
#define BLOCK_TAG_ANIM_BANK 0x41424e4b

void NNS_G2dUnpackNCE(NNSG2dCellDataBank *bank) {
    u32 oamHead;
    u16 cellIndex;
    NNSG2dCellDataWithBR *cell;
    NNSG2dVramTransferData *transferData;

    bank->mPCellDataArrayHead += (u32) bank;
    oamHead = (u32) GetPtrOamArrayHead_(bank);
    for (cellIndex = 0; cellIndex < bank->mNumCells; cellIndex++) {
        cell = NNS_G2dGetCellDataByIdx(bank, cellIndex);
        cell->mPOamAttrArray = (NNSG2dCellOAMAttrData *) ((u8 *) cell->mPOamAttrArray + oamHead);
    }
    if (bank->mPVramTransferData != NULL) {
        bank->mPVramTransferData = (NNSG2dVramTransferData *) ((u8 *) bank->mPVramTransferData + (u32) bank);
        transferData = bank->mPVramTransferData;
        transferData->mPCellTransferDataArray =
            (NNSG2dCellVramTransferData *) ((u8 *) transferData->mPCellTransferDataArray + (u32) transferData);
        bank->mPVramTransferData = transferData;
    }
    if (bank->mExtendedBlock == NULL) {
        return;
    }
    bank->mExtendedBlock = (struct ExtendedCellBlock *) ((u8 *) bank->mExtendedBlock + (u32) bank);
    RelocateExtendedCellBlock(bank->mExtendedBlock);
}

BOOL UnpackAnimBankFile(NNSG2dBinaryFileHeader *file, AnimBank **bank) {
    NNSG2dBinaryBlockHeader *block;

    block = FindPartByTag(file, BLOCK_TAG_ANIM_BANK);
    if (block == NULL) {
        *bank = NULL;
        return FALSE;
    }
    NNS_G2dUnpackNAN((AnimBank *) (block + 1));
    *bank = (AnimBank *) (block + 1);
    return TRUE;
}

void UnpackAnimBankFileWrapper(NNSG2dBinaryFileHeader *file, AnimBank **bank) {
    UnpackAnimBankFile(file, bank);
}

void NNS_G2dUnpackNAN(AnimBank *bank) {
    u16 i;
    u16 j;
    NNSG2dAnimSequenceData *sequences;
    NNSG2dAnimFrameData *frames;
    NNSG2dAnimDataSRT *contents;
    u32 k;
    u32 entryIndex;
    ExtendedAnimTable *table;
    ExtendedAnimGroup *group;

    bank->mPSequenceArrayHead = (NNSG2dAnimSequenceData *) ((u8 *) bank->mPSequenceArrayHead + (u32) bank);
    bank->mPFrameArrayHead = (NNSG2dAnimFrameData *) ((u8 *) bank->mPFrameArrayHead + (u32) bank);
    bank->mPAnimContents = (NNSG2dAnimDataSRT *) ((u8 *) bank->mPAnimContents + (u32) bank);
    sequences = bank->mPSequenceArrayHead;
    frames = bank->mPFrameArrayHead;
    contents = bank->mPAnimContents;
    for (i = 0; i < bank->mNumSequences; i++) {
        sequences[i].mPAnmFrameArray = (NNSG2dAnimFrameData *) ((u8 *) frames + (u32) sequences[i].mPAnmFrameArray);
        for (j = 0; j < sequences[i].mNumFrames; j++) {
            sequences[i].mPAnmFrameArray[j].mPContent =
                (u32) ((u8 *) contents + sequences[i].mPAnmFrameArray[j].mPContent);
        }
    }
    if (bank->mExtendedBlock != NULL) {
        bank->mExtendedBlock = (ExtendedAnimBlock *) ((u8 *) bank->mExtendedBlock + (u32) bank);
        table = &bank->mExtendedBlock->mTable;
        table->mGroups = (ExtendedAnimGroup *) ((u8 *) table->mGroups + (u32) table);
        for (k = 0; k < table->mCount; k++) {
            group = &table->mGroups[k];
            group->mUnk_04 = (u32 *) ((u8 *) group->mUnk_04 + (u32) table);
            group->mEntries = (u32 *) ((u8 *) group->mEntries + (u32) table);
            for (entryIndex = 0; entryIndex < group->mCount; entryIndex++) {
                *(u32 *) ((u8 *) group->mEntries + entryIndex * 4) += (u32) table;
            }
        }
    }
}
