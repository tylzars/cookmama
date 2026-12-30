#include "file_open_and_close.h"
#include "file_lookup_open_and_read_request.h"

u32 FSi_SendCommand(FSFile *file, u32 command);

BOOL FS_OpenFile(FSFile *file, const char *path) {
    FSFileID fileID;

    if (FS_ConvertPathToFileID(&fileID, path) != 0) {
        if (FS_OpenFileFast(file, fileID) != 0) {
            return TRUE;
        }
    }
    return FALSE;
}

BOOL FS_CloseFile(FSFile *file) {
    if (FSi_SendCommand(file, 8) == 0) {
        return FALSE;
    }
    file->mArc = NULL;
    file->mCommand = ARCHIVE_COMMAND_INDEX_UNSET;
    file->mStat &= ~(FILE_STATUS_BIT_IS_FILE | FILE_STATUS_BIT_IS_DIRECTORY);
    return TRUE;
}
