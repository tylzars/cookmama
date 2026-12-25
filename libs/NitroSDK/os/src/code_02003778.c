#include "code_02003778.h"
#include "code_02003798.h"

void IrqDma0(void) {
    OSi_IrqCallback(0);
}

void OSi_IrqDma1(void) {
    OSi_IrqCallback(1);
}
