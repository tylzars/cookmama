#include "code_020094d8.h"
#include "code_02004850.h"
#include "code_02004b18.h"
#include "code_020082e8.h"
#include "code_02008ea4.h"
#include "code_020091a8.h"
#include "code_020098f8.h"
#include "code_02009990.h"
#include "file_command_handlers.h"

FSFile *func_020094d8(FSArchive *v1) {
    FSFile v2;
    FSFile *v3;
    FSFile *v4;
    u32 v5;
    u32 v6;

    v5 = OS_DisableInterrupts();
    if (v1->mFlag & 0x20) {
        v1->mFlag &= ~0x20;
        v3 = v1->mList.mNext;
        if (v3 != 0) {
            do {
                v4 = v3->mLink.mNext;
                if (((v3->mStat & FILE_STATUS_BIT_CANCEL) ? 1 : 0) != 0) {
                    if (v1->mList.mNext == v3) {
                        v1->mList.mNext = v4;
                    }
                    FSi_ReleaseCommand(v3, 3);
                    if (v4 == 0) {
                        v4 = v1->mList.mNext;
                    }
                }
                v3 = v4;
            } while (v4 != 0);
        }
    }
    if (!(v1->mFlag & 0x40) && ((v1->mFlag & 8) ? 1 : 0) == 0 && (v3 = v1->mList.mNext) != 0) {
        v6 = ((v1->mFlag & 0x10) ? 1 : 0) == 0;
        if (v6 != 0) {
            v1->mFlag |= 0x10;
        }
        OS_RestoreInterrupts(v5);
        if (v6 != 0 && (v1->mProcFlag & 0x200)) {
            v1->mProc(v3, ARCHIVE_COMMAND_INDEX_START_RUN);
        }
        v5 = OS_DisableInterrupts();
        v3->mStat |= FILE_STATUS_BIT_STARTED;
        if (((v3->mStat & FILE_STATUS_BIT_SYNC) ? 1 : 0) != 0) {
            OS_WakeupThread(&v3->mQueue);
            OS_RestoreInterrupts(v5);
            return 0;
        }
        OS_RestoreInterrupts(v5);
        return v3;
    }
    if (v1->mFlag & 0x10) {
        v1->mFlag &= ~0x10;
        if (v1->mProcFlag & 0x400) {
            func_02009c90((struct Unk02009c90 *) &v2);
            v2.mArc = v1;
            v1->mProc(&v2, ARCHIVE_COMMAND_INDEX_STOP_RUN);
        }
    }
    if (v1->mFlag & 0x40) {
        v1->mFlag &= ~0x40;
        v1->mFlag |= 8;
        OS_WakeupThread(&v1->mStatQ);
    }
    OS_RestoreInterrupts(v5);
    return 0;
}
