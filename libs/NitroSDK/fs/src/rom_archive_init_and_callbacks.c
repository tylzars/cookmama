#include "rom_archive_init_and_callbacks.h"
#include "archive_register_load_and_async_end.h"

FSResult FSi_RomArchiveProc(FSFile *file, FSCommandType command);
FSArchive fsi_arc_rom;
void FS_InitArchive(FSArchive *arc);
s32 OS_GetLockID(void);
u32 fsi_default_dma_no;
s32 FSi_ReadDummyCallback(FSArchive *archive, void *dst, u32 src, u32 len);
s32 FSi_WriteDummyCallback(FSArchive *archive, const void *src, u32 dst, u32 len);
void CARD_Init(void);
u32 fsi_card_lock_id;
FSResult FSi_ReadRomCallback(FSArchive *archive, void *dst, u32 src, u32 len);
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
    if (SYSTEM_WORK_PTR->mWmBootBuf.mBootType == 2) {
        fsi_ovt9.mData = -1;
        fsi_ovt9.mSize = 0;
        fsi_ovt7.mData = -1;
        fsi_ovt7.mSize = 0;
        FS_SetArchiveProc(&fsi_arc_rom, FSi_EmptyArchiveProc, -1);
        FS_LoadArchive(&fsi_arc_rom, NULL, 0, 0, 0, 0, FSi_ReadDummyCallback, FSi_WriteDummyCallback);
    } else {
        const CARDRomRegion *const fntRegion = GetNameTableRegion();
        const CARDRomRegion *const fatRegion = GetFileTableRegion();
        FS_SetArchiveProc(&fsi_arc_rom, FSi_RomArchiveProc, 0x602);
        if (fntRegion->mOffset == -1 || fntRegion->mOffset == 0 || fatRegion->mOffset == -1 ||
            fatRegion->mOffset == 0) {
            return;
        }
        FS_LoadArchive(&fsi_arc_rom, NULL, fatRegion->mOffset, fatRegion->mLength, fntRegion->mOffset,
                       fntRegion->mLength, FSi_ReadRomCallback, FSi_WriteDummyCallback);
    }
}
