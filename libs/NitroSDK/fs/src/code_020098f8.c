#include "code_020098f8.h"

u32 func_02009990(FSFile *file, FSFileID fileId);
u32 func_02009a64(FSFileID *fileId, const char *path);
u32 func_02009230(FSFile *a0, u32 a1);

BOOL FS_OpenFile(FSFile *file, const char *path) {
    FSFileID fileID;

    if (func_02009a64(&fileID, path) != 0) {
        if (func_02009990(file, fileID) != 0) {
            return TRUE;
        }
    }
    return FALSE;
}

BOOL FS_CloseFile(FSFile *file) {
    if (func_02009230(file, 8) == 0) {
        return FALSE;
    }
    file->mArc = 0;
    file->mCommand = ARCHIVE_COMMAND_INDEX_UNSET;
    file->mStat &= ~(FILE_STATUS_BIT_IS_FILE | FILE_STATUS_BIT_IS_DIRECTORY);
    return TRUE;
}
