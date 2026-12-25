#include "code_0200c7d4.h"
#include "types.h"

s32 func_0200c800(void);
void func_02006440(void);

void CARD_CheckEnabled(void) {
    if (func_0200c800() != 0) {
        return;
    }
    func_02006440();
}
