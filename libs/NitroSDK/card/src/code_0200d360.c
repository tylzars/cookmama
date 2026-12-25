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

// non-matching: size: 12 bytes larger (0x64 vs 0x58); 14 words differ (first +0x0)
void func_0200d69c(void) {
    u32 v1;

    MIi_CardDmaCopy32(gAccessState.mUnk_28, (void *) 0x4100010, gAccessState.mUnk_20, 0x200);
    v1 = (*(struct Unk0200d69cY *) &gAccessState).mUnk_1c;
    CARDi_SetRomOp((v1 >> 8) | 0xb7000000, v1 << 0x18);
    *(volatile s32 *) 0x40001a4 = (*(struct Unk0200d69cZ *) &data_020c5340).mUnk_04;
}

// non-matching: regs, sched: 10 words differ (first +0x14)
void func_0200d5bc(void) {
    struct Unk0200d5bcZ *v1;
    s32 v2;
    s32 v3;
    struct Unk0200d5bcZ *v4;
    s32 (*v5)();
    s32 v6;
    s32 v7;

    MI_StopDma(gAccessState.mUnk_28);
    v1 = (struct Unk0200d5bcZ *) (&gAccessState);
    v2 = v1->mUnk_24 - 0x200;
    v3 = v1->mUnk_20 + 0x200;
    v1->mUnk_1c = v1->mUnk_1c + 0x200;
    v1->mUnk_20 = v3;
    v1->mUnk_24 = v2;
    if (v2 == 0) {
        OS_DisableIrqMask(0x80000);
        OS_ResetRequestIrqMask(0x80000);
        v4 = (struct Unk0200d5bcZ *) (&gAccessState);
        func_0200da90(CARDi_ReadRomIDCore());
        *v4->mUnk_00 = 0;
        v5 = v4->mUnk_38;
        v6 = v4->mUnk_3c;
        v7 = OS_DisableInterrupts();
        v4->mUnk_114 = v4->mUnk_114 & ~0x4c;
        OS_WakeupThread((OSThreadQueue *) ((struct Unk020054b8 *) v4->mUnk_10c));
        if ((v4->mUnk_114 & 0x10) != 0) {
            OS_WakeupThreadDirect((OSThread *) v4->mUnk_44);
        }
        OS_RestoreInterrupts(v7);
        if (v5 == 0) {
            return;
        }
        v5(v6);
        return;
    }
    func_0200d69c();
}

// non-matching: size, frame: 16 bytes larger (0x16c vs 0x15c); 61 words differ (first +0x0)
s32 func_0200d460(s32 a0) {
    s32 v1;
    u32 v2;
    s32 v3;
    s32 v4;
    s32 v5;
    u32 v6;
    u32 v7;
    s32 v8;
    s32 v9;
    s32 v10;
    s32 v11;

    v1 = 0;
    v2 = *(s32 *) ((u8 *) &gAccessState + 0x20);
    v3 = 0;
    v4 = 0;
    v5 = *(s32 *) ((u8 *) &gAccessState + 0x24);
    if ((v2 & 3) == 0 && (u32) * (s32 *) ((u8 *) &gAccessState + 0x28) <= 3) {
        v6 = OS_GetDTCMAddress();
        v7 = v2 + v5;
        v8 = 1;
        v9 = 0;
        if (v7 > (u32) (s32) OS_IrqHandler && v2 < 0x2000000) {
            v9 = 1;
        }
        if (v9 == 0 && (v6 >= v7 || (u32) (v6 + 0x4000) <= v2)) {
            v8 = 0;
        }
        if (v8 == 0) {
            v4 = 1;
        }
    }
    if (v4 != 0 && ((*(s32 *) ((u8 *) &gAccessState + 0x1c) | v5) & 0x1ff) == 0) {
        v3 = 1;
    }
    if (v3 != 0 && v5 != 0) {
        v1 = 1;
    }
    *(s32 *) ((u8 *) a0 + 4) = (*(volatile s32 *) 0x27ffe60 & ~0x7000000) | 0xa1000000;
    if (v1 != 0) {
        v10 = OS_DisableInterrupts();
        IC_InvalidateRange(v2, v5);
        v11 = v2 & 0x1f;
        if (v11 != 0) {
            v2 -= v11;
            DC_StoreRange((void *) v2, 0x20);
            DC_StoreRange((void *) (v2 + v5), 0x20);
            v5 += 0x20;
        }
        DC_InvalidateRange((void *) v2, v5);
        DC_WaitWriteBufferEmpty();
        OS_SetIrqFunction(0x80000, (void (*)())((s32) func_0200d5bc));
        OS_ResetRequestIrqMask(0x80000);
        OS_EnableIrqMask(0x80000);
        OS_RestoreInterrupts(v10);
        func_0200d69c();
    }
    return v1;
}

// non-matching: size: 16 bytes larger (0x110 vs 0x100); 35 words differ (first +0xc)
void func_0200d360(struct Unk0200d794Z *a0) {
    s32 v1;
    s32 v2;
    u32 v3;
    s32 v4;
    u32 v5;
    s32 v6;
    s32 v7;
    s32 v8;
    s32 v9;

    v1 = (s32) a0 + 0x20;
    while (TRUE) {
        v2 = *(s32 *) ((u8 *) &gAccessState + 0x1c);
        v3 = v2 & ~0x1ff;
        if (v3 == v2) {
            v4 = *(s32 *) ((u8 *) &gAccessState + 0x20);
            if ((v4 & 3) != 0 || (u32) * (s32 *) ((u8 *) &gAccessState + 0x24) < 0x200) {
                v4 = v1;
                *(s32 *) ((u8 *) a0 + 8) = v3;
            }
        } else {
            v4 = v1;
            *(s32 *) ((u8 *) a0 + 8) = v3;
        }
        CARDi_SetRomOp((v3 >> 8) | 0xb7000000, v3 << 0x18);
        v5 = 0;
        *(volatile s32 *) 0x40001a4 = *(s32 *) ((u8 *) a0 + 4);
        do {
            v6 = *(volatile s32 *) 0x40001a4;
            if ((v6 & 0x800000) != 0) {
                v7 = *(volatile s32 *) 0x4100010;
                if (v5 < 0x200) {
                    *(s32 *) ((u8 *) v4 + (v5 << 2)) = v7;
                    v5++;
                }
            }
        } while ((v6 & 0x80000000) != 0);
        if (v4 == *(s32 *) ((u8 *) &gAccessState + 0x20)) {
            v8 = *(s32 *) ((u8 *) &gAccessState + 0x24) - 0x200;
            v9 = *(s32 *) ((u8 *) &gAccessState + 0x20) + 0x200;
            *(s32 *) ((u8 *) &gAccessState + 0x1c) += 0x200;
            *(s32 *) ((u8 *) &gAccessState + 0x20) = v9;
            *(s32 *) ((u8 *) &gAccessState + 0x24) = v8;
            if (v8 == 0) {
                break;
            }
            continue;
        }
        if (func_0200d794(a0) == 0) {
            return;
        }
    }
}
