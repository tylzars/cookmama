#include "file_lookup_open_and_read_request.h"
#include "thread_scheduler.h"
#include "file_command_translation.h"
#include "archive_register_load_and_async_end.h"
#include "archive_lookup_by_name.h"
#include "archive_init_and_command_send.h"
#include "file_read_and_seek.h"
#include "file_open_and_close.h"
#include "file_open_read_and_seek.h"

void FS_InitFile(FSFile *file) {
    file->mLink.mPrev = NULL;
    file->mLink.mNext = file->mLink.mPrev;
    file->mQueue.mTail = NULL;
    file->mQueue.mHead = file->mQueue.mTail;
    file->mArc = NULL;
    file->mCommand = ARCHIVE_COMMAND_INDEX_UNSET;
    file->mStat = 0;
}

u32 FSi_FindPath(FSFile *dir, const u8 *path, FileCommandData *fileID, FileCommandData *dirPos) {
    FileCommandData pos;
    FSArchive *archive;
    s32 i;
    u32 character;

    if (*path == '/' || *path == '\\') {
        pos.h.mArc = current_dir_pos.h.mArc;
        pos.h.mOwnId = 0;
        pos.h.mPos = 0;
        pos.h.mIndex = 0;
        path++;
    } else {
        pos = current_dir_pos;
        for (i = 0; i <= 3; i++) {
            character = path[i];
            if (character == 0 || character == '/' || character == '\\') {
                break;
            }
            if (character == ':') {
                archive = FS_FindArchive((const char *) path, i);
                if (archive == NULL) {
                    return FALSE;
                }
                if (((archive->mFlag & ARCHIVE_FLAG_LOADED) ? 1 : 0) == 0) {
                    return FALSE;
                }
                pos.h.mArc = archive;
                pos.h.mPos = 0;
                pos.h.mIndex = 0;
                pos.h.mOwnId = 0;
                path += i + 1;
                character = *path;
                if (character == '/' || character == '\\') {
                    path++;
                }
                break;
            }
        }
    }
    dir->mArc = pos.h.mArc;
    dir->mPath = path;
    dir->mArg = pos;
    if (dirPos != NULL) {
        dir->mFindDirectory = TRUE;
        dir->mResult = dirPos;
    } else {
        dir->mFindDirectory = FALSE;
        dir->mResult = fileID;
    }
    return FSi_SendCommand(dir, 4);
}

s32 FSi_ReadFileCore(FSFile *file, void *dst, s32 len, u32 async) {
    s32 start;
    s32 requested;

    start = file->mPosition;
    requested = len;
    if (len > file->mProp.p.mUnk_08 - start) {
        len = file->mProp.p.mUnk_08 - start;
    }
    if (len < 0) {
        len = 0;
    }
    file->mArg.p.mUnk_00 = dst;
    file->mArg.p.mUnk_04 = requested;
    file->mArg.p.mUnk_08 = len;
    if (async == 0) {
        file->mStat |= FILE_STATUS_BIT_SYNC;
    }
    FSi_SendCommand(file, 0);
    if (async == 0) {
        if (FS_WaitAsync(file) != 0) {
            len = file->mPosition - start;
        } else {
            len = -1;
        }
    }
    return len;
}

u32 FS_ConvertPathToFileID(FSFileID *fileID, const char *path) {
    FSFile file;

    FS_InitFile(&file);
    return FSi_FindPath(&file, (const u8 *) path, (FileCommandData *) fileID, NULL) != 0;
}

BOOL FS_OpenFileDirect(FSFile *file, FSArchive *archive, s32 imageTop, s32 imageBottom, s32 fileIndex) {
    file->mArc = archive;
    file->mArg.w.mUnk_08 = fileIndex;
    file->mArg.w.mUnk_00 = imageTop;
    file->mArg.w.mUnk_04 = imageBottom;
    if (FSi_SendCommand(file, 7) == 0) {
        return FALSE;
    }
    file->mStat = file->mStat | FILE_STATUS_BIT_IS_FILE;
    file->mStat = file->mStat & ~FILE_STATUS_BIT_IS_DIRECTORY;
    return TRUE;
}

u32 FS_OpenFileFast(FSFile *file, FSFileID fileID) {
    if (fileID.mArc == NULL) {
        return FALSE;
    }
    file->mArc = fileID.mArc;
    file->mArg.d.mId = fileID;
    if (FSi_SendCommand(file, 6) == 0) {
        return FALSE;
    }
    file->mStat |= FILE_STATUS_BIT_IS_FILE;
    file->mStat &= ~FILE_STATUS_BIT_IS_DIRECTORY;
    return TRUE;
}
