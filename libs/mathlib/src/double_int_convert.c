#include "double_int_convert.h"

// Converts the unsigned integer r0 to a double in r1:r0 (always exact).
// Kept as asm: it counts leading zeros with clz and builds the constant 0x41e with mov and add.
asm u64 _dfltu(u32 value) {
    // Zero gives 0. Shift the leading one to bit 31 and lower the exponent 0x41e by the shift.
    cmp r0, #0
    mov r1, #0
    bxeq lr
    mov r3, #0x400
    add r3, r3, #30
    bmi u_normalised                    // bit 31 already set
    clz ip, r0
    movs r0, r0, lsl ip
    sub r3, r3, ip
    // Pack: the significand loses its leading one.
u_normalised:
    mov r1, r0
    mov r0, r1, lsl #21
    add r1, r1, r1
    mov r1, r1, lsr #12
    orr r1, r1, r3, lsl #20
    bx lr
}

// Converts the signed integer r0 to a double in r1:r0 (always exact).
// Kept as asm: clz and the mov/add constant, as in _dfltu.
asm u64 _dflt(s32 value) {
    // r2 = the sign; work on the magnitude. Zero gives 0.
    ands r2, r0, #0x80000000
    rsbmi r0, r0, #0
    cmp r0, #0
    mov r1, #0
    bxeq lr
    // Shift the leading one to bit 31 and lower the exponent 0x41e by the shift.
    mov r3, #0x400
    add r3, r3, #30
    clz ip, r0
    movs r0, r0, lsl ip
    sub r3, r3, ip
    movs r1, r0
    // Pack sign, exponent and significand (without the leading one).
    mov r0, r1, lsl #21
    add r1, r1, r1
    orr r1, r2, r1, lsr #12
    orr r1, r1, r3, lsl #20
    bx lr
}
