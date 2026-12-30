#include "card_init_rom_read_and_backup_commands.h"
#include "multiboot_packet_send_and_checksum.h"
#include "multiboot_communication.h"
#include "data_cache_flush.h"

s32 MBi_BlockHeaderEnd(s32 size, u16 childMask, void *data) {
    DC_FlushRange(data, (size + 31) & ~31);
    DC_WaitWriteBufferEmpty();
    return MBi_SendMP(data, size, childMask);
}

u16 MBi_calc_cksum(const u16 *data, s32 byteCount) {
    u32 sum;
    s32 halfwordCount;

    halfwordCount = byteCount >> 1;
    sum = 0;
    while (halfwordCount > 0) {
        sum += *data++;
        halfwordCount--;
    }
    sum = (sum & 0xffff) + (sum >> 16);
    sum = sum + (sum >> 16);
    return sum ^ 0xffff;
}
