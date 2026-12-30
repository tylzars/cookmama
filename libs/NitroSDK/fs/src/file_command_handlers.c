#include "file_command_handlers.h"
#include "file_open_and_close.h"

u32 OS_RestoreInterrupts(u32 enabled);
u32 OS_DisableInterrupts(void);
void OS_WakeupThread(OSThreadQueue *queue);

void FSi_ReleaseCommand(FSFile *file, FSResult result) {
    u32 enabled;
    FSFile *prev;
    FSFile *next;

    enabled = OS_DisableInterrupts();
    prev = file->mLink.mPrev;
    next = file->mLink.mNext;
    if (prev != 0) {
        prev->mLink.mNext = next;
    }
    if (next != 0) {
        next->mLink.mPrev = prev;
    }
    file->mLink.mPrev = 0;
    file->mLink.mNext = file->mLink.mPrev;
    file->mStat &= ~FILE_STATUS_BIT_COMMAND_MASK;
    file->mError = result;
    OS_WakeupThread(&file->mQueue);
    OS_RestoreInterrupts(enabled);
}
