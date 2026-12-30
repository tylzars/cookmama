#include "multiboot_task_thread_loop.h"
#include "thread_scheduler.h"

void MBi_TaskThread(WorkerQueue *argument) {
    s32 irqState;
    WorkerTask *task;
    void (*runFunction)();
    s32 savedInterrupts;
    void (*doneFunction)();
    u32 currentPriority;
    s32 nextPriority;

    while (TRUE) {
        irqState = OS_DisableInterrupts();
        while (!argument->mFirstTask) {
            OS_SetThreadPriority(&argument->mThread, 0);
            OS_SleepThread(NULL);
        }
        task = argument->mFirstTask;
        argument->mFirstTask = argument->mFirstTask->mNext;
        OS_SetThreadPriority(&argument->mThread, task->mPriority);
        OS_RestoreInterrupts(irqState);
        runFunction = task->mRun;
        if (runFunction != NULL) {
            runFunction(task);
        }
        savedInterrupts = OS_DisableInterrupts();
        doneFunction = task->mDone;
        currentPriority = OS_GetThreadPriority(&argument->mThread);
        nextPriority = !argument->mFirstTask                               ? 0
                       : currentPriority < argument->mFirstTask->mPriority ? argument->mFirstTask->mPriority
                                                                           : currentPriority;
        if (nextPriority != currentPriority) {
            OS_SetThreadPriority(&argument->mThread, nextPriority);
        }
        task->mNext = NULL;
        task->mInUse = 0;
        if (doneFunction != NULL) {
            doneFunction(task);
        }
        if (task != &argument->mStopTask) {
            OS_RestoreInterrupts(savedInterrupts);
            continue;
        }
        break;
    }
    OS_ExitThread();
}
