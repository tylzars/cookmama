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

u32 func_020090e8(FSArchive *a0, const char *a1, s32 a2) {
    s32 v1;
    s32 v2;
    FSArchive *v3;
    FSArchive *v4;

    v1 = 0;
    v2 = OS_DisableInterrupts();
    if (!FS_FindArchive(a1, a2)) {
        v3 = arc_list;
        if (!v3) {
            arc_list = a0;
            data_020c4b2c.mUnk_00.mUnk_00 = a0;
            data_020c4b2c.mUnk_00.mUnk_08 = 0;
            data_020c4b2c.mUnk_00.mUnk_06 = 0;
            data_020c4b2c.mUnk_00.mUnk_04 = 0;
        } else {
            for (v4 = v3->mNext; v4; v4 = v4->mNext) {
                v3 = v4;
            }
            v3->mNext = a0;
            a0->mPrev = v3;
        }
        a0->mName = FSi_GetPackedName((const u8 *) a1, a2);
        v1 = 1;
        a0->mFlag = a0->mFlag | 1;
    }
    OS_RestoreInterrupts(v2);
    return v1;
}

u32 func_02009070(FSArchive *a0, u8 *a1, u32 a2, u32 a3, u32 a4, u32 a5, FS_ARCHIVE_READ_FUNC a6,
                  FS_ARCHIVE_WRITE_FUNC a7) {
    FS_ARCHIVE_READ_FUNC v1;
    FS_ARCHIVE_WRITE_FUNC v2;

    a0->mBase = a1;
    a0->mFatSize = a3;
    a0->mFatBak = a2;
    a0->mFat = a0->mFatBak;
    a0->mFntSize = a5;
    v1 = a6;
    a0->mFntBak = a4;
    a0->mFnt = a0->mFntBak;
    if (v1 == 0) {
        v1 = func_02009720;
    }
    v2 = a7;
    a0->mRead = v1;
    if (v2 == 0) {
        v2 = func_020096f4;
    }
    a0->mWrite = v2;
    a0->mTable = a0->mRead;
    a0->mLoadMem = 0;
    a0->mFlag = a0->mFlag | 2;
    return 1;
}

// non-matching: size: 4 bytes smaller (0x128 vs 0x12c); 11 words differ (first +0x1c)
s32 func_02008f44(FSArchive *a0, s32 a1, u32 a2) {
    u32 v1;
    s32 v2;
    s32 v3;
    s32 v4;
    void *v5;
    FSFile b4;

    v1 = (a0->mFatSize + a0->mFntSize + 0x3f) & ~0x1f;
    if (v1 <= a2) {
        v2 = (a1 + 0x1f) & ~0x1f;
        func_02009c90((struct Unk02009c90 *) &b4);
        v3 = a0->mFat;
        if (func_02009a0c((struct Unk020098f8 *) &b4, a0, v3, v3 + a0->mFatSize, -1) != 0) {
            if (func_02009818(&b4, (void *) v2, a0->mFatSize) < 0) {
                MI_CpuFill8((void *) v2, 0, a0->mFatSize);
            }
            FS_CloseFile(&b4);
        }
        a0->mFat = v2;
        v4 = a0->mFnt;
        v5 = (void *) (v2 + a0->mFatSize);
        if (func_02009a0c((struct Unk020098f8 *) &b4, a0, v4, v4 + a0->mFntSize, -1) != 0) {
            if (func_02009818(&b4, v5, a0->mFntSize) < 0) {
                MI_CpuFill8(v5, 0, a0->mFntSize);
            }
            FS_CloseFile(&b4);
        }
        a0->mFnt = (u32) v5;
        a0->mLoadMem = a1;
        a0->mTable = FSi_ReadMemoryCore;
        a0->mFlag = a0->mFlag | 4;
    }
    return v1;
}

void func_02008f24(FSArchive *a0, FS_ARCHIVE_PROC_FUNC a1, s32 a2) {
    FS_ARCHIVE_PROC_FUNC v1;
    s32 v2;
    v1 = a1;
    v2 = a2;
    if (v2 == 0) {
        v1 = 0;
    } else if (v1 == 0) {
        v2 = 0;
    }
    a0->mProc = v1;
    a0->mProcFlag = v2;
}

void func_02008ea4(FSArchive *a0, s32 a1) {
    FSFile *v1;
    FSFile *v2;
    FSFile *v3;
    s32 v4;

    if ((a0->mFlag & 0x100) != 0) {
        v1 = a0->mList.mNext;
        a0->mFlag = a0->mFlag & ~0x100;
        FSi_ReleaseCommand(v1, a1);
        v2 = func_020094d8(a0);
        if (!v2) {
            return;
        }
        FSi_ExecuteAsyncCommand(v2);
        return;
    }
    v3 = a0->mList.mNext;
    v4 = OS_DisableInterrupts();
    v3->mError = a1;
    a0->mFlag = a0->mFlag & ~0x200;
    OS_WakeupThread(&a0->mSyncQ);
    OS_RestoreInterrupts(v4);
}
