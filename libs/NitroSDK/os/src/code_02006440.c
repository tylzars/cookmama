#include "code_02006440.h"
#include "code_020048c8.h"
#include "code_02004b18.h"

void OS_Terminate(void) {
    while (TRUE) {
        OS_DisableInterrupts();
        OS_Halt();
    }
}
