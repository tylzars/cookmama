#include "low_dma_channel_interrupts.h"
#include "shared_interrupt_callback.h"

void IrqDma0(void) {
    OSi_IrqCallback(0);
}

void OSi_IrqDma1(void) {
    OSi_IrqCallback(1);
}
