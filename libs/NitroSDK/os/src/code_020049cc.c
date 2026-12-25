#include "code_020049cc.h"
#include "code_02004850.h"
#include "thread_scheduler.h"

s32 (*data_020c2c08)();

OSThread **data_020c2c0c;

void OSi_RescheduleThread(void) {
    OSThreadInfo *v1;
    OSThread *v2;
    OSThread *v3;
    s32 (*v4)();
    void (*v5)();

    v1 = &OSi_ThreadInfo;
    if (OSi_RescheduleCount) {
        return;
    }
    if (v1->mUnk_02 != 0 || OS_GetProcMode() == 0x12) {
        v1->mUnk_00 = 1;
        return;
    }
    v2 = *data_020c2c0c;
    v3 = OS_SelectThread();
    if (v2 == v3) {
        return;
    }
    if (!v3) {
        return;
    }
    if (v2->mState != 2 && OS_SaveContext(v2)) {
        return;
    }
    v4 = data_020c2c08;
    if (v4 != 0) {
        v4(v2, v3);
    }
    v5 = v1->mUnk_0c;
    if (v5 != 0) {
        v5(v2, v3);
    }
    OSi_ThreadInfo.mUnk_04 = v3;
    OS_LoadContext((u8 *) v3);
}
