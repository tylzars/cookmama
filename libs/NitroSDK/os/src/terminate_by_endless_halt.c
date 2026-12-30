#include "terminate_by_endless_halt.h"
#include "thread_scheduler.h"

void OS_Terminate(void) {
    while (TRUE) {
        OS_DisableInterrupts();
        OS_Halt();
    }
}
