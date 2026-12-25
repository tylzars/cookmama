#include "code_020129bc.h"
#include "code_02004b18.h"
#include "code_0200e04c.h"
#include "code_0200efa4.h"
#include "code_020145a8.h"
#include "code_0201478c.h"
#include "multiboot_communication.h"

s32 MBi_CallReset(void) {
    s32 v1;

    v1 = WM_Reset(p_mbi_param->mCommandCallback);
    MBi_CheckWmErrcode(1, v1);
    if (v1 == 2) {
        v1 = 0;
    }
    return v1;
}

void MBi_OnReset(void) {
    MBi_CallReset();
}

u32 MBi_CommEnd(void) {
    s32 v1;
    s32 v2;
    MBiParam *v3;

    v1 = 1;
    v2 = OS_DisableInterrupts();
    v3 = p_mbi_param;
    if (v3->mResetting == 0) {
        v3->mRepeatScan = 0;
        p_mbi_param->mResetting = v1;
        if (MBi_IsTaskAvailable() != 0) {
            MBi_EndTaskThread(MBi_OnReset);
            v1 = 0;
        } else {
            v1 = MBi_CallReset();
        }
    }
    OS_RestoreInterrupts(v2);
    return v1;
}
