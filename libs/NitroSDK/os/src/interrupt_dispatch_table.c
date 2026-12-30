#include "interrupt_dispatch_table.h"
#include "timer_and_dma_interrupt_callbacks.h"
#include "low_dma_channel_interrupts.h"
#include "interrupt_stack_checker_setup.h"
#include "interrupt_callbacks_and_enable_mask.h"

#pragma explicit_zero_data on

OSThreadQueue OSi_IrqThreadQueue = {NULL, NULL};
void (*data_027e0008[22])(void) = {
    OS_IrqDummy, OS_IrqDummy, OS_IrqDummy, OSi_IrqTimer0, OSi_IrqTimer1, OSi_IrqTimer2, OSi_IrqTimer3, OS_IrqDummy,
    IrqDma0,     OSi_IrqDma1, OSi_IrqDma2, OSi_IrqDma3,   OS_IrqDummy,   OS_IrqDummy,   OS_IrqDummy,   OS_IrqDummy,
    OS_IrqDummy, OS_IrqDummy, OS_IrqDummy, OS_IrqDummy,   OS_IrqDummy,   OS_IrqDummy,
};
