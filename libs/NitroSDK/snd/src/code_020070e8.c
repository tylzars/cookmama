#include "code_020070e8.h"

u32 OS_DisableInterrupts(void);
u32 OS_RestoreInterrupts(u32 a);
u32 OS_IsRunOnEmulator(void);

// Returns 1 unless the port at 0x04fff200 does not answer.
BOOL IsCommandAvailable(void) {
    u32 enabled;
    u32 value;

    if (OS_IsRunOnEmulator() == 0) {
        return TRUE;
    }
    enabled = OS_DisableInterrupts();
    reg_EMU_PORT = 0x10;
    value = reg_EMU_PORT;
    OS_RestoreInterrupts(enabled);
    return value != 0;
}
