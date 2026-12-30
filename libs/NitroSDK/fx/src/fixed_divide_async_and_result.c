#include "fixed_divide_async_and_result.h"

// Waits for the divider and returns the raw 64-bit quotient.
fx64 FX_GetDivResultFx64c(void) {
    while (reg_CP_DIVCNT & REG_CP_DIVCNT_BUSY_MASK) {
    }
    return reg_CP_DIV_RESULT;
}

// Waits for the divider and returns the quotient rounded to 20.12.
fx32 FX_GetDivResult(void) {
    while (reg_CP_DIVCNT & REG_CP_DIVCNT_BUSY_MASK) {
    }
    return (reg_CP_DIV_RESULT + 0x80000) >> 20;
}

// Starts 1.0 / denom on the divider without waiting.
void FX_InvAsync(fx32 denom) {
    reg_CP_DIVCNT = 1;
    reg_CP_DIV_NUMER = 0x100000000000ULL;
    reg_CP_DIV_DENOM = (u32) denom;
}

// Starts numer / denom on the divider without waiting.
void FX_DivAsync(fx32 numer, fx32 denom) {
    reg_CP_DIVCNT = 1;
    reg_CP_DIV_NUMER = (u64) numer << 32;
    reg_CP_DIV_DENOM = (u32) denom;
}
