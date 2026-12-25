#include "code_0200563c.h"
#include "code_02004850.h"
#include "code_020049cc.h"
#include "code_02004b18.h"
#include "code_02005040.h"
#include "thread_scheduler_2.h"

void func_020057c8(OSMutex *a0) {
    ((struct Unk020057c8 *) a0)->mUnk_04 = 0;
    ((struct Unk020057c8 *) a0)->mUnk_00 = ((struct Unk020057c8 *) a0)->mUnk_04;
    ((struct Unk020057c8 *) a0)->mUnk_08 = 0;
    ((struct Unk020057c8 *) a0)->mUnk_0c = 0;
}

void func_0200573c(struct Unk020054b8 *a0) {
    s32 v1;
    struct Unk0200563c *v2;
    struct Unk0200563c *v3;

    v1 = OS_DisableInterrupts();
    v2 = OSi_ThreadInfo.mUnk_04;
    while (TRUE) {
        v3 = a0->mUnk_08;
        if (!v3) {
            a0->mUnk_08 = v2;
            a0->mUnk_0c = a0->mUnk_0c + 1;
            func_02005660(v2, a0);
            break;
        }
        if (v3 == v2) {
            a0->mUnk_0c = a0->mUnk_0c + 1;
            break;
        }
        v2->mUnk_84 = a0;
        OS_SleepThread((OSThreadQueue *) a0);
        v2->mUnk_84 = 0;
    }
    OS_RestoreInterrupts(v1);
}

void func_020056cc(struct Unk020054b8 *a0) {
    s32 v1;
    struct Unk0200563c *v2;

    v1 = OS_DisableInterrupts();
    v2 = OSi_ThreadInfo.mUnk_04;
    if (a0->mUnk_08 == v2 && (a0->mUnk_0c = a0->mUnk_0c - 1) == 0) {
        func_0200563c(v2, a0);
        a0->mUnk_08 = 0;
        OS_WakeupThread((OSThreadQueue *) a0);
    }
    OS_RestoreInterrupts(v1);
}

void func_02005684(struct Unk0200563c *a0) {
    struct Unk02005040 *v1;
    struct Unk020054b8 *v2;

    if (!a0->mUnk_88.mUnk_00) {
        return;
    }
    v1 = &a0->mUnk_88;
    do {
        v2 = func_02005040(v1);
        v2->mUnk_0c = 0;
        v2->mUnk_08 = 0;
        OS_WakeupThread((OSThreadQueue *) v2);
    } while (a0->mUnk_88.mUnk_00);
}

void func_02005660(struct Unk0200563c *a0, struct Unk020054b8 *a1) {
    struct Unk020054b8 *v1;

    v1 = a0->mUnk_88.mUnk_04;
    if (!v1) {
        a0->mUnk_88.mUnk_00 = a1;
    } else {
        v1->mUnk_10 = a1;
    }
    a1->mUnk_14 = v1;
    a1->mUnk_10 = 0;
    a0->mUnk_88.mUnk_04 = a1;
}

void func_0200563c(struct Unk0200563c *a0, struct Unk020054b8 *a1) {
    struct Unk020054b8 *v1;
    struct Unk020054b8 *v2;

    v1 = a1->mUnk_10;
    v2 = a1->mUnk_14;
    if (!v1) {
        a0->mUnk_88.mUnk_04 = v2;
    } else {
        v1->mUnk_14 = v2;
    }
    if (!v2) {
        a0->mUnk_88.mUnk_00 = v1;
    } else {
        v2->mUnk_10 = v1;
    }
}
