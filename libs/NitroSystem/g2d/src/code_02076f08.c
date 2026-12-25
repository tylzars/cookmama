#include "code_02076f08.h"
#include "code_02076fc8.h"
#include "screen_data_unpack.h"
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
