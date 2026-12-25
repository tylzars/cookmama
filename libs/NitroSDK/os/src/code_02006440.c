#include "code_02006440.h"
#include "code_02004850.h"

void OS_Terminate(void) {
    while (TRUE) {
        OS_DisableInterrupts();
        OS_Halt();
    }
}
