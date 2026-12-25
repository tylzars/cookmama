#include "code_0201297c.h"

extern struct MB_CommPWork *mbc;
u32 OS_DisableInterrupts(void);
u32 OS_RestoreInterrupts(u32 a);
void func_02006440(void);
u32 func_020129bc(void);

void MB_EndToIdle(void) {
    u32 savedInterrupts;
    savedInterrupts = ((s64) OS_DisableInterrupts());
    if (mbc->mIsStartedEx == 0) {
        func_02006440();
    }
    func_020129bc();
    OS_RestoreInterrupts(savedInterrupts);
}
