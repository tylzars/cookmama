#include "code_0200bbe0.h"
#include "code_0200563c.h"
#include "code_0200622c.h"
#include "code_02007f64.h"
#include "code_02007f70.h"
#include "power_request_lock_and_callback.h"
#include "thread_scheduler_2.h"

PMData16 PMi_RegisterBuffer[4];

volatile s32 PMi_SyncFlag;
volatile s32 PMi_SleepEndFlag;
u32 PMi_LCDCount;
PMiWork PMi_Work;

u16 data_020c4c0c;
OSMutex data_020c4c34;

void PM_Init(void) {
    s32 v1;

    if (data_020c4c0c != 0) {
        return;
    }
    data_020c4c0c = 1;
    PMi_Work.mLock = 0;
    PMi_Work.mCallback = 0;
    PXI_Init();
    while (PXI_IsCallbackReady(8, 1) == 0) {
    }
    PXI_SetFifoRecvCallback(8, PMi_CommonCallback);
    for (v1 = 0; v1 < 5; v1++) {
        PMi_RegisterBuffer[v1].mFlag = 0;
    }
    OS_InitMutex(&data_020c4c34);
    PMi_LCDCount = *PM_SHARED_FRAME_COUNT;
}

void PMi_CommonCallback(s32 tag, s32 data, s32 err, s32 a3) {
    u16 v1;
    u16 v2;
    u32 *v3;
    s32 v4;
    u16 *v5;
    u16 v6;

    if (err != 0) {
        PMi_CallCallbackAndUnlock(2);
        return;
    }
    v1 = (data & 0x7f00) >> 8;
    v2 = data & 0xff;
    if (v1 >= 0x70 && v1 <= 0x74) {
        v4 = v1 - 0x70;
        v5 = PMi_RegisterBuffer[v4].mBuffer;
        v6 = v2 & 0xff;
        if (v5) {
            *v5 = v6;
        }
        PMi_RegisterBuffer[v4].mFlag = 1;
        v2 = 0;
    } else if (v1 == 0x60) {
        PMi_SyncFlag = 1;
    } else if (v1 == 0x62) {
        PMi_SleepEndFlag = 1;
    } else if (v1 == 0x67) {
        v3 = PMi_Work.mWork;
        if (v3) {
            *v3 = v2;
        }
        v2 = 0;
    }
    PMi_CallCallbackAndUnlock(v2);
}
