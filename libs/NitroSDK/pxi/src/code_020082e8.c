#include "code_020082e8.h"
#include "code_02008934.h"
#include "code_020084c8.h"
#include "code_02004b18.h"
#include "code_020091a8.h"
#include "file_command_handlers.h"

s32 (*const data_02080a84[9])() = {
    (s32(*)()) func_02008d30, (s32(*)()) func_02008cf8, (s32(*)()) func_02008c60,
    (s32(*)()) func_02008b50, (s32(*)()) func_02008934, (s32(*)()) func_02008574,
    (s32(*)()) func_020084f8, (s32(*)()) func_020084d0, (s32(*)()) func_020084c8,
};

static inline BOOL IsSync(FSFile *a0) {
    return (a0->mStat & 4) ? TRUE : FALSE;
}

s32 func_020082e8(FSFile *a0, u32 a1) {
    s32 v1;
    FSArchive *v2 = a0->mArc;
    u32 v3 = 1 << a1;
    u32 v4;

    if (IsSync(a0)) {
        v2->mFlag |= 0x200;
    } else {
        v2->mFlag |= 0x100;
    }
    if (v2->mProcFlag & v3) {
        v1 = v2->mProc(a0, a1);
        switch (v1) {
            case 0:
            case 1:
            case 4:
                a0->mError = v1;
                break;
            case 8:
                v2->mProcFlag &= ~v3;
                v1 = 7;
                break;
        }
    } else {
        v1 = 7;
    }
    if (v1 == 7) {
        v1 = data_02080a84[a1](a0);
    }
    if (v1 == 6) {
        if (IsSync(a0)) {
            v4 = OS_DisableInterrupts();
            if (v2->mFlag & 0x200) {
                do {
                    OS_SleepThread(&v2->mSyncQ);
                } while (v2->mFlag & 0x200);
            }
            v1 = a0->mError;
            OS_RestoreInterrupts(v4);
        }
    } else if (IsSync(a0)) {
        v2->mFlag &= ~0x200;
        a0->mError = v1;
    } else {
        v2->mFlag &= ~0x100;
        FSi_ReleaseCommand(a0, v1);
    }
    return v1;
}
