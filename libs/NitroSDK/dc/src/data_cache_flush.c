#include "data_cache_flush.h"

// Assembly: two mcr on coprocessor 15 per 0x20 bytes of the range.
asm void DC_FlushRange(const void *address, int size) {
    mov ip, #0x0
    add r1, r1, r0
    bic r0, r0, #0x1f
loop:
    mcr p15, 0, ip, c7, c10, 4
    mcr p15, 0, r0, c7, c14, 1
    add r0, r0, #0x20
    cmp r0, r1
    blt loop
    bx lr
}
