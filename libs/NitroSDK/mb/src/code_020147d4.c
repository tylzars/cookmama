#include "code_020147d4.h"
#include "code_02004ae4.h"
#include "code_02004b18.h"
#include "code_02004d2c.h"
#include "code_020145a8.h"
#include "code_0201478c.h"
#include "code_0201485c.h"
#include "thread_scheduler_2.h"

// non-matching: regs, sched: 7 words differ (first +0x38)
void MBi_InitTaskThread(Unk02011324D *a0, u32 a1) {
    s32 v1;
    s32 v2;
    struct Unk020c6160 *va0;
    va0 = (struct Unk020c6160 *) a0;

    v1 = OS_DisableInterrupts();
    if (!mbi_task_work) {
        mbi_task_work = va0;
        MBi_InitTaskInfo(&va0->mUnk_c4);
        va0->mUnk_c0 = 0;
        v2 = (a1 - 0xe4) & ~3;
        func_02004d2c(va0, func_0201485c, va0, (s32) ((u8 *) va0 + (v2 + 0xe4)), v2, 0);
        OS_WakeupThreadDirect((OSThread *) va0);
    }
    OS_RestoreInterrupts(v1);
}
