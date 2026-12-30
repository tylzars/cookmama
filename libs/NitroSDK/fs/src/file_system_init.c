#include "file_system_init.h"
#include "rom_archive_init_and_callbacks.h"

u32 is_init;

void FS_Init(u32 dmaNo) {
    if (is_init != 0) {
        return;
    }
    is_init = 1;
    FSi_InitRom(dmaNo);
}
