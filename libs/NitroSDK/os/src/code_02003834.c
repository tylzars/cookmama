#include "code_02003834.h"

void func_02003838(void) {
    *(u32 *) ((u32) &OSi_IrqThreadQueue + 0x3f80 - 4) = 0xfddb597d;
    *(u32 *) ((u32) &OSi_IrqThreadQueue + 0x3f80 - (u32) SDK_IRQ_STACKSIZE) = 0x7bf9dd5b;
}

void func_02003834(void) {}
