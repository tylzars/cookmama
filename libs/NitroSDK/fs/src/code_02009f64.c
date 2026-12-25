#include "code_02009f64.h"
#include "code_0200ca98.h"

void FSi_OnRomReadDone(void *a0);
extern u32 fsi_default_dma_no;

// Archive read callback that reads from the card in the background.
FSResult FSi_ReadRomCallback(FSArchive *archive, void *dst, u32 src, u32 len) {
    CARDi_ReadRom(fsi_default_dma_no, src, dst, len, FSi_OnRomReadDone, archive, TRUE);
    return ARCHIVE_RESULT_RUNNING_IN_BACKGROUND;
}
