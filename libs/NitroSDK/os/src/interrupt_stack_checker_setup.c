#include "interrupt_stack_checker_setup.h"

void OS_SetIrqStackChecker(void) {
    *(u32 *) ((u32) &OSi_IrqThreadQueue + 0x3f80 - 4) = 0xfddb597d;
    *(u32 *) ((u32) &OSi_IrqThreadQueue + 0x3f80 - (u32) SDK_IRQ_STACKSIZE) = 0x7bf9dd5b;
}

void OS_IrqDummy(void) {}
