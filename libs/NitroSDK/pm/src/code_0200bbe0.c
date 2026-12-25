#include "code_0200bbe0.h"
#include "code_0200563c.h"
#include "code_0200622c.h"
#include "code_02007f64.h"
#include "code_02007f70.h"
#include "power_request_lock_and_callback.h"
#include "thread_scheduler_2.h"

// non-matching: size: 4 bytes larger (0xc8 vs 0xc4); 11 words differ (first +0x68)
void PM_Init(void) {
    s32 v1;
    s32 v2;

    if (data_020c4c0c != 0) {
        return;
    }
    data_020c4c0c = 1;
    (*(struct Unk020c4c24 *) &PMi_Work).mUnk_00 = 0;
    (*(struct Unk020c4c24 *) &PMi_Work).mUnk_04 = 0;
    func_02007f64();
    while (PXI_IsCallbackReady(8, 1) == 0) {
    }
    PXI_SetFifoRecvCallback(8, (PXIFifoCallback) func_0200bbe0);
    v1 = 0;
    do {
        v2 = v1 << 3;
        v1++;
        *(u16 *) ((u8 *) PMi_RegisterBuffer + v2) = 0;
    } while (v1 < 5);
    func_020057c8((OSMutex *) &data_020c4c34);
    PMi_LCDCount = *(volatile s32 *) 0x27ffc3c;
}

void func_0200bbe0(s32 a0, s32 a1, s32 a2, s32 a3) {
    u16 v1;
    u16 v2;
    s32 *v3;
    s32 v4;
    u16 *v5;
    u16 v6;

    if (a2 != 0) {
        PMi_CallCallbackAndUnlock(2);
        return;
    }
    v1 = (a1 & 0x7f00) >> 8;
    v2 = a1 & 0xff;
    if (v1 >= 0x70 && v1 <= 0x74) {
        v4 = v1 - 0x70;
        v5 = data_020c4c50[v4].mUnk_00;
        v6 = v2 & 0xff;
        if (v5) {
            *v5 = v6;
        }
        PMi_RegisterBuffer[v4].mUnk_00 = 1;
        v2 = 0;
    } else if (v1 == 0x60) {
        PMi_SyncFlag = 1;
    } else if (v1 == 0x62) {
        PMi_SleepEndFlag = 1;
    } else if (v1 == 0x67) {
        v3 = PMi_Work.mUnk_0c;
        if (v3) {
            *v3 = v2;
        }
        v2 = 0;
    }
    PMi_CallCallbackAndUnlock(v2);
}
