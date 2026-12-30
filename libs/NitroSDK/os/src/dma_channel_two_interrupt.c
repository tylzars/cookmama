#include "shared_interrupt_callback.h"
#include "dma_channel_two_interrupt.h"

void OSi_IrqDma2(void) {
    OSi_IrqCallback(2);
}
