#include "code_0200da90.h"
#include "code_02004b18.h"
#include "code_0200db00.h"
#include "console_type_detection.h"

void CARDi_CheckPulledOutCore(u32 id) {
    volatile u32 b;
    u32 c;
    u32 *d;

    if (SYSTEM_WORK_PTR->mUnk_010 == 0) {
        d = (u32 *) 0x027ff800;
    } else {
        d = (u32 *) SYSTEM_WORK_PTR;
    }
    b = *d;
    if (id == b) {
        return;
    }
    c = OS_DisableInterrupts();
    CARDi_PulledOutCallback(14, 17, 0);
    OS_RestoreInterrupts(c);
}
