#pragma once

#include "types.h"
#include "multiboot_communication.h"

#define MULTIBOOT_HEADER_AREA_ADDRESS 0x027ffe00
#define MULTIBOOT_HEADER_AREA_SIZE 0x160

typedef struct MultibootBlockInfo {
    /* 00 */ u32 mChildAddress;
    /* 04 */ u32 mSize;
    /* 08 */ u32 mOffset;
    /* 0c */ u8 mSegmentNo;
} MultibootBlockInfo;

static inline u32 GetChildUser_inline(MB_CommPWork *work) {
    return work->mBlockSizeMax;
}

u8 *MB_CommGetChildUser(s32 child);
void MB_CommSetParentStateCallback(void (*parentStateCallback)(s32, s32, s32));
s32 IsAbleToLoad(s32 rangeIndex, u32 address, u32 size);
BOOL MBi_IsAbleToRecv(s32 rangeIndex, u32 address, u32 size);
BOOL MBi_get_blockinfo(MultibootBlockInfo *result, DownloadBlockTable *chunkTable, u32 chunk,
                       DownloadFileEntry *record);
BOOL MBi_MakeBlockInfoTable(DownloadBlockTable *chunkTable, DownloadFileEntry *record);
void MBi_SetSegmentInfo(SegmentBuffer *source, u32 *kindWord, MbSegmentInfo *range, u32 *nextAddress);
