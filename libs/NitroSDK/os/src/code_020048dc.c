#include "code_020048dc.h"

u32 OS_DisableInterrupts(void);
u32 OS_RestoreInterrupts(u32 a);
extern OSThreadInfo OSi_ThreadInfo;

void *OS_SetSwitchThreadCallback(void *callback) {
    u32 b = OS_DisableInterrupts();
    void *c = OSi_ThreadInfo.mUnk_0c;

    OSi_ThreadInfo.mUnk_0c = (void (*)(OSThread *, OSThread *)) callback;
    OS_RestoreInterrupts(b);
    return c;
}
