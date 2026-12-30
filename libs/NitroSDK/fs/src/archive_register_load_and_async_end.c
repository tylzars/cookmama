#include "archive_register_load_and_async_end.h"
#include "archive_register_load_and_command_queue.h"
#include "thread_scheduler.h"
#include "file_command_translation.h"
#include "archive_lookup_by_name.h"
#include "next_archive_command.h"
#include "loaded_archive_table_read.h"
#include "archive_memory_read_write_callbacks.h"
#include "packed_archive_name.h"
#include "file_read_and_seek.h"
#include "file_open_and_close.h"
#include "file_lookup_open_and_read_request.h"
#include "file_command_handlers.h"

FileCommandData current_dir_pos;

FSArchive *arc_list;

u32 FS_RegisterArchiveName(FSArchive *archive, const char *name, s32 nameLen) {
    s32 result;
    s32 savedInterrupts;
    FSArchive *tail;
    FSArchive *next;

    result = 0;
    savedInterrupts = OS_DisableInterrupts();
    if (!FS_FindArchive(name, nameLen)) {
        tail = arc_list;
        if (!tail) {
            arc_list = archive;
            current_dir_pos.h.mArc = archive;
            current_dir_pos.h.mPos = 0;
            current_dir_pos.h.mIndex = 0;
            current_dir_pos.h.mOwnId = 0;
        } else {
            for (next = tail->mNext; next; next = next->mNext) {
                tail = next;
            }
            tail->mNext = archive;
            archive->mPrev = tail;
        }
        archive->mName = FSi_GetPackedName((const u8 *) name, nameLen);
        result = 1;
        archive->mFlag = archive->mFlag | 1;
    }
    OS_RestoreInterrupts(savedInterrupts);
    return result;
}

u32 FS_LoadArchive(FSArchive *archive, u8 *base, u32 fat, u32 fatSize, u32 fnt, u32 fntSize,
                   FS_ARCHIVE_READ_FUNC readFunc, FS_ARCHIVE_WRITE_FUNC writeFunc) {
    FS_ARCHIVE_READ_FUNC read;
    FS_ARCHIVE_WRITE_FUNC write;

    archive->mBase = base;
    archive->mFatSize = fatSize;
    archive->mFatBak = fat;
    archive->mFat = archive->mFatBak;
    archive->mFntSize = fntSize;
    read = readFunc;
    archive->mFntBak = fnt;
    archive->mFnt = archive->mFntBak;
    if (read == NULL) {
        read = FSi_ReadMemCallback;
    }
    write = writeFunc;
    archive->mRead = read;
    if (write == NULL) {
        write = FSi_WriteMemCallback;
    }
    archive->mWrite = write;
    archive->mTable = archive->mRead;
    archive->mLoadMem = 0;
    archive->mFlag = archive->mFlag | ARCHIVE_FLAG_LOADED;
    return 1;
}

s32 FS_LoadArchiveTables(FSArchive *archive, s32 mem, u32 maxSize) {
    u32 totalSize;
    s32 tableDst;
    s32 fatOffset;
    s32 fntOffset;
    void *fntDst;
    FSFile tableFile;

    totalSize = (u32) ((s32) (archive->mFatSize + archive->mFntSize + 0x20) + 0x1f) & ~0x1f;
    if (totalSize <= maxSize) {
        tableDst = (mem + 0x1f) & ~0x1f;
        FS_InitFile(&tableFile);
        fatOffset = archive->mFat;
        if (FS_OpenFileDirect(&tableFile, archive, fatOffset, fatOffset + archive->mFatSize, -1) != 0) {
            if (FS_ReadFile(&tableFile, (void *) tableDst, archive->mFatSize) < 0) {
                MI_CpuFill8((void *) tableDst, 0, archive->mFatSize);
            }
            FS_CloseFile(&tableFile);
        }
        archive->mFat = tableDst;
        fntOffset = archive->mFnt;
        fntDst = (void *) (tableDst + archive->mFatSize);
        if (FS_OpenFileDirect(&tableFile, archive, fntOffset, fntOffset + archive->mFntSize, -1) != 0) {
            if (FS_ReadFile(&tableFile, fntDst, archive->mFntSize) < 0) {
                MI_CpuFill8(fntDst, 0, archive->mFntSize);
            }
            FS_CloseFile(&tableFile);
        }
        archive->mFnt = (u32) fntDst;
        archive->mLoadMem = mem;
        archive->mTable = FSi_ReadMemoryCore;
        archive->mFlag = archive->mFlag | ARCHIVE_FLAG_TABLES_IN_MEMORY;
    }
    return totalSize;
}

void FS_SetArchiveProc(FSArchive *archive, FS_ARCHIVE_PROC_FUNC proc, s32 flags) {
    FS_ARCHIVE_PROC_FUNC newProc;
    s32 newFlags;
    newProc = proc;
    newFlags = flags;
    if (newFlags == 0) {
        newProc = NULL;
    } else if (newProc == NULL) {
        newFlags = 0;
    }
    archive->mProc = newProc;
    archive->mProcFlag = newFlags;
}

void FS_NotifyArchiveAsyncEnd(FSArchive *archive, s32 result) {
    FSFile *file;
    FSFile *next;
    FSFile *syncFile;
    s32 savedInterrupts;

    if ((archive->mFlag & ARCHIVE_FLAG_ASYNC_COMMAND) != 0) {
        file = archive->mList.mNext;
        archive->mFlag = archive->mFlag & ~ARCHIVE_FLAG_ASYNC_COMMAND;
        FSi_ReleaseCommand(file, result);
        next = FSi_NextCommand(archive);
        if (!next) {
            return;
        }
        FSi_ExecuteAsyncCommand(next);
        return;
    }
    syncFile = archive->mList.mNext;
    savedInterrupts = OS_DisableInterrupts();
    syncFile->mError = result;
    archive->mFlag = archive->mFlag & ~ARCHIVE_FLAG_SYNC_COMMAND;
    OS_WakeupThread(&archive->mSyncQ);
    OS_RestoreInterrupts(savedInterrupts);
}
