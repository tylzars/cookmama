#include "code_02004b18.h"
#include "code_02004850.h"
#include "code_02004858.h"
#include "code_020049cc.h"
#include "code_02004f90.h"
#include "code_02005040.h"
#include "code_020050f8.h"
#include "code_0200563c.h"
#include "code_02006440.h"
#include "thread_scheduler_2.h"

void OSi_ExitThread(u32 a0) {
    struct Unk0200563c *v1;
    s32 (*v2)();

    v1 = *data_020c2c0c;
    v2 = v1->mUnk_9c.mUnk_18;
    if (v2 != 0) {
        v1->mUnk_9c.mUnk_18 = 0;
        v2(a0, 0);
        OS_DisableInterrupts();
    }
    func_02004bec();
}

void func_02004bec(void) {
    struct Unk0200563c *v1;
    struct Unk02005070 *v2;

    v1 = *data_020c2c0c;
    OS_DisableScheduler();
    func_02005684(v1);
    v2 = v1->mUnk_78;
    if (v2 != 0) {
        func_02005070(v2, v1);
    }
    OSi_RemoveThreadFromList((OSThread *) v1);
    v1->mUnk_64 = 2;
    OS_WakeupThread((OSThreadQueue *) (&v1->mUnk_9c));
    OS_EnableScheduler();
    OSi_RescheduleThread();
    func_02006440();
}

void OS_SleepThread(OSThreadQueue *a0) {
    s32 v1;
    struct Unk0200563c *v2;

    v1 = OS_DisableInterrupts();
    v2 = *data_020c2c0c;
    if (((void *) a0) != 0) {
        v2->mUnk_78 = ((void *) a0);
        func_020050f8(((void *) a0), v2);
    }
    v2->mUnk_64 = 0;
    OSi_RescheduleThread();
    OS_RestoreInterrupts(v1);
}

// non-matching: regs, order: 3 words differ (first +0xc)
void OS_WakeupThread(OSThreadQueue *a0) {
    s32 v1;
    s32 v2;
    struct Unk020050c4 *v3;

    v1 = (s32) ((struct Unk020054b8 *) a0)->mUnk_00;
    v2 = OS_DisableInterrupts();
    if (v1 != 0) {
        switch (v1) {
            case 0:
                break;
            default:
                do {
                    v3 = func_020050c4(((struct Unk020054b8 *) a0));
                    v3->mUnk_64 = 1;
                    v3->mUnk_78 = 0;
                    v3->mUnk_80 = 0;
                    v3->mUnk_7c = v3->mUnk_80;
                } while (((struct Unk020054b8 *) a0)->mUnk_00 != 0);
                break;
        }
        ((struct Unk020054b8 *) a0)->mUnk_04 = 0;
        ((struct Unk020054b8 *) a0)->mUnk_00 = ((struct Unk020054b8 *) a0)->mUnk_04;
        OSi_RescheduleThread();
    }
    OS_RestoreInterrupts(v2);
}
