#include "code_0201485c.h"
#include "code_02004918.h"
#include "code_02004b18.h"
#include "code_02004d00.h"
#include "code_02004d2c.h"
#include "thread_scheduler_2.h"

// non-matching: size: 20 bytes smaller (0x104 vs 0x118); 45 words differ (first +0x8)
void func_0201485c(struct Unk020c6160 *a0) {
    struct Unk0201478c *v1;
    s32 v2;
    struct Unk0201478c *v3;
    s32 (*v4)();
    s32 v5;
    s32 (*v6)();
    u32 v7;
    s32 v8;

    v1 = &a0->mUnk_c4;
    while (TRUE) {
        v2 = OS_DisableInterrupts();
        while (!a0->mUnk_c0) {
            OS_SetThreadPriority((OSThread *) a0, 0);
            OS_SleepThread(0);
        }
        v3 = a0->mUnk_c0;
        a0->mUnk_c0 = a0->mUnk_c0->mUnk_00;
        OS_SetThreadPriority((OSThread *) a0, v3->mUnk_04 >> 1);
        OS_RestoreInterrupts(v2);
        v4 = v3->mUnk_08;
        if (v4 != 0) {
            v4(v3);
        }
        v5 = OS_DisableInterrupts();
        v6 = v3->mUnk_0c;
        v7 = OS_GetThreadPriority((OSThread *) a0);
        v8 = !a0->mUnk_c0 ? 0 : v7 < (u32) (a0->mUnk_c0->mUnk_04 >> 1) ? a0->mUnk_c0->mUnk_04 >> 1 : v7;
        if (v8 != v7) {
            OS_SetThreadPriority((OSThread *) a0, v8);
        }
        v3->mUnk_00 = 0;
        v3->mUnk_04 = v3->mUnk_04 & ~1;
        if (v6 != 0) {
            v6(v3);
        }
        if (v3 != v1) {
            OS_RestoreInterrupts(v5);
            continue;
        }
        break;
    }
    OS_ExitThread();
}
