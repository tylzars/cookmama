#include "code_020091f8.h"
#include "archive_register_load_and_command_queue.h"
#include "code_02004850.h"
#include "code_02004b18.h"
#include "code_02008ea4.h"
#include "code_020091a8.h"
#include "code_020093ec.h"
#include "file_command_handlers.h"

static inline u32 func_02009230_inline(FSArchive *a) {
    return (a->mFlag & 8) ? 1 : 0;
}

static inline u32 func_02009230_inline2(FSFile *a) {
    return (a->mStat & 4) ? 1 : 0;
}

u32 func_02009230(FSFile *a0, u32 a1) {
    FSArchive *v1 = a0->mArc;
    u32 k = 1 << a1;
    u32 v2;
    FSFileLink *q;
    FSFile *m;
    FSFile *n;

    a0->mCommand = a1;
    a0->mError = 2;
    a0->mStat |= 1;
    v2 = OS_DisableInterrupts();
    if ((v1->mFlag & 0x80) != 0) {
        FSi_ReleaseCommand(a0, 3);
        OS_RestoreInterrupts(v2);
        return 0;
    }
    if ((k & 0x1fc) != 0) {
        a0->mStat |= 4;
    }
    q = &v1->mList;
    m = a0->mLink.mPrev;
    n = a0->mLink.mNext;
    if (m) {
        m->mLink.mNext = n;
    }
    if (n) {
        n->mLink.mPrev = m;
    }
    while (q->mNext) {
        q = &q->mNext->mLink;
    }
    q->mNext = a0;
    a0->mLink.mPrev = (FSFile *) q;
    a0->mLink.mNext = 0;
    if (!func_02009230_inline(v1) && (v1->mFlag & 0x10) == 0) {
        v1->mFlag |= 0x10;
        OS_RestoreInterrupts(v2);
        if ((v1->mProcFlag & 0x200) != 0) {
            v1->mProc(a0, 9);
        }
        v2 = OS_DisableInterrupts();
        a0->mStat |= 0x40;
        if (!func_02009230_inline2(a0)) {
            OS_RestoreInterrupts(v2);
            FSi_ExecuteAsyncCommand(a0);
            return 1;
        }
        OS_RestoreInterrupts(v2);
    } else {
        if (!func_02009230_inline2(a0)) {
            OS_RestoreInterrupts(v2);
            return 1;
        }
        do {
            OS_SleepThread(&a0->mQueue);
        } while ((a0->mStat & 0x40) == 0);
        OS_RestoreInterrupts(v2);
    }
    return FSi_ExecuteSyncCommand(a0);
}

void func_020091f8(FSArchive *a0) {
    MI_CpuFill8(((struct Unk020c4b28 *) a0), 0, 0x5c);
    ((struct Unk020c4b28 *) a0)->mUnk_10 = 0;
    ((struct Unk020c4b28 *) a0)->mUnk_0c = ((struct Unk020c4b28 *) a0)->mUnk_10;
    ((struct Unk020c4b28 *) a0)->mUnk_18 = 0;
    ((struct Unk020c4b28 *) a0)->mUnk_14 = ((struct Unk020c4b28 *) a0)->mUnk_18;
}
