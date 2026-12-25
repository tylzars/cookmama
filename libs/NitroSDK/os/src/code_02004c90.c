#include "code_02004c90.h"

extern u8 *OSi_StackForDestructor;
void OSi_ExitThread(u32 arg);
void OS_LoadContext(u8 *a);
void ThreadInitContext(OSThread *a, void (*b)(u32), u8 *c);

void OSi_ExitThread_ArgSpecified(OSThread *thread, u32 arg) {
    if (OSi_StackForDestructor != 0) {
        ThreadInitContext(thread, OSi_ExitThread, OSi_StackForDestructor);
        thread->mR0 = arg;
        thread->mCpsr |= 0x80;
        thread->mState = 1;
        OS_LoadContext((u8 *)thread);
    } else {
        OSi_ExitThread(arg);
    }
}
