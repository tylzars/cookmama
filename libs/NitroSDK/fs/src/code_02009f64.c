#include "code_02009f64.h"

void func_02009fb0(void *a0);
extern u32 fsi_default_dma_no;
void func_0200d128(u32 a0, u32 a1, u8 *a2, u32 a3, void (*a4)(void *), void *a5, s32 a6);

// Archive read callback that reads from the card in the background.
FSResult FSi_ReadRomCallback(FSArchive *archive, void *dst, u32 src, u32 len) {
    func_0200d128(fsi_default_dma_no, src, dst, len, func_02009fb0, archive, 1);
    return ARCHIVE_RESULT_RUNNING_IN_BACKGROUND;
}
