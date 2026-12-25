#include "code_020048c8.h"

void OSi_IdleThreadProc(void) {
    OS_EnableInterrupts();
    while (TRUE) {
        OS_Halt();
    }
}
