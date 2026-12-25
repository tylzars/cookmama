#include "code_02011c04.h"
#include "multiboot_communication.h"
#include "code_02005850.h"

void DC_WaitWriteBufferEmpty(void);

s32 MBi_BlockHeaderEnd(s32 a, u16 b, void *c) {
    DC_FlushRange(c, (a + 31) & ~31);
    DC_WaitWriteBufferEmpty();
    return MBi_SendMP(c, a, b);
}

u16 MBi_calc_cksum(const u16 *data, s32 byteCount) {
    u32 sum;
    s32 n;

    n = byteCount >> 1;
    sum = 0;
    while (n > 0) {
        sum += *data++;
        n--;
    }
    sum = (sum & 0xffff) + (sum >> 16);
    sum = sum + (sum >> 16);
    return sum ^ 0xffff;
}
