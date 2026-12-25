#include "code_02004d2c.h"
#include "code_02003834.h"
#include "code_02004850.h"
#include "code_020048c8.h"
#include "code_020048dc.h"
#include "code_020049cc.h"
#include "code_02004b18.h"
#include "code_02004d00.h"
#include "code_02004f90.h"
#include "frame_heap_alloc_and_archive_files.h"
#include "thread_scheduler_4.h"

// non-matching: size, frame: 56 bytes smaller (0x124 vs 0x15c); 59 words differ (first +0x0)
void func_02004e34(void) {
    s32 v1;

    if (*(s32 *) ((u8 *) data_020c2c10) != 0) {
        return;
    }
    v1 = 0x10;
    *(s32 *) ((u8 *) &OSi_ThreadInfo + 8) = (s32) data_020c2ce4;
    *(s32 *) ((u8 *) &OSi_ThreadInfo + 4) = (s32) data_020c2ce4;
    *(s32 *) ((u8 *) data_020c2ce4 + 0x70) = v1;
    if (0 <= 0) {
        v1 = 0x27e0060;
    }
    *(s32 *) ((u8 *) data_020c2ce4 + 0x6c) = 0;
    *(s32 *) ((u8 *) data_020c2ce4 + 0x64) = 1;
    *(s32 *) ((u8 *) data_020c2ce4 + 0x68) = 0;
    *(s32 *) ((u8 *) data_020c2ce4 + 0x74) = 0;
    if (0 > 0) {
        v1 = (s32) &OSi_IrqThreadQueue + 0x3b80;
    }
    *(s32 *) ((u8 *) &data_020c2c0c) = (s32) data_020c2c18;
    *(s32 *) ((u8 *) data_020c2c10) = 1;
    *(s32 *) ((u8 *) data_020c2ce4 + 0x94) = (s32) &OSi_IrqThreadQueue + 0x3b80;
    *(s32 *) ((u8 *) data_020c2ce4 + 0x90) = v1;
    *(s32 *) ((u8 *) data_020c2ce4 + 0x98) = 0;
    *(s32 *) ((u8 *) &OSi_IrqThreadQueue + 0x3b7c) = 0xfddb597d;
    *(s32 *) ((u8 *) *(s32 *) ((u8 *) data_020c2ce4 + 0x90)) = 0x7bf9dd5b;
    *(s32 *) ((u8 *) data_020c2ce4 + 0xa0) = 0;
    *(s32 *) ((u8 *) data_020c2ce4 + 0x9c) = 0;
    *(u16 *) ((u8 *) &OSi_ThreadInfo) = 0;
    *(u16 *) ((u8 *) &OSi_ThreadInfo + 2) = 0;
    *(volatile s32 *) 0x27fffa0 = (s32) &OSi_ThreadInfo;
    OS_SetSwitchThreadCallback(0);
    func_02004d2c((void *) ((s32) OSi_IdleThread), (void (*)())((s32) func_020048c8), 0, (s32) OSi_Initialized, 0xc8,
                  0x1f);
    *(s32 *) ((u8 *) OSi_IdleThread + 0x70) = 0x20;
    *(s32 *) ((u8 *) OSi_IdleThread + 0x64) = 1;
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
