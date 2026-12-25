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

void func_0200d250(CARDiCommon *a0) {
    struct Unk0200d794Z *v1;
    struct Unk0200d250Z *v2;
    s32 (*v3)();
    s32 v4;
    s32 v5;

    v1 = &data_020c5340;
    if (func_0200d794(v1) != 0) {
        v1->mUnk_00(v1);
    }
    v2 = (struct Unk0200d250Z *) (&gAccessState);
    func_0200da90(CARDi_ReadRomIDCore());
    *v2->mUnk_00 = 0;
    v3 = v2->mUnk_38;
    v4 = v2->mUnk_3c;
    v5 = OS_DisableInterrupts();
    v2->mUnk_114 = v2->mUnk_114 & ~0x4c;
    OS_WakeupThread((OSThreadQueue *) ((struct Unk020054b8 *) v2->mUnk_10c));
    if ((v2->mUnk_114 & 0x10) != 0) {
        OS_WakeupThreadDirect((OSThread *) v2->mUnk_44);
    }
    OS_RestoreInterrupts(v5);
    if (v3 == 0) {
        return;
    }
    v3(v4);
}

void func_0200d128(u32 a0, u32 a1, u8 *a2, u32 a3, void (*a4)(void *), void *a5, s32 a6) {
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
    v1->mCallback = a4;
    v1->mCallbackArg = a5;
    OS_RestoreInterrupts(v3);
    v1->mDma = a0;
    v1->mSrc = a1 + data_020c5320;
    v1->mDst = a2;
    v1->mLen = a3;
    if (a0 <= 3) {
        MI_StopDma(a0);
    }
    if (func_0200d460(v2) != 0) {
        if (a6 != 0) {
            return;
        }
        func_0200d098();
        return;
    }
    if (a6 != 0) {
        func_0200ca50(func_0200d250);
        return;
    }
    v1->mCurTh = (OSThread *) OSi_ThreadInfo.mUnk_04;
    func_0200d250(v1);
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
    func_0200c810();
    data_020c5340.mUnk_00 = (void (*)(struct Unk0200d794Z *)) func_0200d08c();
    CARD_InitPulledOutCallback();
}

void func_0200d098(void) {
    func_0200c768();
}

s32 func_0200d08c(void) {
    return (s32) func_0200d360;
}

void func_0200ced0(CARDiCommon *a0) {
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

    v1 = a0->mReqType;
    v2 = a0->mReqMode;
    v3 = a0->mReqRetry;
    func_02000b44(0x2000b70);
    v4 = a0->mBackupCachePageBuf;
    v5 = 1;
    do {
        v6 = a0->mLen;
        v7 = a0->mCmd;
        if (v6 > 0x100) {
            v6 = 0x100;
        }
        v7->mLength = v6;
        if ((a0->mFlag & 0x40) != 0) {
            a0->mFlag = a0->mFlag & ~0x40;
            a0->mCmd->mResult = 7;
            break;
        }
        if (v2 == 0) {
            DC_InvalidateRange(a0->mBackupCachePageBuf, v6);
            a0->mCmd->mUnk_0c = (u8 *) a0->mSrc;
            a0->mCmd->mUnk_10 = v4;
        } else {
            u8 *v11 = a0->mBackupCachePageBuf;

            MI_CpuCopy8((void *) a0->mSrc, v11, v6);
            DC_FlushRange(a0->mBackupCachePageBuf, v6);
            DC_WaitWriteBufferEmpty();
            a0->mCmd->mUnk_0c = v11;
            a0->mCmd->mUnk_10 = a0->mDst;
        }
        if (func_0200d82c(a0, v1, v3) != 0) {
            if (v2 == 2) {
                if (func_0200d82c(a0, 9, v5) == 0) {
                    break;
                }
            } else if (v2 == 0) {
                MI_CpuCopy8(a0->mBackupCachePageBuf, a0->mDst, v6);
            }
        } else {
            break;
        }
        a0->mSrc = a0->mSrc + v6;
        a0->mDst = a0->mDst + v6;
        a0->mLen = a0->mLen - v6;
    } while (a0->mLen != 0);
    v8 = a0->mCallback;
    v9 = a0->mCallbackArg;
    v10 = OS_DisableInterrupts();
    a0->mFlag = a0->mFlag & ~0x4c;
    OS_WakeupThread(&a0->mBusyQ);
    if ((a0->mFlag & 0x10) != 0) {
        OS_WakeupThreadDirect(&a0->mThread);
    }
    OS_RestoreInterrupts(v10);
    if (v8 == 0) {
        return;
    }
    v8(v9);
}

s32 func_0200cddc(u16 *a0, u16 *a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7, s32 a8) {
    struct Unk0200cddcY *v1;
    s32 v2;
    struct Unk0200cddcZ *v3;

    v1 = (struct Unk0200cddcY *) (&gAccessState);
    func_02000b44(0x2000b70);
    v2 = OS_DisableInterrupts();
    if ((v1->mUnk_114 & 4) != 0) {
        v3 = &v1->mUnk_10c;
        do {
            OS_SleepThread((OSThreadQueue *) v3);
        } while ((v1->mUnk_114 & 4) != 0);
    }
    v1->mUnk_114 = v1->mUnk_114 | 4;
    v1->mUnk_38 = a3;
    v1->mUnk_3c = a4;
    OS_RestoreInterrupts(v2);
    v1->mUnk_1c = a0;
    v1->mUnk_20 = a1;
    v1->mUnk_24 = a2;
    v1->mUnk_2c = a6;
    v1->mUnk_30 = a7;
    v1->mUnk_34 = a8;
    if (a5 != 0) {
        func_0200ca50(func_0200ced0);
        return 1;
    }
    gAccessState.mCurTh = (OSThread *) OSi_ThreadInfo.mUnk_04;
    func_0200ced0((CARDiCommon *) v1);
    return *v1->mUnk_00 == 0;
}

s32 func_0200cc94(s32 a0) {
    CARDiCommon *v1;
    s32 v2;
    OSThreadQueue *v3;
    void (*v4)(void *);
    void *v5;
    s32 v6;

    v1 = &gAccessState;
    func_02000b44(0x2000b70);
    if (a0 == 0) {
        func_02006440();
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
    func_0200ca98(a0);
    gAccessState.mCurTh = (OSThread *) OSi_ThreadInfo.mUnk_04;
    func_0200d82c(v1, 2, 1);
    v1->mCmd->mUnk_0c = 0;
    v1->mCmd->mUnk_10 = v1->mBackupCachePageBuf;
    v1->mCmd->mLength = 1;
    func_0200d82c(v1, 6, 1);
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

s32 func_0200cc88(void) {
    return func_0200c768();
}

void func_0200ca98(s32 a0) {
    CardCommandArg *v1;
    s32 v2;
    s32 v3;

    v1 = gAccessState.mCmd;
    MI_CpuFill8(&v1->mTotalSize, 0, 0x48);
    v1->mType = a0;
    if (a0 != 0) {
        v2 = 1 << ((a0 >> 8) & 0xff);
        v3 = a0 & 0xff;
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
