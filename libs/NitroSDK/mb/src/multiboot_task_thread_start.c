#include "multiboot_task_thread_start.h"
#include "thread_scheduler.h"
#include "multiboot_task_queue_and_shutdown.h"
#include "multiboot_task_info_and_state.h"
#include "multiboot_task_thread_loop.h"

void MBi_InitTaskThread(WorkerQueue *workerQueue, u32 totalSize) {
    s32 savedInterrupts;
    s32 stackSize;

    savedInterrupts = OS_DisableInterrupts();
    if (!mbi_task_work) {
        mbi_task_work = workerQueue;
        MBi_InitTaskInfo(&workerQueue->mStopTask);
        workerQueue->mFirstTask = NULL;
        stackSize = (totalSize - 0xe4) & ~3;
        OS_CreateThread(&workerQueue->mThread, MBi_TaskThread, workerQueue, &workerQueue->mStack[stackSize], stackSize,
                        0);
        OS_WakeupThreadDirect(&workerQueue->mThread);
    }
    OS_RestoreInterrupts(savedInterrupts);
}
