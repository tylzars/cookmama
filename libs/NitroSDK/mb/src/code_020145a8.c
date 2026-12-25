#include "code_020145a8.h"
#include "code_02004ae4.h"
#include "code_02004b18.h"
#include "code_02004d2c.h"
#include "code_02006440.h"
#include "code_0201478c.h"
#include "thread_scheduler_2.h"

// non-matching: size: 8 bytes smaller (0x188 vs 0x190); 18 words differ (first +0xc4)
void MBi_SetTask(Unk0200fbc4F *a0, void *a1, void (*a2)(void), u32 a3) {
    u32 v1;
    struct Unk020c6160 *v2;
    u32 v3;
    s32 v4;
    struct Unk0201478c *v5;
    struct Unk0201478c *v6;
    struct Unk0201478c *v7;

    v1 = a3;
    v2 = mbi_task_work;
    if (MBi_IsTaskAvailable() == 0) {
        func_02006440();
    }
    if ((u32) (((struct Unk0201478c *) a0)->mUnk_04 << 0x1f) >> 0x1f != 0) {
        func_02006440();
    }
    if (v1 > 0x1f) {
        v3 = OS_GetThreadPriority((OSThread *) v2);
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
    ((struct Unk0201478c *) a0)->mUnk_04 = (((struct Unk0201478c *) a0)->mUnk_04 & ~1) | 1;
    ((struct Unk0201478c *) a0)->mUnk_04 = (((struct Unk0201478c *) a0)->mUnk_04 & 1) | (v1 & -0x80000001) << 1;
    ((struct Unk0201478c *) a0)->mUnk_08 = ((s32(*)()) a1);
    ((struct Unk0201478c *) a0)->mUnk_0c = ((s32(*)()) a2);
    if (!v2->mUnk_c0) {
        if (((struct Unk0201478c *) a0) == &v2->mUnk_c4) {
            mbi_task_work = 0;
        }
        v2->mUnk_c0 = ((struct Unk0201478c *) a0);
        OS_WakeupThreadDirect((OSThread *) v2);
    } else {
        v5 = v2->mUnk_c0;
        if (((struct Unk0201478c *) a0) == &v2->mUnk_c4) {
            for (v7 = v5->mUnk_00; v7; v7 = v7->mUnk_00) {
                v5 = v7;
            }
            v5->mUnk_00 = ((struct Unk0201478c *) a0);
            mbi_task_work = 0;
        } else if ((u32) (v5->mUnk_04 >> 1) > v1) {
            v2->mUnk_c0 = ((struct Unk0201478c *) a0);
            ((struct Unk0201478c *) a0)->mUnk_00 = v5;
        } else {
            while (TRUE) {
                v6 = v5->mUnk_00;
                if (v6 && (u32) (v6->mUnk_04 >> 1) <= v1) {
                    v5 = v6;
                    continue;
                }
                break;
            }
            ((struct Unk0201478c *) a0)->mUnk_00 = v6;
            v5->mUnk_00 = ((struct Unk0201478c *) a0);
        }
    }
    OS_RestoreInterrupts(v4);
}

void func_020145a8(void (*a0)()) {
    s32 v1;

    v1 = OS_DisableInterrupts();
    if (MBi_IsTaskAvailable() != 0) {
        MBi_SetTask((Unk0200fbc4F *) (&mbi_task_work->mUnk_c4), 0, (void (*)(void))((s32(*)()) a0), 0);
    }
    OS_RestoreInterrupts(v1);
}
