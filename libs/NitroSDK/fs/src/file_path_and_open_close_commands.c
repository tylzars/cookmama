#include "file_path_and_open_close_commands.h"
#include "file_command_translation.h"
#include "file_read_write_and_directory_commands.h"
#include "archive_lookup_by_name.h"
#include "file_lookup_open_and_read_request.h"
#include "file_open_and_close.h"

u8 gArchivePathDelimiter[4] = ":/";

s32 FSi_GetPathCommand(FSFile *file) {
    FSArchive *archive;
    struct FSDirEntry entry;
    FSFile searchFile;
    u32 dirId;
    u8 *buf;
    u32 dirIndex;
    u32 dirCount;
    u32 fileIdOrByteCount;
    u32 len;
    FileCommandData *arg;
    u32 parent;
    u32 isDirectory;

    archive = file->mArc;
    arg = &file->mArg;
    FS_InitFile(&searchFile);
    searchFile.mArc = file->mArc;
    isDirectory = (file->mStat & FILE_STATUS_BIT_IS_DIRECTORY) != 0;
    if (isDirectory != 0) {
        dirId = file->mProp.h.mOwnId;
        fileIdOrByteCount = 0x10000;
    } else if (fileIdOrByteCount = file->mProp.w.mUnk_00, arg->b.mTotalLen != 0) {
        dirId = arg->b.mDirId;
    } else {
        dirIndex = 0;
        dirCount = 0;
        dirId = 0x10000;
        do {
            FSi_SeekDirDirect(&searchFile, dirIndex);
            if (dirIndex == 0) {
                dirCount = searchFile.mParentId;
            }
            searchFile.mArg.e.mEntry = &entry;
            searchFile.mArg.e.mSkipString = TRUE;
            if (FSi_TranslateCommand(&searchFile, 3) == 0) {
                do {
                    if (entry.mIsDirectory == 0 && entry.mUnk_00.d.mId.mFileId == fileIdOrByteCount) {
                        dirId = searchFile.mProp.h.mOwnId;
                        break;
                    }
                } while (FSi_TranslateCommand(&searchFile, 3) == 0);
            }
            if (dirId != 0x10000) {
                break;
            }
            dirIndex++;
        } while (dirIndex < dirCount);
    }
    if (dirId == 0x10000) {
        arg->b.mTotalLen = 0;
        return 1;
    }
    if (arg->b.mTotalLen == 0) {
        u32 totalLen = 0;
        if (archive->mName <= ARCHIVE_NAME_SINGLE_CHAR_MAX) {
            totalLen = totalLen + 1;
        } else if (archive->mName <= ARCHIVE_NAME_DOUBLE_CHAR_MAX) {
            totalLen = totalLen + 2;
        } else {
            totalLen = totalLen + 3;
        }
        totalLen = totalLen + 2;
        if (fileIdOrByteCount != 0x10000) {
            totalLen = totalLen + entry.mNameLength;
        }
        parent = dirId;
        if (dirId != 0) {
            FSi_SeekDirDirect(&searchFile, dirId);
            do {
                FSi_SeekDirDirect(&searchFile, searchFile.mParentId);
                searchFile.mArg.e.mEntry = &entry;
                searchFile.mArg.e.mSkipString = TRUE;
                if (FSi_TranslateCommand(&searchFile, 3) == 0) {
                    do {
                        if (entry.mIsDirectory != 0 && entry.mUnk_00.h.mOwnId == parent) {
                            totalLen = totalLen + (entry.mNameLength + 1);
                            break;
                        }
                    } while (FSi_TranslateCommand(&searchFile, 3) == 0);
                }
                parent = searchFile.mProp.h.mOwnId;
            } while (parent != 0);
        }
        arg->b.mTotalLen = totalLen + 1;
        arg->b.mDirId = dirId;
    }
    buf = arg->b.mBuf;
    if (buf == NULL) {
        return 0;
    }
    len = arg->b.mTotalLen;
    if (arg->b.mBufLen < len) {
        return 1;
    }
    {
        u32 off = 0;
        u32 byteCount;
        if (archive->mName <= ARCHIVE_NAME_SINGLE_CHAR_MAX) {
            byteCount = 1;
        } else if (archive->mName <= ARCHIVE_NAME_DOUBLE_CHAR_MAX) {
            byteCount = 2;
        } else {
            byteCount = 3;
        }
        MI_CpuCopy8(&archive->mName, buf + off, byteCount);
        off += byteCount;
        MI_CpuCopy8(gArchivePathDelimiter, buf + off, 2);
    }
    FSi_SeekDirDirect(&searchFile, dirId);
    if (fileIdOrByteCount != 0x10000) {
        searchFile.mArg.e.mEntry = &entry;
        searchFile.mArg.e.mSkipString = FALSE;
        if (FSi_TranslateCommand(&searchFile, 3) == 0) {
            do {
                if (entry.mIsDirectory == 0 && entry.mUnk_00.d.mId.mFileId == fileIdOrByteCount) {
                    break;
                }
            } while (FSi_TranslateCommand(&searchFile, 3) == 0);
        }
        fileIdOrByteCount = entry.mNameLength + 1;
        MI_CpuCopy8(entry.mName, buf + len - fileIdOrByteCount, fileIdOrByteCount);
        len = len - fileIdOrByteCount;
    } else {
        (buf - 1)[len] = 0;
        len = len - 1;
    }
    if (dirId != 0) {
        do {
            FSi_SeekDirDirect(&searchFile, searchFile.mParentId);
            searchFile.mArg.e.mEntry = &entry;
            searchFile.mArg.e.mSkipString = FALSE;
            *(buf + len - 1) = 0x2f;
            len = len - 1;
            if (FSi_TranslateCommand(&searchFile, 3) == 0) {
                do {
                    if (entry.mIsDirectory != 0 && entry.mUnk_00.h.mOwnId == dirId) {
                        u32 nameLength = entry.mNameLength;
                        MI_CpuCopy8(entry.mName, buf + len - nameLength, nameLength);
                        len = len - nameLength;
                        break;
                    }
                } while (FSi_TranslateCommand(&searchFile, 3) == 0);
            }
            dirId = searchFile.mProp.h.mOwnId;
        } while (dirId != 0);
    }
    return 0;
}

s32 FSi_OpenFileFastCommand(FSFile *file) {
    FSArchive *archive;
    s32 index;
    struct FSArchiveFAT range;
    FSiSyncReadParam readParam;

    archive = file->mArc;
    index = file->mArg.d.mId.mFileId;
    if ((index << 3) >= archive->mFatSize) {
        return 1;
    }
    readParam.mArc = archive;
    readParam.mPos = archive->mFat + (index << 3);
    FSi_ReadTable(&readParam, &range, 8);
    file->mArg.w.mUnk_00 = range.mTop;
    file->mArg.w.mUnk_04 = range.mBottom;
    file->mArg.w.mUnk_08 = index;
    return FSi_TranslateCommand(file, 7);
}

s32 FSi_OpenFileDirectCommand(FSFile *file) {
    file->mProp.w.mUnk_04 = file->mArg.w.mUnk_00;
    file->mPosition = file->mArg.w.mUnk_00;
    file->mProp.w.mUnk_08 = file->mArg.w.mUnk_04;
    file->mProp.w.mUnk_00 = file->mArg.w.mUnk_08;
    return 0;
}

s32 FSi_CloseFileCommand(void) {
    return 0;
}
