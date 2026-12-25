#include "code_02004d00.h"
#include "types.h"
#include "code_020048dc.h"
#include "thread_scheduler_2.h"

u32 OS_DisableInterrupts(void);
void OSi_ExitThread_ArgSpecified(OSThread *thread, u32 arg);
extern OSThreadInfo OSi_ThreadInfo;

void OS_ExitThread(void) {
    OS_DisableInterrupts();
    OSi_ExitThread_ArgSpecified(OSi_ThreadInfo.mUnk_04, 0);
}
