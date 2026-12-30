#include "archive_register_load_and_async_end.h"
#include "multiboot_task_queue_and_shutdown.h"
#include "multiboot_task_info_and_state.h"

s32 MBi_IsTaskAvailable(void) {
    return mbi_task_work != NULL;
}

void MBi_InitTaskInfo(void *taskInfo) {
    MI_CpuFill8(taskInfo, 0, sizeof(WorkerTask));
}

u32 MBi_IsTaskBusy(WorkerTask *task) {
    return task->mInUse != 0;
}
