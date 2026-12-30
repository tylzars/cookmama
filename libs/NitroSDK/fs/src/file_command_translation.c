#include "file_command_translation.h"
#include "file_read_write_and_directory_commands.h"
#include "file_path_and_open_close_commands.h"
#include "thread_scheduler.h"
#include "archive_lookup_by_name.h"
#include "file_command_handlers.h"

s32 (*const fsi_default_command[9])() = {
    (s32(*)()) FSi_ReadFileCommand,     (s32(*)()) FSi_WriteFileCommand,      (s32(*)()) FSi_SeekDirCommand,
    (s32(*)()) FSi_ReadDirCommand,      (s32(*)()) FSi_FindPathCommand,       (s32(*)()) FSi_GetPathCommand,
    (s32(*)()) FSi_OpenFileFastCommand, (s32(*)()) FSi_OpenFileDirectCommand, (s32(*)()) FSi_CloseFileCommand,
};

static inline BOOL IsSync(FSFile *file) {
    return (file->mStat & 4) ? TRUE : FALSE;
}

s32 FSi_TranslateCommand(FSFile *file, u32 command) {
    s32 result;
    FSArchive *archive = file->mArc;
    u32 mask = 1 << command;
    u32 enabled;

    if (IsSync(file)) {
        archive->mFlag |= 0x200;
    } else {
        archive->mFlag |= 0x100;
    }
    if (archive->mProcFlag & mask) {
        result = archive->mProc(file, command);
        switch (result) {
            case 0:
            case 1:
            case 4:
                file->mError = result;
                break;
            case 8:
                archive->mProcFlag &= ~mask;
                result = 7;
                break;
        }
    } else {
        result = 7;
    }
    if (result == 7) {
        result = fsi_default_command[command](file);
    }
    if (result == 6) {
        if (IsSync(file)) {
            enabled = OS_DisableInterrupts();
            if (archive->mFlag & 0x200) {
                do {
                    OS_SleepThread(&archive->mSyncQ);
                } while (archive->mFlag & 0x200);
            }
            result = file->mError;
            OS_RestoreInterrupts(enabled);
        }
    } else if (IsSync(file)) {
        archive->mFlag &= ~0x200;
        file->mError = result;
    } else {
        archive->mFlag &= ~0x100;
        FSi_ReleaseCommand(file, result);
    }
    return result;
}
