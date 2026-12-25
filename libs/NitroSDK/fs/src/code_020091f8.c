#include "code_020091f8.h"
#include "archive_register_load_and_command_queue.h"
#include "code_02004850.h"
#include "code_02004b18.h"
#include "code_02008ea4.h"
#include "code_020091a8.h"
#include "code_020093ec.h"
#include "file_command_handlers.h"

static inline u32 IsArchiveStopped(FSArchive *a) {
    return (a->mFlag & 8) ? 1 : 0;
}

static inline u32 IsFileSync(FSFile *a) {
    return (a->mStat & 4) ? 1 : 0;
}

u32 FSi_SendCommand(FSFile *file, u32 command) {
    FSArchive *v1 = file->mArc;
    u32 k = 1 << command;
    u32 v2;
    FSFileLink *q;
    FSFile *m;
    FSFile *n;

    file->mCommand = command;
    file->mError = 2;
    file->mStat |= 1;
    v2 = OS_DisableInterrupts();
    if ((v1->mFlag & 0x80) != 0) {
        FSi_ReleaseCommand(file, 3);
        OS_RestoreInterrupts(v2);
        return 0;
    }
    if ((k & 0x1fc) != 0) {
        file->mStat |= 4;
    }
    q = &v1->mList;
    m = file->mLink.mPrev;
    n = file->mLink.mNext;
    if (m) {
        m->mLink.mNext = n;
    }
    if (n) {
        n->mLink.mPrev = m;
    }
    while (q->mNext) {
        q = &q->mNext->mLink;
    }
    q->mNext = file;
    file->mLink.mPrev = (FSFile *) q;
    file->mLink.mNext = 0;
    if (!IsArchiveStopped(v1) && (v1->mFlag & 0x10) == 0) {
        v1->mFlag |= 0x10;
        OS_RestoreInterrupts(v2);
        if ((v1->mProcFlag & 0x200) != 0) {
            v1->mProc(file, 9);
        }
        v2 = OS_DisableInterrupts();
        file->mStat |= 0x40;
        if (!IsFileSync(file)) {
            OS_RestoreInterrupts(v2);
            FSi_ExecuteAsyncCommand(file);
            return 1;
        }
        OS_RestoreInterrupts(v2);
    } else {
        if (!IsFileSync(file)) {
            OS_RestoreInterrupts(v2);
            return 1;
        }
        do {
            OS_SleepThread(&file->mQueue);
        } while ((file->mStat & 0x40) == 0);
        OS_RestoreInterrupts(v2);
    }
    return FSi_ExecuteSyncCommand(file);
}

void FS_InitArchive(FSArchive *archive) {
    MI_CpuFill8(archive, 0, 0x5c);
    archive->mSyncQ.mTail = 0;
    archive->mSyncQ.mHead = archive->mSyncQ.mTail;
    archive->mStatQ.mTail = 0;
    archive->mStatQ.mHead = archive->mStatQ.mTail;
}
