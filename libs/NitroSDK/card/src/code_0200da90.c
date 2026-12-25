#include "code_0200da90.h"
#include "code_02004850.h"
#include "code_0200db00.h"
#include "console_type_detection.h"

void CARDi_CheckPulledOutCore(u32 id) {
    volatile u32 cur;
    u32 savedInterrupts;
    u32 *idPtr;

    if (SYSTEM_WORK_PTR->mUnk_010 == 0) {
        idPtr = (u32 *) 0x027ff800;
    } else {
        idPtr = (u32 *) SYSTEM_WORK_PTR;
    }
    cur = *idPtr;
    if (id == cur) {
        return;
    }
    savedInterrupts = OS_DisableInterrupts();
    CARDi_PulledOutCallback(14, 17, 0);
    OS_RestoreInterrupts(savedInterrupts);
}
