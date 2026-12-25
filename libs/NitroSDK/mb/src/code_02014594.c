#include "code_02014594.h"
#include "multiboot_communication.h"
#include "wireless_link_level_and_channels.h"

void MI_CpuFill8(void *dstp, u32 data, u32 size);
void OS_Terminate(void);
u32 OS_RestoreInterrupts(u32 a);
u32 OS_DisableInterrupts(void);
void MI_CpuCopy8(const void *srcp, void *dstp, u32 c);

void MBi_InitCache(void *a) {
    MI_CpuFill8(a, 0, 0x70);
}
