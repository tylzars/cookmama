#include "shared_interrupt_callback.h"
#include "interrupt_callbacks_and_enable_mask.h"

void OSi_IrqDma2(void) {
    OSi_IrqCallback(2);
}
