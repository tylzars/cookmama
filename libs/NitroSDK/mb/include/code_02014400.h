#pragma once

#include "types.h"
#include "code_0200ee24.h"

typedef struct Unk02014400 {
    /* 00 */ u32 mUnk_00;
    /* 04 */ u32 mUnk_04;
    /* 08 */ u8 *mUnk_08;
    /* 0c */ u32 mUnk_0c;
} Unk02014400;

typedef struct MBiCacheList {
    /* 00 */ u32 mLifetime;
    /* 04 */ u8 mUnk_04[0xc];
    /* 10 */ u8 mUnk_10[4];
    /* 14 */ u32 mUnk_14;
    /* 18 */ u8 mUnk_18[0x18];
    /* 30 */ Unk02014400 mList[4];
} MBiCacheList;

typedef struct WMscanParam {
    /* 00 */ u8 mScanBuf[4];
    /* 04 */ u16 mChannel;
} WMscanParam;

u32 changeScanChannel(ScanParam *scanParams);
u32 MBi_ReadFromCache(MBiCacheList *table, s32 offset, void *destination, u32 byteCount);
void MBi_AttachCacheBuffer(MBiCacheList *table, u32 offset, u32 size, u8 *data, u32 value);
void MBi_InitCache(void *a);
