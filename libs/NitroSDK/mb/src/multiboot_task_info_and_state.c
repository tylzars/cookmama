#include "multiboot_task_info_and_state.h"

extern WorkerQueue *mbi_task_work;
void MI_CpuFill8(void *dstp, u32 data, u32 size);

s32 MBi_IsTaskAvailable(void) {
    return mbi_task_work != NULL;
}

void MBi_InitTaskInfo(void *taskInfo) {
    MI_CpuFill8(taskInfo, 0, 0x20);
}

u32 MBi_IsTaskBusy(WorkerTask *task) {
    return task->mInUse != 0;
}
