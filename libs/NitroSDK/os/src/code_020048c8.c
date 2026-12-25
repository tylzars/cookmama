#include "code_020048c8.h"

void func_020048c8(void) {
    OS_EnableInterrupts();
    while (TRUE) {
        OS_Halt();
    }
}
