#include "rom_archive_init_and_callbacks.h"

FSResult FSi_RomArchiveProc(FSFile *file, FSCommandType command);
extern FSArchive fsi_arc_rom;
void func_02008f24(FSArchive *arc, FS_ARCHIVE_PROC_FUNC proc, u32 flags);
void func_020091f8(FSArchive *arc);
s32 OS_GetLockID(void);
u32 func_02009070(FSArchive *arc, u8 *base, u32 fat, u32 fatSize, u32 fnt, u32 fntSize, FS_ARCHIVE_READ_FUNC read,
                FS_ARCHIVE_WRITE_FUNC write);
extern u32 fsi_default_dma_no;
s32 func_02009ec4(FSArchive *a0, void *a1, u32 a2, u32 a3);
u32 func_020090e8(FSArchive *arc, const char *name, s32 nameLen);
s32 func_02009f5c(FSArchive *a0, const void *a1, u32 a2, u32 a3);
void CARD_Init(void);
extern u32 fsi_card_lock_id;
FSResult FSi_ReadRomCallback(FSArchive *archive, void *dst, u32 src, u32 len);
extern char gRomArchiveLabel[4];
extern OverlayTableImage fsi_ovt7;
extern OverlayTableImage fsi_ovt9;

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
    func_020091f8(&fsi_arc_rom);
    func_020090e8(&fsi_arc_rom, gRomArchiveLabel, 3);
    if (SYSTEM_WORK_PTR->mWmBootBuf.mBootType == 2) {
        fsi_ovt9.mData = -1;
        fsi_ovt9.mSize = 0;
        fsi_ovt7.mData = -1;
        fsi_ovt7.mSize = 0;
        func_02008f24(&fsi_arc_rom, FSi_EmptyArchiveProc, -1);
        func_02009070(&fsi_arc_rom, 0, 0, 0, 0, 0, func_02009ec4, func_02009f5c);
    } else {
        const CARDRomRegion *const v1 = GetNameTableRegion();
        const CARDRomRegion *const v2 = GetFileTableRegion();
        func_02008f24(&fsi_arc_rom, FSi_RomArchiveProc, 0x602);
        if (v1->mOffset == -1 || v1->mOffset == 0 || v2->mOffset == -1 || v2->mOffset == 0) {
            return;
        }
        func_02009070(&fsi_arc_rom, 0, v2->mOffset, v2->mLength, v1->mOffset, v1->mLength, FSi_ReadRomCallback,
                    func_02009f5c);
    }
}
