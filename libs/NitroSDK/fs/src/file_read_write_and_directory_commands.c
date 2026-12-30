#include "file_read_write_and_directory_commands.h"
#include "thread_scheduler.h"
#include "file_command_translation.h"
#include "file_path_and_open_close_commands.h"
#include "path_name_compare_ignoring_case.h"
#include "archive_lookup_by_name.h"
#include "file_open_and_close.h"
#include "synchronous_archive_command.h"

void FSi_ReadTable(FSiSyncReadParam *param, void *dst, s32 len) {
    FSArchive *archive;
    s32 result;
    s32 savedInterrupts;
    OSThreadQueue *syncQ;

    archive = param->mArc;
    archive->mFlag = archive->mFlag | ARCHIVE_FLAG_SYNC_COMMAND;
    result = archive->mTable(archive, dst, param->mPos, len);
    switch (result) {
        case ARCHIVE_COMMAND_RESULT_SUCCESS:
        case ARCHIVE_COMMAND_RESULT_FAILED:
            archive->mFlag = archive->mFlag & ~ARCHIVE_FLAG_SYNC_COMMAND;
            break;
        case ARCHIVE_COMMAND_RESULT_RUNNING_IN_BACKGROUND:
            savedInterrupts = OS_DisableInterrupts();
            if ((archive->mFlag & ARCHIVE_FLAG_SYNC_COMMAND) != 0) {
                syncQ = &archive->mSyncQ;
                do {
                    OS_SleepThread(syncQ);
                } while ((archive->mFlag & ARCHIVE_FLAG_SYNC_COMMAND) != 0);
            }
            OS_RestoreInterrupts(savedInterrupts);
            break;
    }
    param->mPos = param->mPos + len;
}

void FSi_SeekDirDirect(FSFile *dir, s32 id) {
    dir->mStat = dir->mStat | 4;
    dir->mArg.h.mArc = dir->mArc;
    dir->mArg.h.mPos = 0;
    dir->mArg.h.mIndex = 0;
    dir->mArg.h.mOwnId = id;
    FSi_TranslateCommand(dir, 2);
}

void FSi_ReadFileCommand(FSFile *file) {
    s32 pos;
    s32 len;
    FSArchive *archive;
    void *dst;

    pos = file->mPosition;
    len = file->mArg.p.mUnk_08;
    archive = file->mArc;
    dst = file->mArg.p.mUnk_00;
    file->mPosition = pos + len;
    archive->mRead(archive, dst, pos, len);
}

void FSi_WriteFileCommand(FSFile *file) {
    s32 pos;
    s32 len;
    FSArchive *archive;
    void *src;

    pos = file->mPosition;
    len = file->mArg.p.mUnk_08;
    archive = file->mArc;
    src = file->mArg.p.mUnk_00;
    file->mPosition = pos + len;
    archive->mWrite(archive, src, pos, len);
}

s32 FSi_SeekDirCommand(FSFile *dir) {
    FSArchive *archive;
    FileCommandData *arg;
    struct FSArchiveFNT tableEntry;
    FSiSyncReadParam readParam;

    archive = dir->mArc;
    arg = &dir->mArg;
    readParam.mArc = archive;
    readParam.mPos = archive->mFnt + (arg->h.mOwnId << 3);
    FSi_ReadTable(&readParam, &tableEntry, 8);
    dir->mProp = *arg;
    if (arg->h.mIndex == 0 && arg->h.mPos == 0) {
        dir->mProp.h.mIndex = tableEntry.mIndex;
        dir->mProp.h.mPos = archive->mFnt + tableEntry.mStart;
    }
    dir->mParentId = tableEntry.mParent & FILE_DIR_ID_MASK;
    return 0;
}

s32 FSi_ReadDirCommand(FSFile *dir) {
    struct FSDirEntry *entry;
    s32 headerValue;
    s32 nameLength;
    u8 header;
    u16 dirId;
    FSiSyncReadParam readParam;

    entry = dir->mArg.e.mEntry;
    readParam.mArc = dir->mArc;
    readParam.mPos = dir->mProp.h.mPos;
    FSi_ReadTable(&readParam, &header, 1);
    headerValue = header;
    entry->mNameLength = headerValue & 0x7f;
    entry->mIsDirectory = (headerValue >> 7) & 1;
    nameLength = entry->mNameLength;
    if (nameLength == 0) {
        return 1;
    }
    if (dir->mArg.e.mSkipString != 0) {
        readParam.mPos = readParam.mPos + nameLength;
    } else {
        FSi_ReadTable(&readParam, entry->mName, nameLength);
        entry->mName[entry->mNameLength] = 0;
    }
    if (entry->mIsDirectory != 0) {
        FSi_ReadTable(&readParam, &dirId, 2);
        entry->mUnk_00.h.mArc = dir->mArc;
        entry->mUnk_00.h.mOwnId = dirId & 0xfff;
        entry->mUnk_00.h.mIndex = 0;
        entry->mUnk_00.h.mPos = 0;
    } else {
        entry->mUnk_00.d.mId.mArc = dir->mArc;
        entry->mUnk_00.d.mId.mFileId = dir->mProp.h.mIndex;
        dir->mProp.h.mIndex = dir->mProp.h.mIndex + 1;
    }
    dir->mProp.h.mPos = readParam.mPos;
    return 0;
}

static inline BOOL IsPathNameChar(u32 character) {
    BOOL result = FALSE;

    if (character != 0 && character != '/' && character != '\\') {
        result = TRUE;
    }
    return result;
}

s32 FSi_FindPathCommand(FSFile *dir) {
    struct FSDirEntry entry;
    const u8 *path;
    u32 wantsDir;
    u32 isDirName;
    s32 nameLen;

    path = dir->mPath;
    wantsDir = dir->mFindDirectory;
    FSi_TranslateCommand(dir, 2);
    while (*path != 0) {
        for (nameLen = 0; IsPathNameChar(isDirName = path[nameLen]); nameLen++) {
        }

        if (isDirName != 0 || wantsDir != 0) {
            isDirName = 1;
        }
        if (nameLen == 0) {
            return 1;
        }
        if (*path == '.') {
            if (nameLen == 1) {
                path = path + 1;
                goto next;
            }
            if (nameLen == 2 & path[1] == '.') {
                if (dir->mProp.h.mOwnId != 0) {
                    FSi_SeekDirDirect(dir, dir->mParentId);
                }
                path = path + 2;
                goto next;
            }
        }
        if (nameLen > 0x7f) {
            return 1;
        }
        dir->mArg.e.mEntry = &entry;
        dir->mArg.e.mSkipString = FALSE;
        do {
            if (FSi_TranslateCommand(dir, 3) != 0) {
                return 1;
            }
        } while (isDirName != entry.mIsDirectory || nameLen != entry.mNameLength ||
                 FSi_StrNICmp(path, entry.mName, nameLen) != 0);
        if (isDirName != 0) {
            dir->mArg = entry.mUnk_00;
            path = path + nameLen;
            FSi_TranslateCommand(dir, 2);
        } else {
            if (wantsDir != 0) {
                return 1;
            }
            dir->mResult->d.mId = entry.mUnk_00.d.mId;
            return 0;
        }
    next:
        path += *path != 0;
    }

    if (wantsDir == 0) {
        return 1;
    }
    *dir->mResult = dir->mProp;
    return 0;
}
