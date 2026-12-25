#include "code_020082e8.h"
#include "code_02004b18.h"
#include "code_020091a8.h"
#include "file_command_handlers.h"

// non-matching: regs: 33 words differ (first +0x14)
s32 func_020082e8(FSFile *a0, u32 a1) {
    s32 v1;
    FSArchive *v2;
    s32 v3;
    s32 v4;
    s32 v5;
    s32 v6;
    OSThreadQueue *v7;
    s32 v8;

    v1 = 1;
    v2 = a0->mArc;
    v3 = v1 << a1;
    if ((a0->mStat & 4) == 0) {
        v1 = 0;
    }
    if (v1 != 0) {
        v2->mFlag = v2->mFlag | 0x200;
    } else {
        v2->mFlag = v2->mFlag | 0x100;
    }
    if ((v2->mProcFlag & v3) != 0) {
        v4 = v2->mProc(a0, a1);
        switch (v4) {
            case 0:
            case 1:
            case 4:
                a0->mError = v4;
                break;
            case 8:
                v2->mProcFlag = v2->mProcFlag & ~v3;
                v4 = 7;
                break;
        }
    } else {
        v4 = 7;
    }
    if (v4 == 7) {
        v4 = data_02080a84[a1](a0);
    }
    if (v4 == 6) {
        v5 = (a0->mStat & 4) != 0;
        if (v5 != 0) {
            v6 = OS_DisableInterrupts();
            if ((v2->mFlag & 0x200) != 0) {
                v7 = &v2->mSyncQ;
                do {
                    OS_SleepThread(v7);
                } while ((v2->mFlag & 0x200) != 0);
            }
            v4 = a0->mError;
            OS_RestoreInterrupts(v6);
        }
    } else {
        v8 = (a0->mStat & 4) != 0;
        if (v8 != 0) {
            v2->mFlag = v2->mFlag & ~0x200;
            a0->mError = v4;
        } else {
            v2->mFlag = v2->mFlag & ~0x100;
            FSi_ReleaseCommand(a0, v4);
        }
    }
    return v4;
}
