#include "code_0201478c.h"

extern Unk02011324D *mbi_task_work;
void MI_CpuFill8(void *dstp, u32 data, u32 size);

s32 MBi_IsTaskAvailable(void) {
    return mbi_task_work != 0;
}

void MBi_InitTaskInfo(void *a) {
    MI_CpuFill8(a, 0, 0x20);
}

u32 MBi_IsTaskBusy(Unk0200fbc4F *a) {
    return a->mUnk_04a != 0;
}
