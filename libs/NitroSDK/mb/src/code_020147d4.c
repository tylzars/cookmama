#include "code_020147d4.h"
#include "code_02004850.h"
#include "code_020145a8.h"
#include "code_0201478c.h"
#include "code_0201485c.h"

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
