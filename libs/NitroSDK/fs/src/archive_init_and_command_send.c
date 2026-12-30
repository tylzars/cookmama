#include "archive_init_and_command_send.h"
#include "archive_register_load_and_command_queue.h"
#include "thread_scheduler.h"
#include "archive_register_load_and_async_end.h"
#include "archive_lookup_by_name.h"
#include "synchronous_archive_command.h"
#include "file_command_handlers.h"
#include "file_open_and_close.h"

static inline u32 IsArchiveStopped(FSArchive *archive) {
    return (archive->mFlag & ARCHIVE_FLAG_SUSPENDED) ? 1 : 0;
}

static inline u32 IsFileSync(FSFile *file) {
    return (file->mStat & FILE_STATUS_BIT_SYNC) ? 1 : 0;
}

u32 FSi_SendCommand(FSFile *file, u32 command) {
    FSArchive *archive = file->mArc;
    u32 mask = 1 << command;
    u32 savedInterrupts;
    FSFileLink *tail;
    FSFile *prev;
    FSFile *next;

    file->mCommand = command;
    file->mError = ARCHIVE_COMMAND_RESULT_PENDING;
    file->mStat |= FILE_STATUS_BIT_BUSY;
    savedInterrupts = OS_DisableInterrupts();
    if ((archive->mFlag & ARCHIVE_FLAG_UNLOADING) != 0) {
        FSi_ReleaseCommand(file, 3);
        OS_RestoreInterrupts(savedInterrupts);
        return FALSE;
    }
    if ((mask & 0x1fc) != 0) {
        file->mStat |= FILE_STATUS_BIT_SYNC;
    }
    tail = &archive->mList;
    prev = file->mLink.mPrev;
    next = file->mLink.mNext;
    if (prev) {
        prev->mLink.mNext = next;
    }
    if (next) {
        next->mLink.mPrev = prev;
    }
    while (tail->mNext) {
        tail = &tail->mNext->mLink;
    }
    tail->mNext = file;
    file->mLink.mPrev = (FSFile *) tail;
    file->mLink.mNext = NULL;
    if (!IsArchiveStopped(archive) && (archive->mFlag & ARCHIVE_FLAG_RUNNING) == 0) {
        archive->mFlag |= ARCHIVE_FLAG_RUNNING;
        OS_RestoreInterrupts(savedInterrupts);
        if ((archive->mProcFlag & ARCHIVE_PROC_START_RUN) != 0) {
            archive->mProc(file, 9);
        }
        savedInterrupts = OS_DisableInterrupts();
        file->mStat |= FILE_STATUS_BIT_STARTED;
        if (!IsFileSync(file)) {
            OS_RestoreInterrupts(savedInterrupts);
            FSi_ExecuteAsyncCommand(file);
            return TRUE;
        }
        OS_RestoreInterrupts(savedInterrupts);
    } else {
        if (!IsFileSync(file)) {
            OS_RestoreInterrupts(savedInterrupts);
            return TRUE;
        }
        do {
            OS_SleepThread(&file->mQueue);
        } while ((file->mStat & FILE_STATUS_BIT_STARTED) == 0);
        OS_RestoreInterrupts(savedInterrupts);
    }
    return FSi_ExecuteSyncCommand(file);
}

void FS_InitArchive(FSArchive *archive) {
    MI_CpuFill8(archive, 0, sizeof(FSArchive));
    archive->mSyncQ.mTail = NULL;
    archive->mSyncQ.mHead = archive->mSyncQ.mTail;
    archive->mStatQ.mTail = NULL;
    archive->mStatQ.mHead = archive->mStatQ.mTail;
}
