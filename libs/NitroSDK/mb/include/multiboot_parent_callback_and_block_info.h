#pragma once

#include "types.h"
#include "multiboot_communication.h"

#define MULTIBOOT_HEADER_AREA_ADDRESS 0x027ffe00
#define MULTIBOOT_HEADER_AREA_SIZE 0x160

typedef struct Unk0200fbc4B {
    /* 00 */ u32 mUnk_00;
    /* 04 */ u32 mUnk_04;
    /* 08 */ u32 mUnk_08;
    /* 0c */ u8 mUnk_0c;
} Unk0200fbc4B;

static inline u32 GetChildUser_inline(MB_CommPWork *g) {
    return g->mBlockSizeMax;
}

u8 *MB_CommGetChildUser(s32 child);
void MB_CommSetParentStateCallback(void (*a)(s32, s32, s32));
s32 IsAbleToLoad(s32 rangeIndex, u32 address, u32 size);
s32 MBi_IsAbleToRecv(s32 rangeIndex, u32 address, u32 size);
s32 MBi_get_blockinfo(Unk0200fbc4B *a, DownloadBlockTable *b, u32 c, DownloadFileEntry *d);
s32 MBi_MakeBlockInfoTable(DownloadBlockTable *a, DownloadFileEntry *b);
void MBi_SetSegmentInfo(SegmentBuffer *source, u32 *kindWord, MbSegmentInfo *range, u32 *nextAddress);
