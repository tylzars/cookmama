#include "code_0200d360.h"
#include "card_backup_identify_and_requests.h"
#include "code_0200386c.h"
#include "code_02004850.h"
#include "code_02004ae4.h"
#include "code_02004b18.h"
#include "code_02006c1c.h"
#include "code_0200c768.h"
#include "code_0200ca98.h"
#include "code_0200d6f4.h"
#include "code_0200d794.h"
#include "code_0200da90.h"
#include "dma_and_halfword_copy_and_fill.h"
#include "thread_scheduler_2.h"

void func_0200d69c(void) {
    CARDiCommon *const d = &gAccessState;
    u32 v1;

    MIi_CardDmaCopy32(d->mDma, (void *) 0x4100010, d->mDst, 0x200);
    v1 = d->mSrc;
    CARDi_SetRomOp((v1 >> 8) | 0xb7000000, v1 << 0x18);
    *(volatile s32 *) 0x40001a4 = (*(struct Unk0200d69cZ *) &data_020c5340).mUnk_04;
}

static inline void card_end_request(void) {
    CARDiCommon *const d = &gAccessState;
    void (*v5)(void *);
    void *v6;
    s32 v7;

    func_0200da90(CARDi_ReadRomIDCore());
    d->mCmd->mResult = 0;
    v5 = d->mCallback;
    v6 = d->mCallbackArg;
    v7 = OS_DisableInterrupts();
    d->mFlag &= ~0x4c;
    OS_WakeupThread(&d->mBusyQ);
    if ((d->mFlag & 0x10) != 0) {
        OS_WakeupThreadDirect(&d->mThread);
    }
    OS_RestoreInterrupts(v7);
    if (v5 != 0) {
        v5(v6);
    }
}

void func_0200d5bc(void) {
    MI_StopDma(gAccessState.mDma);
    gAccessState.mSrc += 0x200;
    gAccessState.mDst += 0x200;
    gAccessState.mLen -= 0x200;
    if (gAccessState.mLen == 0) {
        OS_DisableIrqMask(0x80000);
        OS_ResetRequestIrqMask(0x80000);
        card_end_request();
        return;
    }
    func_0200d69c();
}

s32 func_0200d460(struct Unk0200d794Z *a0) {
    CARDiCommon *const d = &gAccessState;
    u32 v1 = (u32) d->mDst;
    u32 v2 = d->mLen;
    s32 v3 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    u32 v6;
    s32 v7;
    u32 v8;

    if ((v1 & 3) == 0 && d->mDma <= 3) {
        v6 = OS_GetDTCMAddress();
        v7 = 1;
        v8 = v3;
        if (v1 + v2 > (u32) OS_IrqHandler) {
            if (v1 < 0x2000000) {
                v8 = 1;
            }
        }
        if (v8 == 0) {
            if (v6 >= v1 + v2 || v6 + 0x4000 <= v1) {
                v7 = 0;
            }
        }
        if (v7 == 0) {
            v5 = 1;
        }
    }
    if (v5 != 0) {
        if (((d->mSrc | v2) & 0x1ff) == 0) {
            v4 = 1;
        }
    }
    if (v4 != 0 && v2 != 0) {
        v3 = 1;
    }
    a0->mUnk_04 = (*(volatile s32 *) 0x27ffe60 & ~0x7000000) | 0xa1000000;
    if (v3 != 0) {
        v8 = OS_DisableInterrupts();
        IC_InvalidateRange(v1, v2);
        if ((v1 & 0x1f) != 0) {
            v1 -= v1 & 0x1f;
            DC_StoreRange((void *) v1, 0x20);
            DC_StoreRange((void *) (v1 + v2), 0x20);
            v2 += 0x20;
        }
        DC_InvalidateRange((void *) v1, v2);
        DC_WaitWriteBufferEmpty();
        OS_SetIrqFunction(0x80000, (void (*)())((s32) func_0200d5bc));
        OS_ResetRequestIrqMask(0x80000);
        OS_EnableIrqMask(0x80000);
        OS_RestoreInterrupts(v8);
        func_0200d69c();
    }
    return v3;
}

void func_0200d360(struct Unk0200d794Z *a0) {
    u32 v5;
    u32 v6;
    u32 v3;
    u32 v2;
    CARDiCommon *const d = &gAccessState;
    u32 *v4;
    u32 *v1 = a0->mUnk_20;

    while (TRUE) {
        v2 = d->mSrc;
        v3 = v2 & ~0x1ff;
        if (v3 != v2 || ((u32) (v4 = (u32 *) d->mDst) & 3) != 0 || d->mLen < 0x200) {
            v4 = v1;
            a0->mUnk_08 = v3;
        }
        CARDi_SetRomOp((v3 >> 8) | 0xb7000000, v3 << 0x18);
        v5 = 0;
        *(volatile u32 *) 0x40001a4 = a0->mUnk_04;
        for (;;) {
            v6 = *(volatile u32 *) 0x40001a4;
            if (v6 & 0x800000) {
                v3 = *(volatile u32 *) 0x4100010;
                if (0x200 > v5) {
                    v4[v5] = v3;
                    v5++;
                }
            }
            if ((v6 & 0x80000000) == 0) {
                break;
            }
        }
        if (v4 == (u32 *) d->mDst) {
            gAccessState.mSrc += 0x200;
            gAccessState.mDst += 0x200;
            gAccessState.mLen -= 0x200;
            if (gAccessState.mLen == 0) {
                return;
            }
        } else if (func_0200d794(a0) == 0) {
            return;
        }
    }
}
