#include "display_init_mode_and_brightness.h"
#include "archive_init_and_command_send.h"
#include "dummy_rom_read_callback.h"
#include "rom_archive_procedure.h"
#include "dummy_rom_write_callback.h"
#include "rom_archive_read_callback.h"
#include "card_init_rom_read_and_backup_commands.h"
#include "rom_archive_init_and_callbacks.h"
#include "archive_register_load_and_async_end.h"

FSArchive fsi_arc_rom;
u32 fsi_default_dma_no;
u32 fsi_card_lock_id;
char gRomArchiveLabel[4] = "rom";
OverlayTableImage fsi_ovt7;
OverlayTableImage fsi_ovt9;

// Archive callback that rejects every command.
FSResult FSi_EmptyArchiveProc(FSFile *file, FSCommandType command) {
    return ARCHIVE_RESULT_UNSUPPORTED;
}

void FSi_InitRom(u32 dmaNo) {
    fsi_default_dma_no = dmaNo;
    fsi_card_lock_id = OS_GetLockID();
    fsi_ovt9.mData = 0;
    fsi_ovt9.mSize = 0;
    fsi_ovt7.mData = 0;
    fsi_ovt7.mSize = 0;
    CARD_Init();
    FS_InitArchive(&fsi_arc_rom);
    FS_RegisterArchiveName(&fsi_arc_rom, gRomArchiveLabel, 3);
    if (SYSTEM_WORK_PTR->mWmBootBuf.mBootType == BOOT_TYPE_MULTIBOOT) {
        fsi_ovt9.mData = -1;
        fsi_ovt9.mSize = 0;
        fsi_ovt7.mData = -1;
        fsi_ovt7.mSize = 0;
        FS_SetArchiveProc(&fsi_arc_rom, FSi_EmptyArchiveProc, -1);
        FS_LoadArchive(&fsi_arc_rom, NULL, 0, 0, 0, 0, FSi_ReadDummyCallback, FSi_WriteDummyCallback);
    } else {
        const CARDRomRegion *const fntRegion = GetNameTableRegion();
        const CARDRomRegion *const fatRegion = GetFileTableRegion();
        FS_SetArchiveProc(&fsi_arc_rom, FSi_RomArchiveProc, ARCHIVE_PROC_START_RUN | ARCHIVE_PROC_STOP_RUN | 0x2);
        if (fntRegion->mOffset == -1 || fntRegion->mOffset == 0 || fatRegion->mOffset == -1 ||
            fatRegion->mOffset == 0) {
            return;
        }
        FS_LoadArchive(&fsi_arc_rom, NULL, fatRegion->mOffset, fatRegion->mLength, fntRegion->mOffset,
                       fntRegion->mLength, FSi_ReadRomCallback, FSi_WriteDummyCallback);
    }
}
