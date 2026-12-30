#include "next_archive_command.h"
#include "thread_scheduler.h"
#include "file_command_translation.h"
#include "archive_register_load_and_async_end.h"
#include "archive_lookup_by_name.h"
#include "file_open_and_close.h"
#include "file_lookup_open_and_read_request.h"
#include "file_command_handlers.h"

FSFile *FSi_NextCommand(FSArchive *archive) {
    FSFile procFile;
    FSFile *file;
    FSFile *next;
    u32 savedInterrupts;
    u32 first;

    savedInterrupts = OS_DisableInterrupts();
    if (archive->mFlag & ARCHIVE_FLAG_CANCEL_PENDING) {
        archive->mFlag &= ~ARCHIVE_FLAG_CANCEL_PENDING;
        file = archive->mList.mNext;
        if (file != NULL) {
            do {
                next = file->mLink.mNext;
                if (((file->mStat & FILE_STATUS_BIT_CANCEL) ? 1 : 0) != 0) {
                    if (archive->mList.mNext == file) {
                        archive->mList.mNext = next;
                    }
                    FSi_ReleaseCommand(file, 3);
                    if (next == NULL) {
                        next = archive->mList.mNext;
                    }
                }
                file = next;
            } while (next != NULL);
        }
    }
    if (!(archive->mFlag & ARCHIVE_FLAG_SUSPEND_REQUESTED) &&
        ((archive->mFlag & ARCHIVE_FLAG_SUSPENDED) ? 1 : 0) == 0 && (file = archive->mList.mNext) != NULL) {
        first = ((archive->mFlag & ARCHIVE_FLAG_RUNNING) ? 1 : 0) == 0;
        if (first != 0) {
            archive->mFlag |= ARCHIVE_FLAG_RUNNING;
        }
        OS_RestoreInterrupts(savedInterrupts);
        if (first != 0 && (archive->mProcFlag & ARCHIVE_PROC_START_RUN)) {
            archive->mProc(file, ARCHIVE_COMMAND_INDEX_START_RUN);
        }
        savedInterrupts = OS_DisableInterrupts();
        file->mStat |= FILE_STATUS_BIT_STARTED;
        if (((file->mStat & FILE_STATUS_BIT_SYNC) ? 1 : 0) != 0) {
            OS_WakeupThread(&file->mQueue);
            OS_RestoreInterrupts(savedInterrupts);
            return NULL;
        }
        OS_RestoreInterrupts(savedInterrupts);
        return file;
    }
    if (archive->mFlag & ARCHIVE_FLAG_RUNNING) {
        archive->mFlag &= ~ARCHIVE_FLAG_RUNNING;
        if (archive->mProcFlag & ARCHIVE_PROC_STOP_RUN) {
            FS_InitFile(&procFile);
            procFile.mArc = archive;
            archive->mProc(&procFile, ARCHIVE_COMMAND_INDEX_STOP_RUN);
        }
    }
    if (archive->mFlag & ARCHIVE_FLAG_SUSPEND_REQUESTED) {
        archive->mFlag &= ~ARCHIVE_FLAG_SUSPEND_REQUESTED;
        archive->mFlag |= ARCHIVE_FLAG_SUSPENDED;
        OS_WakeupThread(&archive->mStatQ);
    }
    OS_RestoreInterrupts(savedInterrupts);
    return NULL;
}
