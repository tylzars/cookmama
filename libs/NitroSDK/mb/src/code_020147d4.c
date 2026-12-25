#include "code_020147d4.h"
#include "code_02004ae4.h"
#include "code_02004b18.h"
#include "code_02004d2c.h"
#include "code_020145a8.h"
#include "code_0201478c.h"
#include "code_0201485c.h"
#include "thread_scheduler_2.h"

void MBi_InitTaskThread(Unk02011324D *a0, u32 a1) {
    s32 v1;
    s32 v2;

    v1 = OS_DisableInterrupts();
    if (!mbi_task_work) {
        mbi_task_work = (struct Unk020c6160 *) a0;
        MBi_InitTaskInfo(&a0->mUnk_c4);
        a0->mUnk_c0 = 0;
        v2 = (a1 - 0xe4) & ~3;
        func_02004d2c(&a0->mUnk_00, func_0201485c, a0, &a0->mUnk_e4[v2], v2, 0);
        OS_WakeupThreadDirect(&a0->mUnk_00);
    }
    OS_RestoreInterrupts(v1);
}
