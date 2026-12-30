#include "file_command_translation.h"
#include "file_read_write_and_directory_commands.h"
#include "file_path_and_open_close_commands.h"
#include "thread_scheduler.h"
#include "archive_lookup_by_name.h"
#include "file_command_handlers.h"
#include "file_open_and_close.h"
#include "synchronous_archive_command.h"

s32 (*const fsi_default_command[9])() = {
    (s32(*)()) FSi_ReadFileCommand,     (s32(*)()) FSi_WriteFileCommand,      (s32(*)()) FSi_SeekDirCommand,
    (s32(*)()) FSi_ReadDirCommand,      (s32(*)()) FSi_FindPathCommand,       (s32(*)()) FSi_GetPathCommand,
    (s32(*)()) FSi_OpenFileFastCommand, (s32(*)()) FSi_OpenFileDirectCommand, (s32(*)()) FSi_CloseFileCommand,
};

static inline BOOL IsSync(FSFile *file) {
    return (file->mStat & FILE_STATUS_BIT_SYNC) ? TRUE : FALSE;
}

s32 FSi_TranslateCommand(FSFile *file, u32 command) {
    s32 result;
    FSArchive *archive = file->mArc;
    u32 mask = 1 << command;
    u32 enabled;

    if (IsSync(file)) {
        archive->mFlag |= ARCHIVE_FLAG_SYNC_COMMAND;
    } else {
        archive->mFlag |= ARCHIVE_FLAG_ASYNC_COMMAND;
    }
    if (archive->mProcFlag & mask) {
        result = archive->mProc(file, command);
        switch (result) {
            case ARCHIVE_COMMAND_RESULT_SUCCESS:
            case ARCHIVE_COMMAND_RESULT_FAILED:
            case ARCHIVE_COMMAND_RESULT_UNSUPPORTED:
                file->mError = result;
                break;
            case ARCHIVE_COMMAND_RESULT_NOT_HANDLED:
                archive->mProcFlag &= ~mask;
                result = ARCHIVE_COMMAND_RESULT_USE_DEFAULT;
                break;
        }
    } else {
        result = ARCHIVE_COMMAND_RESULT_USE_DEFAULT;
    }
    if (result == ARCHIVE_COMMAND_RESULT_USE_DEFAULT) {
        result = fsi_default_command[command](file);
    }
    if (result == ARCHIVE_COMMAND_RESULT_RUNNING_IN_BACKGROUND) {
        if (IsSync(file)) {
            enabled = OS_DisableInterrupts();
            if (archive->mFlag & ARCHIVE_FLAG_SYNC_COMMAND) {
                do {
                    OS_SleepThread(&archive->mSyncQ);
                } while (archive->mFlag & ARCHIVE_FLAG_SYNC_COMMAND);
            }
            result = file->mError;
            OS_RestoreInterrupts(enabled);
        }
    } else if (IsSync(file)) {
        archive->mFlag &= ~ARCHIVE_FLAG_SYNC_COMMAND;
        file->mError = result;
    } else {
        archive->mFlag &= ~ARCHIVE_FLAG_ASYNC_COMMAND;
        FSi_ReleaseCommand(file, result);
    }
    return result;
}
