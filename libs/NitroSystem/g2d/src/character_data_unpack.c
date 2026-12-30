#include "character_data_unpack.h"
#include "screen_and_palette_unpack.h"
#include "binary_file_block_lookup.h"
#define BLOCK_TAG_CHARS 0x43484152

BOOL UnpackObjCharsFile(NNSG2dBinaryFileHeader *file, s32 *charData) {
    s32 block;

    block = (s32) FindPartByTag(file, BLOCK_TAG_CHARS);
    if (block == 0) {
        *charData = 0;
        return FALSE;
    }
    RelocateObjCharsData(block + 8);
    *charData = block + 8;
    return TRUE;
}

void RelocateObjCharsData(s32 charData) {
    *(s32 *) ((u8 *) charData + 0x14) += charData;
}

BOOL UnpackBgCharsFile(NNSG2dBinaryFileHeader *file, s32 *charData) {
    s32 block;

    block = (s32) FindPartByTag(file, BLOCK_TAG_CHARS);
    if (block == 0) {
        *charData = 0;
        return FALSE;
    }
    RelocateBgCharsData(block + 8);
    *charData = block + 8;
    return TRUE;
}

void RelocateBgCharsData(s32 charData) {
    *(s32 *) ((u8 *) charData + 0x14) += charData;
}
