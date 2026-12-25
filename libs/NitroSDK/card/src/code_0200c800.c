#include "code_0200c800.h"
#include "code_02004850.h"
#include "code_02004918.h"
#include "code_02004ae4.h"
#include "code_02004b18.h"
#include "code_02004d2c.h"
#include "code_0200622c.h"
#include "code_02006440.h"
#include "code_02007f70.h"
#include "code_020084c8.h"
#include "code_0200c768.h"
#include "code_0200d82c.h"
#include "thread_scheduler_2.h"

// non-matching: size: 8 bytes larger (0x50 vs 0x48); 13 words differ (first +0x8)
void func_0200ca50(void (*a0)()) {
    OS_SetThreadPriority((OSThread *) ((s32) &gAccessState + 0x44), *(s32 *) ((u8 *) &gAccessState + 0x108));
    *(s32 *) ((u8 *) &gAccessState + 0x104) = (s32) &gAccessState + 0x44;
    *(s32 *) ((u8 *) &gAccessState + 0x40) = (s32) a0;
    *(s32 *) ((u8 *) &gAccessState + 0x114) |= 8;
    OS_WakeupThreadDirect((OSThread *) ((s32) &gAccessState + 0x44));
}

// non-matching: size: 4 bytes smaller (0x98 vs 0x9c); 7 words differ (first +0x3c)
void func_0200c9b4(u32 a0, u32 a1) {
    struct Unk0200c9b4Y *v1;
    s32 v2;
    struct Unk0200c9b4Z *v3;

    v1 = (struct Unk0200c9b4Y *) (&gAccessState);
    v2 = OS_DisableInterrupts();
    if (v1->mUnk_08 == a0) {
        if (v1->mUnk_18 != a1) {
            func_02006440();
        }
    } else {
        if (v1->mUnk_08 != -3) {
            v3 = &v1->mUnk_10;
            do {
                OS_SleepThread((OSThreadQueue *) v3);
            } while (v1->mUnk_08 != -3);
        }
        v1->mUnk_08 = a0;
        v1->mUnk_18 = a1;
    }
    v1->mUnk_0c = v1->mUnk_0c + 1;
    *v1->mUnk_00 = 0;
    OS_RestoreInterrupts(v2);
}

// non-matching: size: 4 bytes smaller (0xa0 vs 0xa4); 11 words differ (first +0x18)
void func_0200c910(u32 a0, u32 a1) {
    struct Unk0200c910Z *v1;
    s32 v2;

    v1 = (struct Unk0200c910Z *) (&gAccessState);
    v2 = OS_DisableInterrupts();
    if (v1->mUnk_08 == a0 && v1->mUnk_0c != 0) {
        if (v1->mUnk_18 != a1) {
            func_02006440();
        }
        v1->mUnk_0c = v1->mUnk_0c - 1;
        if (v1->mUnk_0c == 0) {
            v1->mUnk_08 = -3;
            v1->mUnk_18 = 0;
            OS_WakeupThread((OSThreadQueue *) ((struct Unk020054b8 *) v1->mUnk_10));
        }
    } else {
        func_02006440();
    }
    *v1->mUnk_00 = 0;
    OS_RestoreInterrupts(v2);
}

// non-matching: order: 5 words differ (first +0xc)
void func_0200c810(void) {
    struct Unk020c4d00 *v1;
    void *v2;
    s32 v3;

    v1 = &gAccessState;
    v2 = data_020c4ca0;
    v1->mUnk_08 = -3;
    v1->mUnk_0c = 0;
    v1->mUnk_18 = 0;
    v1->mUnk_00 = v2;
    MIi_CpuClearFast(0, v2, 0x60);
    DC_FlushRange(data_020c4ca0, 0x60);
    if (*(vu16 *) 0x27ffc40 != 2) {
        MI_CpuCopy8((void *) 0x27ffe00, (void *) 0x27ffa80, 0x160);
    }
    v1->mUnk_14 = 0;
    v1->mUnk_10 = v1->mUnk_14;
    v1->mUnk_110 = 0;
    v1->mUnk_10c = v1->mUnk_110;
    v1->mUnk_108 = 4;
    func_02004d2c(&v1->mUnk_44, func_0200d980, 0, (s32) (&data_020c5320), 0x400, v1->mUnk_108);
    OS_WakeupThreadDirect((OSThread *) (&v1->mUnk_44));
    PXI_SetFifoRecvCallback(0xb, (PXIFifoCallback) func_0200d9dc);
    v3 = *(vu16 *) 0x27ffc40;
    if (v3 == 2) {
        return;
    }
    func_0200c7c4(1);
}

s32 func_0200c800(void) {
    return data_020c4c9c;
}
