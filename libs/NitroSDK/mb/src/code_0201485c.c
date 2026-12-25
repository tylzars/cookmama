#include "code_0201485c.h"
#include "code_02004918.h"
#include "code_02004b18.h"
#include "code_02004d00.h"
#include "code_02004d2c.h"
#include "thread_scheduler_2.h"

void func_0201485c(Unk02011324D *a0) {
    s32 v2;
    Unk0200fbc4F *v3;
    void (*v4)();
    s32 v5;
    void (*v6)();
    u32 v7;
    s32 v8;

    while (TRUE) {
        v2 = OS_DisableInterrupts();
        while (!a0->mUnk_c0) {
            OS_SetThreadPriority(&a0->mUnk_00, 0);
            OS_SleepThread(0);
        }
        v3 = a0->mUnk_c0;
        a0->mUnk_c0 = a0->mUnk_c0->mUnk_00;
        OS_SetThreadPriority(&a0->mUnk_00, v3->mUnk_04b);
        OS_RestoreInterrupts(v2);
        v4 = v3->mUnk_08;
        if (v4 != 0) {
            v4(v3);
        }
        v5 = OS_DisableInterrupts();
        v6 = v3->mUnk_0c;
        v7 = OS_GetThreadPriority(&a0->mUnk_00);
        v8 = !a0->mUnk_c0 ? 0 : v7 < a0->mUnk_c0->mUnk_04b ? a0->mUnk_c0->mUnk_04b : v7;
        if (v8 != v7) {
            OS_SetThreadPriority(&a0->mUnk_00, v8);
        }
        v3->mUnk_00 = 0;
        v3->mUnk_04a = 0;
        if (v6 != 0) {
            v6(v3);
        }
        if (v3 != &a0->mUnk_c4) {
            OS_RestoreInterrupts(v5);
            continue;
        }
        break;
    }
    OS_ExitThread();
}
