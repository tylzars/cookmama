#include "code_0200ca98.h"
#include "card_backup_identify_and_requests.h"
#include "code_02004850.h"
#include "code_020049cc.h"
#include "code_02004ae4.h"
#include "code_02004b18.h"
#include "code_02006440.h"
#include "code_020084c8.h"
#include "code_02008ea4.h"
#include "code_0200c768.h"
#include "code_0200c7d4.h"
#include "code_0200c800.h"
#include "code_0200d360.h"
#include "code_0200d794.h"
#include "code_0200d82c.h"
#include "code_0200da90.h"
#include "code_0200db00.h"
#include "dma_and_halfword_copy_and_fill.h"
#include "main/code_02000b44.h"
#include "thread_scheduler_2.h"

struct Unk0200d794Z data_020c5340;

void CARDi_ReadRomSyncCore(CARDiCommon *taskCommon) {
    struct Unk0200d794Z *v1;
    struct Unk0200d250Z *v2;
    s32 (*v3)();
    s32 v4;
    s32 v5;

    v1 = &data_020c5340;
    if (CARDi_ReadFromCache(v1) != 0) {
        v1->mReadFunc(v1);
    }
    v2 = (struct Unk0200d250Z *) (&gAccessState);
    CARDi_CheckPulledOutCore(CARDi_ReadRomIDCore());
    *v2->mUnk_00 = 0;
    v3 = v2->mUnk_38;
    v4 = v2->mUnk_3c;
    v5 = OS_DisableInterrupts();
    v2->mUnk_114 = v2->mUnk_114 & ~0x4c;
    OS_WakeupThread((OSThreadQueue *) v2->mUnk_10c);
    if ((v2->mUnk_114 & 0x10) != 0) {
        OS_WakeupThreadDirect((OSThread *) v2->mUnk_44);
    }
    OS_RestoreInterrupts(v5);
    if (v3 == 0) {
        return;
    }
    v3(v4);
}

void CARDi_ReadRom(u32 dma, u32 src, u8 *dst, u32 len, void (*callback)(void *), void *callbackArg, s32 isAsync) {
    CARDiCommon *const v1 = &gAccessState;
    struct Unk0200d794Z *const v2 = &data_020c5340;
    s32 v3;
    OSThreadQueue *v4;

    CARD_CheckEnabled();
    v3 = OS_DisableInterrupts();
    if ((v1->mFlag & 4) != 0) {
        v4 = &v1->mBusyQ;
        do {
            OS_SleepThread(v4);
        } while ((v1->mFlag & 4) != 0);
    }
    v1->mFlag |= 4;
    v1->mCallback = callback;
    v1->mCallbackArg = callbackArg;
    OS_RestoreInterrupts(v3);
    v1->mDma = dma;
    v1->mSrc = src + data_020c5320;
    v1->mDst = dst;
    v1->mLen = len;
    if (dma <= 3) {
        MI_StopDma(dma);
    }
    if (CARDi_TryReadCardDma(v2) != 0) {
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
    v1->mCurTh = (OSThread *) OSi_ThreadInfo.mUnk_04;
    CARDi_ReadRomSyncCore(v1);
}

void CARD_Init(void) {
    CARDiCommon *v1;

    v1 = &gAccessState;
    if (v1->mFlag != 0) {
        return;
    }
    v1->mFlag = 1;
    v1->mLen = 0;
    v1->mDst = (u8 *) v1->mLen;
    v1->mSrc = (u32) v1->mDst;
    v1->mDma = -1;
    v1->mCallback = 0;
    v1->mCallbackArg = 0;
    data_020c5320 = 0;
    CARDi_InitCommon();
    data_020c5340.mReadFunc = (void (*)(struct Unk0200d794Z *)) CARDi_GetRomAccessor();
    CARD_InitPulledOutCallback();
}

void CARD_WaitRomAsync(void) {
    CARDi_WaitAsync();
}

s32 CARDi_GetRomAccessor(void) {
    return (s32) CARDi_ReadCard;
}

void CARDi_RequestStreamCommandCore(CARDiCommon *common) {
    s32 v1;
    s32 v2;
    s32 v3;
    u32 v6;
    u8 *v4;
    s32 v5;
    CardCommandArg *v7;
    void (*v8)(void *);
    void *v9;
    s32 v10;

    v1 = common->mReqType;
    v2 = common->mReqMode;
    v3 = common->mReqRetry;
    OSi_ReferSymbol(0x2000b70);
    v4 = common->mBackupCachePageBuf;
    v5 = 1;
    do {
        v6 = common->mLen;
        v7 = common->mCmd;
        if (v6 > 0x100) {
            v6 = 0x100;
        }
        v7->mLength = v6;
        if ((common->mFlag & 0x40) != 0) {
            common->mFlag = common->mFlag & ~0x40;
            common->mCmd->mResult = 7;
            break;
        }
        if (v2 == 0) {
            DC_InvalidateRange(common->mBackupCachePageBuf, v6);
            common->mCmd->mUnk_0c = (u8 *) common->mSrc;
            common->mCmd->mUnk_10 = v4;
        } else {
            u8 *v11 = common->mBackupCachePageBuf;

            MI_CpuCopy8((void *) common->mSrc, v11, v6);
            DC_FlushRange(common->mBackupCachePageBuf, v6);
            DC_WaitWriteBufferEmpty();
            common->mCmd->mUnk_0c = v11;
            common->mCmd->mUnk_10 = common->mDst;
        }
        if (CARDi_Request(common, v1, v3) != 0) {
            if (v2 == 2) {
                if (CARDi_Request(common, 9, v5) == 0) {
                    break;
                }
            } else if (v2 == 0) {
                MI_CpuCopy8(common->mBackupCachePageBuf, common->mDst, v6);
            }
        } else {
            break;
        }
        common->mSrc = common->mSrc + v6;
        common->mDst = common->mDst + v6;
        common->mLen = common->mLen - v6;
    } while (common->mLen != 0);
    v8 = common->mCallback;
    v9 = common->mCallbackArg;
    v10 = OS_DisableInterrupts();
    common->mFlag = common->mFlag & ~0x4c;
    OS_WakeupThread(&common->mBusyQ);
    if ((common->mFlag & 0x10) != 0) {
        OS_WakeupThreadDirect(&common->mThread);
    }
    OS_RestoreInterrupts(v10);
    if (v8 == 0) {
        return;
    }
    v8(v9);
}

s32 CARDi_RequestStreamCommand(u16 *src, u16 *dst, s32 len, s32 callback, s32 callbackArg, s32 isAsync, s32 reqType,
                               s32 reqRetry, s32 reqMode) {
    struct Unk0200cddcY *v1;
    s32 v2;
    struct Unk0200cddcZ *v3;

    v1 = (struct Unk0200cddcY *) (&gAccessState);
    OSi_ReferSymbol(0x2000b70);
    v2 = OS_DisableInterrupts();
    if ((v1->mUnk_114 & 4) != 0) {
        v3 = &v1->mUnk_10c;
        do {
            OS_SleepThread((OSThreadQueue *) v3);
        } while ((v1->mUnk_114 & 4) != 0);
    }
    v1->mUnk_114 = v1->mUnk_114 | 4;
    v1->mUnk_38 = callback;
    v1->mUnk_3c = callbackArg;
    OS_RestoreInterrupts(v2);
    v1->mUnk_1c = src;
    v1->mUnk_20 = dst;
    v1->mUnk_24 = len;
    v1->mUnk_2c = reqType;
    v1->mUnk_30 = reqRetry;
    v1->mUnk_34 = reqMode;
    if (isAsync != 0) {
        CARDi_SetTask(CARDi_RequestStreamCommandCore);
        return 1;
    }
    gAccessState.mCurTh = OSi_ThreadInfo.mUnk_04;
    CARDi_RequestStreamCommandCore((CARDiCommon *) v1);
    return *v1->mUnk_00 == 0;
}

s32 CARD_IdentifyBackup(s32 type) {
    CARDiCommon *v1;
    s32 v2;
    OSThreadQueue *v3;
    void (*v4)(void *);
    void *v5;
    s32 v6;

    v1 = &gAccessState;
    OSi_ReferSymbol(0x2000b70);
    if (type == 0) {
        OS_Terminate();
    }
    CARD_CheckEnabled();
    v2 = OS_DisableInterrupts();
    if ((v1->mFlag & 4) != 0) {
        v3 = &v1->mBusyQ;
        do {
            OS_SleepThread(v3);
        } while ((v1->mFlag & 4) != 0);
    }
    v1->mFlag = v1->mFlag | 4;
    v1->mCallback = 0;
    v1->mCallbackArg = 0;
    OS_RestoreInterrupts(v2);
    CARDi_IdentifyBackupCore(type);
    gAccessState.mCurTh = OSi_ThreadInfo.mUnk_04;
    CARDi_Request(v1, 2, 1);
    v1->mCmd->mUnk_0c = 0;
    v1->mCmd->mUnk_10 = v1->mBackupCachePageBuf;
    v1->mCmd->mLength = 1;
    CARDi_Request(v1, 6, 1);
    v4 = v1->mCallback;
    v5 = v1->mCallbackArg;
    v6 = OS_DisableInterrupts();
    v1->mFlag = v1->mFlag & ~0x4c;
    OS_WakeupThread(&v1->mBusyQ);
    if ((v1->mFlag & 0x10) != 0) {
        OS_WakeupThreadDirect(&v1->mThread);
    }
    OS_RestoreInterrupts(v6);
    if (v4 != 0) {
        v4(v5);
    }
    return v1->mCmd->mResult == 0;
}

s32 CARD_WaitBackupAsync(void) {
    return CARDi_WaitAsync();
}

void CARDi_IdentifyBackupCore(s32 type) {
    CardCommandArg *v1;
    s32 v2;
    s32 v3;

    v1 = gAccessState.mCmd;
    MI_CpuFill8(&v1->mTotalSize, 0, 0x48);
    v1->mType = type;
    if (type != 0) {
        v2 = 1 << ((type >> 8) & 0xff);
        v3 = type & 0xff;
        v1->mTotalSize = v2;
        v1->mUnk_40 = 0xff;
        if (v3 == 1) {
            switch (v2) {
                case 0x200:
                    v1->mPageSize = 0x10;
                    v1->mAddrWidth = 1;
                    v1->mUnk_28 = 5;
                    v1->mUnk_40 = 0xf0;
                    break;
                case 0x2000:
                    v1->mPageSize = 0x20;
                    v1->mAddrWidth = 2;
                    v1->mUnk_28 = 5;
                    v1->mUnk_40 = 0;
                    break;
                case 0x10000:
                    v1->mPageSize = 0x80;
                    v1->mAddrWidth = 2;
                    v1->mUnk_28 = 0xa;
                    v1->mUnk_40 = 0;
                    break;
                default:
                    goto fail;
            }
            v1->mSectSize = v1->mPageSize;
            return;
        } else if (v3 == 2) {
            switch (v2) {
                case 0x40000:
                    v1->mUnk_2c = 0x19;
                    v1->mUnk_30 = 0x12c;
                    v1->mUnk_3c = 0x12c;
                    v1->mUnk_38 = 0x1388;
                    v1->mUnk_34 = 0x1388;
                    break;
                case 0x80000:
                case 0x100000:
                    v1->mUnk_2c = 0x19;
                    v1->mUnk_30 = 0x12c;
                    v1->mUnk_3c = 0x12c;
                    v1->mUnk_38 = 0x1388;
                    break;
                default:
                    goto fail;
            }
            v1->mSectSize = 0x10000;
            v1->mPageSize = 0x100;
            v1->mAddrWidth = 3;
            v1->mUnk_28 = 5;
            return;
        } else if (v3 == 3 && (v2 == 0x2000 || v2 == 0x8000)) {
            v1->mPageSize = v2;
            v1->mSectSize = v2;
            v1->mAddrWidth = 2;
            v1->mUnk_40 = 0;
            return;
        }
    fail:
        v1->mType = 0;
        v1->mTotalSize = 0;
        gAccessState.mCmd->mResult = 3;
        return;
    }
}
