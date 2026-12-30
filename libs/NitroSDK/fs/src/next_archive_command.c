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
    if (archive->mFlag & 0x20) {
        archive->mFlag &= ~0x20;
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
    if (!(archive->mFlag & 0x40) && ((archive->mFlag & 8) ? 1 : 0) == 0 && (file = archive->mList.mNext) != NULL) {
        first = ((archive->mFlag & 0x10) ? 1 : 0) == 0;
        if (first != 0) {
            archive->mFlag |= 0x10;
        }
        OS_RestoreInterrupts(savedInterrupts);
        if (first != 0 && (archive->mProcFlag & 0x200)) {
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
    if (archive->mFlag & 0x10) {
        archive->mFlag &= ~0x10;
        if (archive->mProcFlag & 0x400) {
            FS_InitFile(&procFile);
            procFile.mArc = archive;
            archive->mProc(&procFile, ARCHIVE_COMMAND_INDEX_STOP_RUN);
        }
    }
    if (archive->mFlag & 0x40) {
        archive->mFlag &= ~0x40;
        archive->mFlag |= 8;
        OS_WakeupThread(&archive->mStatQ);
    }
    OS_RestoreInterrupts(savedInterrupts);
    return NULL;
}
