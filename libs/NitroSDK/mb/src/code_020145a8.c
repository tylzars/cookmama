#include "code_020145a8.h"
#include "code_02004ae4.h"
#include "code_02004b18.h"
#include "code_02004d2c.h"
#include "code_02006440.h"
#include "code_0201478c.h"
#include "thread_scheduler_2.h"

Unk02011324D *mbi_task_work;

void MBi_SetTask(Unk0200fbc4F *a0, void (*a1)(), void (*a2)(), u32 a3) {
    u32 v1;
    Unk02011324D *v2;
    u32 v3;
    s32 v4;
    Unk0200fbc4F *v5;
    Unk0200fbc4F *v6;

    v1 = a3;
    v2 = mbi_task_work;
    if (MBi_IsTaskAvailable() == 0) {
        OS_Terminate();
    }
    if (a0->mUnk_04a != 0) {
        OS_Terminate();
    }
    if (v1 > 0x1f) {
        v3 = OS_GetThreadPriority(&v2->mUnk_00);
        if (v1 == 0x20) {
            if (v3 != 0) {
                v1 = v3 - 1;
            } else {
                v1 = 0;
            }
        } else if (v1 == 0x21) {
            if (v3 < 0x1f) {
                v1 = v3 + 1;
            } else {
                v1 = 0x1f;
            }
        } else if (v1 == 0x22) {
            v1 = v3;
        } else {
            v1 = 0x1f;
        }
    }
    v4 = OS_DisableInterrupts();
    a0->mUnk_04a = 1;
    a0->mUnk_04b = v1;
    a0->mUnk_08 = a1;
    a0->mUnk_0c = a2;
    if (!v2->mUnk_c0) {
        if (a0 == &v2->mUnk_c4) {
            mbi_task_work = 0;
        }
        v2->mUnk_c0 = a0;
        OS_WakeupThreadDirect(&v2->mUnk_00);
    } else {
        v5 = v2->mUnk_c0;
        if (a0 == &v2->mUnk_c4) {
            while (v5->mUnk_00 != 0) {
                v5 = v5->mUnk_00;
            }
            v5->mUnk_00 = a0;
            mbi_task_work = 0;
        } else if (v5->mUnk_04b > v1) {
            v2->mUnk_c0 = a0;
            a0->mUnk_00 = v5;
        } else {
            while ((v6 = v5->mUnk_00) != 0 && v6->mUnk_04b <= v1) {
                v5 = v6;
            }
            a0->mUnk_00 = v6;
            v5->mUnk_00 = a0;
        }
    }
    OS_RestoreInterrupts(v4);
}

void MBi_EndTaskThread(void (*done)()) {
    s32 v1;

    v1 = OS_DisableInterrupts();
    if (MBi_IsTaskAvailable() != 0) {
        MBi_SetTask(&mbi_task_work->mUnk_c4, 0, done, 0);
    }
    OS_RestoreInterrupts(v1);
}
