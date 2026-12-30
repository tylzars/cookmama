#include "multiboot_task_queue_and_shutdown.h"
#include "thread_scheduler.h"
#include "terminate_by_endless_halt.h"
#include "multiboot_task_info_and_state.h"

WorkerQueue *mbi_task_work;

void MBi_SetTask(WorkerTask *task, void (*run)(), void (*done)(), u32 requestedPriority) {
    u32 priority;
    WorkerQueue *workerQueue;
    u32 threadPriority;
    s32 savedInterrupts;
    WorkerTask *previous;
    WorkerTask *next;

    priority = requestedPriority;
    workerQueue = mbi_task_work;
    if (MBi_IsTaskAvailable() == 0) {
        OS_Terminate();
    }
    if (task->mInUse != 0) {
        OS_Terminate();
    }
    if (priority > 0x1f) {
        threadPriority = OS_GetThreadPriority(&workerQueue->mThread);
        if (priority == 0x20) {
            if (threadPriority != 0) {
                priority = threadPriority - 1;
            } else {
                priority = 0;
            }
        } else if (priority == 0x21) {
            if (threadPriority < 0x1f) {
                priority = threadPriority + 1;
            } else {
                priority = 0x1f;
            }
        } else if (priority == 0x22) {
            priority = threadPriority;
        } else {
            priority = 0x1f;
        }
    }
    savedInterrupts = OS_DisableInterrupts();
    task->mInUse = 1;
    task->mPriority = priority;
    task->mRun = run;
    task->mDone = done;
    if (!workerQueue->mFirstTask) {
        if (task == &workerQueue->mStopTask) {
            mbi_task_work = NULL;
        }
        workerQueue->mFirstTask = task;
        OS_WakeupThreadDirect(&workerQueue->mThread);
    } else {
        previous = workerQueue->mFirstTask;
        if (task == &workerQueue->mStopTask) {
            while (previous->mNext != NULL) {
                previous = previous->mNext;
            }
            previous->mNext = task;
            mbi_task_work = NULL;
        } else if (previous->mPriority > priority) {
            workerQueue->mFirstTask = task;
            task->mNext = previous;
        } else {
            while ((next = previous->mNext) != NULL && next->mPriority <= priority) {
                previous = next;
            }
            task->mNext = next;
            previous->mNext = task;
        }
    }
    OS_RestoreInterrupts(savedInterrupts);
}

void MBi_EndTaskThread(void (*done)()) {
    s32 savedInterrupts;

    savedInterrupts = OS_DisableInterrupts();
    if (MBi_IsTaskAvailable() != 0) {
        MBi_SetTask(&mbi_task_work->mStopTask, NULL, done, 0);
    }
    OS_RestoreInterrupts(savedInterrupts);
}
