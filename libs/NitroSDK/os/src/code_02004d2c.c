#include "code_02004d2c.h"
#include "code_02003834.h"
#include "code_02004850.h"
#include "code_020048c8.h"
#include "code_020048dc.h"
#include "code_020049cc.h"
#include "code_02004b18.h"
#include "code_02004d00.h"
#include "code_02004f90.h"
#include "console_type_detection.h"
#include "frame_heap_alloc_and_archive_files.h"
#include "thread_scheduler_4.h"

void func_02004e34(void) {
    u8 *v1;

    if (data_020c2c10 != 0) {
        return;
    }
    data_020c2c10 = 1;
    data_020c2c0c = (struct Unk0200563c **) data_020c2c18;
    data_020c2ce4.mPriority = 0x10;
    data_020c2ce4.mId = 0;
    data_020c2ce4.mState = 1;
    data_020c2ce4.mNext = 0;
    data_020c2ce4.mProfiler = 0;
    *(OSThread **) &OSi_ThreadInfo.mUnk_08 = &data_020c2ce4;
    *(OSThread **) &OSi_ThreadInfo.mUnk_04 = &data_020c2ce4;
    if ((s32) SDK_SYS_STACKSIZE <= 0) {
        v1 = (u8 *) 0x27e0060 - (s32) SDK_SYS_STACKSIZE;
    } else {
        v1 = (u8 *) ((u32) &OSi_IrqThreadQueue + 0x3f80 - (u32) SDK_IRQ_STACKSIZE) - (s32) SDK_SYS_STACKSIZE;
    }
    data_020c2ce4.mStackBottom = (u8 *) ((u32) &OSi_IrqThreadQueue + 0x3f80 - (u32) SDK_IRQ_STACKSIZE);
    data_020c2ce4.mStackTop = v1;
    data_020c2ce4.mStackWarningOffset = 0;
    *(u32 *) (data_020c2ce4.mStackBottom - 4) = 0xfddb597d;
    *(u32 *) data_020c2ce4.mStackTop = 0x7bf9dd5b;
    data_020c2ce4.mExitQueue.mTail = 0;
    data_020c2ce4.mExitQueue.mHead = 0;
    OSi_ThreadInfo.mUnk_00 = 0;
    OSi_ThreadInfo.mUnk_02 = 0;
    ((OSSystemWork *) 0x027ffc00)->mUnk_3a0 = (struct ThreadSystem *) &OSi_ThreadInfo;
    OS_SetSwitchThreadCallback(0);
    func_02004d2c(&OSi_IdleThread, (void (*)()) func_020048c8, 0, (s32) OSi_Initialized, 0xc8, 0x1f);
    OSi_IdleThread.mPriority = 0x20;
    OSi_IdleThread.mState = 1;
}

void func_02004d2c(void *a0, void (*a1)(), struct Unk020c6160 *a2, s32 a3, s32 a4, s32 a5) {
    s32 v1;
    s32 v2;
    s32 v3;

    v1 = OS_DisableInterrupts();
    v2 = OSi_GetUnusedThreadId();
    *(s32 *) ((u8 *) a0 + 0x70) = a5;
    *(s32 *) ((u8 *) a0 + 0x6c) = v2;
    *(s32 *) ((u8 *) a0 + 0x64) = 0;
    *(s32 *) ((u8 *) a0 + 0x74) = 0;
    OSi_InsertThreadToList(a0);
    *(s32 *) ((u8 *) a0 + 0x94) = a3;
    v3 = (s32) a3 - a4;
    *(s32 *) ((u8 *) a0 + 0x90) = v3;
    *(s32 *) ((u8 *) a0 + 0x98) = 0;
    *(s32 *) ((u8 *) *(s32 *) ((u8 *) a0 + 0x94) - 4) = 0xfddb597d;
    *(s32 *) ((u8 *) *(s32 *) ((u8 *) a0 + 0x90)) = 0x7bf9dd5b;
    *(s32 *) ((u8 *) a0 + 0xa0) = 0;
    *(s32 *) ((u8 *) a0 + 0x9c) = *(s32 *) ((u8 *) a0 + 0xa0);
    ThreadInitContext(a0, a1, (u8 *) (a3 - 4));
    *(s32 *) ((u8 *) a0 + 4) = (s32) a2;
    *(s32 *) ((u8 *) a0 + 0x3c) = (s32) OS_ExitThread;
    func_020069d8(0, (void *) (v3 + 4), a4 - 8);
    *(s32 *) ((u8 *) a0 + 0x84) = 0;
    *(s32 *) ((u8 *) a0 + 0x88) = 0;
    *(s32 *) ((u8 *) a0 + 0x8c) = 0;
    func_02004850(a0, 0);
    *(s32 *) ((u8 *) a0 + 0x78) = 0;
    *(s32 *) ((u8 *) a0 + 0x80) = 0;
    *(s32 *) ((u8 *) a0 + 0x7c) = *(s32 *) ((u8 *) a0 + 0x80);
    func_020069d8(0, (void *) ((s32) a0 + 0xa4), 0xc);
    *(s32 *) ((u8 *) a0 + 0xb0) = 0;
    OS_RestoreInterrupts(v1);
}
