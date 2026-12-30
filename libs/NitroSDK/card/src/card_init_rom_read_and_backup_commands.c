#include "card_init_rom_read_and_backup_commands.h"
#include "card_backup_identify_and_requests.h"
#include "thread_scheduler.h"
#include "terminate_by_endless_halt.h"
#include "file_path_and_open_close_commands.h"
#include "archive_register_load_and_async_end.h"
#include "card_enable_and_async_wait.h"
#include "card_enabled_check.h"
#include "card_common_init_and_resource_lock.h"
#include "card_rom_read_by_dma_or_cpu.h"
#include "card_rom_read_from_cache.h"
#include "card_request_and_task_thread.h"
#include "card_pulled_out_check.h"
#include "card_pulled_out_callbacks.h"
#include "dma_and_halfword_copy_and_fill.h"
#include "system/task_and_memory_block.h"
#include "nitro_start_up.h"

s32 data_020c5320;
struct CARDRomStat data_020c5340 __attribute__((aligned(32)));

void CARDi_ReadRomSyncCore(CARDiCommon *taskCommon) {
    struct CARDRomStat *romStat;
    struct Unk0200d250Z *common;
    s32 (*callback)();
    s32 callbackArg;
    s32 savedInterrupts;

    romStat = &data_020c5340;
    if (CARDi_ReadFromCache(romStat) != 0) {
        romStat->mReadFunc(romStat);
    }
    common = (struct Unk0200d250Z *) (&gAccessState);
    CARDi_CheckPulledOutCore(CARDi_ReadRomIDCore());
    *common->mCmd = 0;
    callback = common->mCallback;
    callbackArg = common->mCallbackArg;
    savedInterrupts = OS_DisableInterrupts();
    common->mFlag = common->mFlag & ~0x4c;
    OS_WakeupThread((OSThreadQueue *) common->mBusyQ);
    if ((common->mFlag & 0x10) != 0) {
        OS_WakeupThreadDirect((OSThread *) common->mThread);
    }
    OS_RestoreInterrupts(savedInterrupts);
    if (callback == NULL) {
        return;
    }
    callback(callbackArg);
}

void CARDi_ReadRom(u32 dma, u32 src, u8 *dst, u32 len, void (*callback)(void *), void *callbackArg, s32 isAsync) {
    CARDiCommon *const common = &gAccessState;
    struct CARDRomStat *const romStat = &data_020c5340;
    s32 savedInterrupts;
    OSThreadQueue *busyQ;

    CARD_CheckEnabled();
    savedInterrupts = OS_DisableInterrupts();
    if ((common->mFlag & 4) != 0) {
        busyQ = &common->mBusyQ;
        do {
            OS_SleepThread(busyQ);
        } while ((common->mFlag & 4) != 0);
    }
    common->mFlag |= 4;
    common->mCallback = callback;
    common->mCallbackArg = callbackArg;
    OS_RestoreInterrupts(savedInterrupts);
    common->mDma = dma;
    common->mSrc = src + data_020c5320;
    common->mDst = dst;
    common->mLen = len;
    if (dma <= 3) {
        MI_StopDma(dma);
    }
    if (CARDi_TryReadCardDma(romStat) != 0) {
        if (isAsync != 0) {
            return;
        }
        CARD_WaitRomAsync();
        return;
    }
    if (isAsync != 0) {
        CARDi_SetTask(CARDi_ReadRomSyncCore);
        return;
    }
    common->mCurTh = (OSThread *) OSi_ThreadInfo.mCurrent;
    CARDi_ReadRomSyncCore(common);
}

void CARD_Init(void) {
    CARDiCommon *common;

    common = &gAccessState;
    if (common->mFlag != 0) {
        return;
    }
    common->mFlag = 1;
    common->mLen = 0;
    common->mDst = (u8 *) common->mLen;
    common->mSrc = (u32) common->mDst;
    common->mDma = -1;
    common->mCallback = NULL;
    common->mCallbackArg = NULL;
    data_020c5320 = 0;
    CARDi_InitCommon();
    data_020c5340.mReadFunc = (void (*)(struct CARDRomStat *)) CARDi_GetRomAccessor();
    CARD_InitPulledOutCallback();
}

void CARD_WaitRomAsync(void) {
    CARDi_WaitAsync();
}

s32 CARDi_GetRomAccessor(void) {
    return (s32) CARDi_ReadCard;
}

void CARDi_RequestStreamCommandCore(CARDiCommon *common) {
    s32 reqType;
    s32 reqMode;
    s32 retryCount;
    u32 len;
    u8 *pageBuf;
    s32 secondRetryCount;
    CardCommandArg *commandArg;
    void (*callback)(void *);
    void *callbackArg;
    s32 savedInterrupts;

    reqType = common->mReqType;
    reqMode = common->mReqMode;
    retryCount = common->mReqRetry;
    OSi_ReferSymbol(0x2000b70);
    pageBuf = common->mBackupCachePageBuf;
    secondRetryCount = 1;
    do {
        len = common->mLen;
        commandArg = common->mCmd;
        if (len > 0x100) {
            len = 0x100;
        }
        commandArg->mLength = len;
        if ((common->mFlag & 0x40) != 0) {
            common->mFlag = common->mFlag & ~0x40;
            common->mCmd->mResult = 7;
            break;
        }
        if (reqMode == 0) {
            DC_InvalidateRange(common->mBackupCachePageBuf, len);
            common->mCmd->mUnk_0c = (u8 *) common->mSrc;
            common->mCmd->mUnk_10 = pageBuf;
        } else {
            u8 *writeBuf = common->mBackupCachePageBuf;

            MI_CpuCopy8((void *) common->mSrc, writeBuf, len);
            DC_FlushRange(common->mBackupCachePageBuf, len);
            DC_WaitWriteBufferEmpty();
            common->mCmd->mUnk_0c = writeBuf;
            common->mCmd->mUnk_10 = common->mDst;
        }
        if (CARDi_Request(common, reqType, retryCount) != 0) {
            if (reqMode == 2) {
                if (CARDi_Request(common, 9, secondRetryCount) == 0) {
                    break;
                }
            } else if (reqMode == 0) {
                MI_CpuCopy8(common->mBackupCachePageBuf, common->mDst, len);
            }
        } else {
            break;
        }
        common->mSrc = common->mSrc + len;
        common->mDst = common->mDst + len;
        common->mLen = common->mLen - len;
    } while (common->mLen != 0);
    callback = common->mCallback;
    callbackArg = common->mCallbackArg;
    savedInterrupts = OS_DisableInterrupts();
    common->mFlag = common->mFlag & ~0x4c;
    OS_WakeupThread(&common->mBusyQ);
    if ((common->mFlag & 0x10) != 0) {
        OS_WakeupThreadDirect(&common->mThread);
    }
    OS_RestoreInterrupts(savedInterrupts);
    if (callback == NULL) {
        return;
    }
    callback(callbackArg);
}

BOOL CARDi_RequestStreamCommand(u16 *src, u16 *dst, s32 len, s32 callback, s32 callbackArg, s32 isAsync, s32 reqType,
                                s32 reqRetry, s32 reqMode) {
    struct Unk0200cddcY *common;
    s32 enabled;
    struct Unk0200cddcZ *busyQ;

    common = (struct Unk0200cddcY *) (&gAccessState);
    OSi_ReferSymbol(0x2000b70);
    enabled = OS_DisableInterrupts();
    if ((common->mFlag & 4) != 0) {
        busyQ = &common->mBusyQ;
        do {
            OS_SleepThread((OSThreadQueue *) busyQ);
        } while ((common->mFlag & 4) != 0);
    }
    common->mFlag = common->mFlag | 4;
    common->mCallback = callback;
    common->mCallbackArg = callbackArg;
    OS_RestoreInterrupts(enabled);
    common->mSrc = src;
    common->mDst = dst;
    common->mLen = len;
    common->mReqType = reqType;
    common->mReqRetry = reqRetry;
    common->mReqMode = reqMode;
    if (isAsync != 0) {
        CARDi_SetTask(CARDi_RequestStreamCommandCore);
        return TRUE;
    }
    gAccessState.mCurTh = OSi_ThreadInfo.mCurrent;
    CARDi_RequestStreamCommandCore((CARDiCommon *) common);
    return *common->mCmd == 0;
}

s32 CARD_IdentifyBackup(s32 type) {
    CARDiCommon *common;
    s32 savedInterrupts;
    OSThreadQueue *busyQ;
    void (*callback)(void *);
    void *callbackArg;
    s32 enabledAfter;

    common = &gAccessState;
    OSi_ReferSymbol(0x2000b70);
    if (type == 0) {
        OS_Terminate();
    }
    CARD_CheckEnabled();
    savedInterrupts = OS_DisableInterrupts();
    if ((common->mFlag & 4) != 0) {
        busyQ = &common->mBusyQ;
        do {
            OS_SleepThread(busyQ);
        } while ((common->mFlag & 4) != 0);
    }
    common->mFlag = common->mFlag | 4;
    common->mCallback = NULL;
    common->mCallbackArg = NULL;
    OS_RestoreInterrupts(savedInterrupts);
    CARDi_IdentifyBackupCore(type);
    gAccessState.mCurTh = OSi_ThreadInfo.mCurrent;
    CARDi_Request(common, 2, 1);
    common->mCmd->mUnk_0c = 0;
    common->mCmd->mUnk_10 = common->mBackupCachePageBuf;
    common->mCmd->mLength = 1;
    CARDi_Request(common, 6, 1);
    callback = common->mCallback;
    callbackArg = common->mCallbackArg;
    enabledAfter = OS_DisableInterrupts();
    common->mFlag = common->mFlag & ~0x4c;
    OS_WakeupThread(&common->mBusyQ);
    if ((common->mFlag & 0x10) != 0) {
        OS_WakeupThreadDirect(&common->mThread);
    }
    OS_RestoreInterrupts(enabledAfter);
    if (callback != NULL) {
        callback(callbackArg);
    }
    return common->mCmd->mResult == 0;
}

s32 CARD_WaitBackupAsync(void) {
    return CARDi_WaitAsync();
}

void CARDi_IdentifyBackupCore(s32 type) {
    CardCommandArg *commandArg;
    s32 size;
    s32 typeLow;

    commandArg = gAccessState.mCmd;
    MI_CpuFill8(&commandArg->mTotalSize, 0, 0x48);
    commandArg->mType = type;
    if (type != 0) {
        size = 1 << ((type >> 8) & 0xff);
        typeLow = type & 0xff;
        commandArg->mTotalSize = size;
        commandArg->mUnk_40 = 0xff;
        if (typeLow == 1) {
            switch (size) {
                case 0x200:
                    commandArg->mPageSize = 0x10;
                    commandArg->mAddrWidth = 1;
                    commandArg->mUnk_28 = 5;
                    commandArg->mUnk_40 = 0xf0;
                    break;
                case 0x2000:
                    commandArg->mPageSize = 0x20;
                    commandArg->mAddrWidth = 2;
                    commandArg->mUnk_28 = 5;
                    commandArg->mUnk_40 = 0;
                    break;
                case 0x10000:
                    commandArg->mPageSize = 0x80;
                    commandArg->mAddrWidth = 2;
                    commandArg->mUnk_28 = 0xa;
                    commandArg->mUnk_40 = 0;
                    break;
                default:
                    goto fail;
            }
            commandArg->mSectSize = commandArg->mPageSize;
            return;
        } else if (typeLow == 2) {
            switch (size) {
                case 0x40000:
                    commandArg->mUnk_2c = 0x19;
                    commandArg->mUnk_30 = 0x12c;
                    commandArg->mUnk_3c = 0x12c;
                    commandArg->mUnk_38 = 0x1388;
                    commandArg->mUnk_34 = 0x1388;
                    break;
                case 0x80000:
                case 0x100000:
                    commandArg->mUnk_2c = 0x19;
                    commandArg->mUnk_30 = 0x12c;
                    commandArg->mUnk_3c = 0x12c;
                    commandArg->mUnk_38 = 0x1388;
                    break;
                default:
                    goto fail;
            }
            commandArg->mSectSize = 0x10000;
            commandArg->mPageSize = 0x100;
            commandArg->mAddrWidth = 3;
            commandArg->mUnk_28 = 5;
            return;
        } else if (typeLow == 3 && (size == 0x2000 || size == 0x8000)) {
            commandArg->mPageSize = size;
            commandArg->mSectSize = size;
            commandArg->mAddrWidth = 2;
            commandArg->mUnk_40 = 0;
            return;
        }
    fail:
        commandArg->mType = 0;
        commandArg->mTotalSize = 0;
        gAccessState.mCmd->mResult = 3;
        return;
    }
}
