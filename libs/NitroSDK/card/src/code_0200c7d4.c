#include "code_0200c7d4.h"
#include "types.h"

s32 func_0200c800(void);
void OS_Terminate(void);

void CARD_CheckEnabled(void) {
    if (func_0200c800() != 0) {
        return;
    }
    OS_Terminate();
}
