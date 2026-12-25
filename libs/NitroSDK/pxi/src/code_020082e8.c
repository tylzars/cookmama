#include "code_020082e8.h"
#include "code_02008934.h"
#include "code_020084c8.h"
#include "code_02004b18.h"
#include "code_020091a8.h"
#include "file_command_handlers.h"

s32 (*const data_02080a84[9])() = {
    (s32(*)()) FSi_ReadFileCommand,     (s32(*)()) FSi_WriteFileCommand,      (s32(*)()) FSi_SeekDirCommand,
    (s32(*)()) FSi_ReadDirCommand,      (s32(*)()) FSi_FindPathCommand,       (s32(*)()) FSi_GetPathCommand,
    (s32(*)()) FSi_OpenFileFastCommand, (s32(*)()) FSi_OpenFileDirectCommand, (s32(*)()) FSi_CloseFileCommand,
};

static inline BOOL IsSync(FSFile *a0) {
    return (a0->mStat & 4) ? TRUE : FALSE;
}

s32 FSi_TranslateCommand(FSFile *file, u32 command) {
    s32 v1;
    FSArchive *v2 = file->mArc;
    u32 v3 = 1 << command;
    u32 v4;

    if (IsSync(file)) {
        v2->mFlag |= 0x200;
    } else {
        v2->mFlag |= 0x100;
    }
    if (v2->mProcFlag & v3) {
        v1 = v2->mProc(file, command);
        switch (v1) {
            case 0:
            case 1:
            case 4:
                file->mError = v1;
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
        v1 = data_02080a84[command](file);
    }
    if (v1 == 6) {
        if (IsSync(file)) {
            v4 = OS_DisableInterrupts();
            if (v2->mFlag & 0x200) {
                do {
                    OS_SleepThread(&v2->mSyncQ);
                } while (v2->mFlag & 0x200);
            }
            v1 = file->mError;
            OS_RestoreInterrupts(v4);
        }
    } else if (IsSync(file)) {
        v2->mFlag &= ~0x200;
        file->mError = v1;
    } else {
        v2->mFlag &= ~0x100;
        FSi_ReleaseCommand(file, v1);
    }
    return v1;
}
