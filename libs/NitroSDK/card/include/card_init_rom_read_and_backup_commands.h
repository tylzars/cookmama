#pragma once

#include "types.h"
#include "card_result_code.h"

struct CARDRomStat;

struct CARDRomStat {
    /* 00 */ void (*mReadFunc)(struct CARDRomStat *romStat);
    /* 04 */ s32 mCtrl;
    /* 08 */ s32 mCachePage;
    /* 0c */ s32 pad_0c[5];
    /* 20 */ u32 mCacheBuf[128];
};

extern struct CARDRomStat rom_stat;
void DC_InvalidateRange(void *, u32);
void DC_WaitWriteBufferEmpty(void);

void CARDi_IdentifyBackupCore(s32 type);
s32 CARD_WaitBackupAsync(void);
s32 CARD_IdentifyBackup(s32 type);
BOOL CARDi_RequestStreamCommand(u16 *src, u16 *dst, s32 len, s32 callback, s32 callbackArg, s32 isAsync, s32 reqType,
                                s32 reqRetry, s32 reqMode);
void CARDi_RequestStreamCommandCore(CARDiCommon *common);
s32 CARDi_GetRomAccessor(void);
void CARD_WaitRomAsync(void);
void CARD_Init(void);
void CARDi_ReadRom(u32 dma, u32 src, u8 *dst, u32 len, void (*callback)(void *), void *callbackArg, s32 isAsync);
void CARDi_ReadRomSyncCore(CARDiCommon *taskCommon);
