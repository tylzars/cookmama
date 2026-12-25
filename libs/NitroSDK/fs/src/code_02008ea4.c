#include "code_02008ea4.h"
#include "archive_register_load_and_command_queue.h"
#include "code_02004850.h"
#include "code_02004b18.h"
#include "code_020082e8.h"
#include "code_020091a8.h"
#include "code_020094d8.h"
#include "code_020096d0.h"
#include "code_020096f4.h"
#include "code_02009748.h"
#include "code_020097ac.h"
#include "code_020098f8.h"
#include "code_02009990.h"
#include "file_command_handlers.h"

FileCommandData data_020c4b2c;

FSArchive *arc_list;

u32 FS_RegisterArchiveName(FSArchive *archive, const char *name, s32 nameLen) {
    s32 v1;
    s32 v2;
    FSArchive *v3;
    FSArchive *v4;

    v1 = 0;
    v2 = OS_DisableInterrupts();
    if (!FS_FindArchive(name, nameLen)) {
        v3 = arc_list;
        if (!v3) {
            arc_list = archive;
            data_020c4b2c.h.mArc = archive;
            data_020c4b2c.h.mPos = 0;
            data_020c4b2c.h.mIndex = 0;
            data_020c4b2c.h.mOwnId = 0;
        } else {
            for (v4 = v3->mNext; v4; v4 = v4->mNext) {
                v3 = v4;
            }
            v3->mNext = archive;
            archive->mPrev = v3;
        }
        archive->mName = FSi_GetPackedName((const u8 *) name, nameLen);
        v1 = 1;
        archive->mFlag = archive->mFlag | 1;
    }
    OS_RestoreInterrupts(v2);
    return v1;
}

u32 FS_LoadArchive(FSArchive *archive, u8 *base, u32 fat, u32 fatSize, u32 fnt, u32 fntSize,
                   FS_ARCHIVE_READ_FUNC readFunc, FS_ARCHIVE_WRITE_FUNC writeFunc) {
    FS_ARCHIVE_READ_FUNC v1;
    FS_ARCHIVE_WRITE_FUNC v2;

    archive->mBase = base;
    archive->mFatSize = fatSize;
    archive->mFatBak = fat;
    archive->mFat = archive->mFatBak;
    archive->mFntSize = fntSize;
    v1 = readFunc;
    archive->mFntBak = fnt;
    archive->mFnt = archive->mFntBak;
    if (v1 == 0) {
        v1 = FSi_ReadMemCallback;
    }
    v2 = writeFunc;
    archive->mRead = v1;
    if (v2 == 0) {
        v2 = FSi_WriteMemCallback;
    }
    archive->mWrite = v2;
    archive->mTable = archive->mRead;
    archive->mLoadMem = 0;
    archive->mFlag = archive->mFlag | 2;
    return 1;
}

s32 FS_LoadArchiveTables(FSArchive *archive, s32 mem, u32 maxSize) {
    u32 v1;
    s32 v2;
    s32 v3;
    s32 v4;
    void *v5;
    FSFile b4;

    v1 = (u32) ((s32) (archive->mFatSize + archive->mFntSize + 0x20) + 0x1f) & ~0x1f;
    if (v1 <= maxSize) {
        v2 = (mem + 0x1f) & ~0x1f;
        FS_InitFile(&b4);
        v3 = archive->mFat;
        if (FS_OpenFileDirect(&b4, archive, v3, v3 + archive->mFatSize, -1) != 0) {
            if (FS_ReadFile(&b4, (void *) v2, archive->mFatSize) < 0) {
                MI_CpuFill8((void *) v2, 0, archive->mFatSize);
            }
            FS_CloseFile(&b4);
        }
        archive->mFat = v2;
        v4 = archive->mFnt;
        v5 = (void *) (v2 + archive->mFatSize);
        if (FS_OpenFileDirect(&b4, archive, v4, v4 + archive->mFntSize, -1) != 0) {
            if (FS_ReadFile(&b4, v5, archive->mFntSize) < 0) {
                MI_CpuFill8(v5, 0, archive->mFntSize);
            }
            FS_CloseFile(&b4);
        }
        archive->mFnt = (u32) v5;
        archive->mLoadMem = mem;
        archive->mTable = FSi_ReadMemoryCore;
        archive->mFlag = archive->mFlag | 4;
    }
    return v1;
}

void FS_SetArchiveProc(FSArchive *archive, FS_ARCHIVE_PROC_FUNC proc, s32 flags) {
    FS_ARCHIVE_PROC_FUNC v1;
    s32 v2;
    v1 = proc;
    v2 = flags;
    if (v2 == 0) {
        v1 = 0;
    } else if (v1 == 0) {
        v2 = 0;
    }
    archive->mProc = v1;
    archive->mProcFlag = v2;
}

void FS_NotifyArchiveAsyncEnd(FSArchive *archive, s32 result) {
    FSFile *v1;
    FSFile *v2;
    FSFile *v3;
    s32 v4;

    if ((archive->mFlag & 0x100) != 0) {
        v1 = archive->mList.mNext;
        archive->mFlag = archive->mFlag & ~0x100;
        FSi_ReleaseCommand(v1, result);
        v2 = FSi_NextCommand(archive);
        if (!v2) {
            return;
        }
        FSi_ExecuteAsyncCommand(v2);
        return;
    }
    v3 = archive->mList.mNext;
    v4 = OS_DisableInterrupts();
    v3->mError = result;
    archive->mFlag = archive->mFlag & ~0x200;
    OS_WakeupThread(&archive->mSyncQ);
    OS_RestoreInterrupts(v4);
}
