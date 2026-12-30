#pragma once

#include "types.h"
#include "archive_lookup_by_name.h"
#include "console_type_detection.h"

#define FS_MODE_NO_TABLES 2

#define ARCHIVE_RESULT_UNSUPPORTED 4

typedef struct OverlayTableImage {
    /* 00 */ u32 mData;
    /* 04 */ u32 mSize;
} OverlayTableImage;

static inline const CARDRomRegion *GetNameTableRegion(void) {
    return (const CARDRomRegion *) 0x027ffe40;
}

static inline const CARDRomRegion *GetFileTableRegion(void) {
    return (const CARDRomRegion *) 0x027ffe48;
}

void FSi_InitRom(u32 dmaNo);
FSResult FSi_EmptyArchiveProc(FSFile *file, FSCommandType command);

extern u32 fsi_card_lock_id;
extern u32 fsi_default_dma_no;
