#include "screen_and_palette_unpack.h"
#include "shared_interrupt_callback.h"

NNSG2dBinaryBlockHeader *FindPartByTag(NNSG2dBinaryFileHeader *file, u32 tag);

u32 NNS_G2dGetUnpackedScreenData(NNSG2dBinaryFileHeader *pNscrFile, void *ppScrData) {
    NNSG2dBinaryBlockHeader **ppBlock = ppScrData;
    NNSG2dBinaryBlockHeader *part;

    part = FindPartByTag(pNscrFile, 0x5343524e);
    if (part != 0) {
        *ppBlock = part + 1;
        return 1;
    }
    *ppBlock = 0;
    return 0;
}

BOOL GetUnpackedPaletteData(NNSG2dBinaryFileHeader *file, NNSG2dPaletteData **data) {
    NNSG2dBinaryBlockHeader *block;

    block = FindPartByTag(file, 0x504c5454);
    if (block == NULL) {
        *data = NULL;
        return FALSE;
    }
    NNS_G2dUnpackNCL((NNSG2dPaletteData *) (block + 1));
    *data = (NNSG2dPaletteData *) (block + 1);
    return TRUE;
}

void NNS_G2dUnpackNCL(NNSG2dPaletteData *pPlttData) {
    pPlttData->mRawData = OFFSET_PTR(void, pPlttData->mRawData, (u32) pPlttData);
}
