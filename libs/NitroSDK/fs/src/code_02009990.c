#include "code_02009990.h"
#include "code_02004850.h"
#include "code_020082e8.h"
#include "code_02008ea4.h"
#include "code_020091a8.h"
#include "code_020091f8.h"
#include "code_020097ac.h"
#include "code_020098f8.h"
#include "file_open_read_and_seek.h"

void FS_InitFile(FSFile *file) {
    file->mLink.mPrev = 0;
    file->mLink.mNext = file->mLink.mPrev;
    file->mQueue.mTail = 0;
    file->mQueue.mHead = file->mQueue.mTail;
    file->mArc = 0;
    file->mCommand = 0xe;
    file->mStat = 0;
}

u32 FSi_FindPath(FSFile *dir, const u8 *path, FileCommandData *fileID, FileCommandData *dirPos) {
    FileCommandData v5;
    FSArchive *v6;
    s32 i;
    u32 c;

    if (*path == '/' || *path == '\\') {
        v5.h.mArc = data_020c4b2c.h.mArc;
        v5.h.mOwnId = 0;
        v5.h.mPos = 0;
        v5.h.mIndex = 0;
        path++;
    } else {
        v5 = data_020c4b2c;
        for (i = 0; i <= 3; i++) {
            c = path[i];
            if (c == 0 || c == '/' || c == '\\') {
                break;
            }
            if (c == ':') {
                v6 = FS_FindArchive((const char *) path, i);
                if (v6 == 0) {
                    return 0;
                }
                if (((v6->mFlag & 2) ? 1 : 0) == 0) {
                    return 0;
                }
                v5.h.mArc = v6;
                v5.h.mPos = 0;
                v5.h.mIndex = 0;
                v5.h.mOwnId = 0;
                path += i + 1;
                c = *path;
                if (c == '/' || c == '\\') {
                    path++;
                }
                break;
            }
        }
    }
    dir->mArc = v5.h.mArc;
    dir->mPath = path;
    dir->mArg = v5;
    if (dirPos != 0) {
        dir->mFindDirectory = 1;
        dir->mResult = dirPos;
    } else {
        dir->mFindDirectory = 0;
        dir->mResult = fileID;
    }
    return FSi_SendCommand(dir, 4);
}

s32 FSi_ReadFileCore(FSFile *file, void *dst, s32 len, u32 async) {
    s32 v5;
    s32 v6;

    v5 = file->mPosition;
    v6 = len;
    if (len > file->mProp.p.mUnk_08 - v5) {
        len = file->mProp.p.mUnk_08 - v5;
    }
    if (len < 0) {
        len = 0;
    }
    file->mArg.p.mUnk_00 = dst;
    file->mArg.p.mUnk_04 = v6;
    file->mArg.p.mUnk_08 = len;
    if (async == 0) {
        file->mStat |= FILE_STATUS_BIT_SYNC;
    }
    FSi_SendCommand(file, 0);
    if (async == 0) {
        if (FS_WaitAsync(file) != 0) {
            len = file->mPosition - v5;
        } else {
            len = -1;
        }
    }
    return len;
}

u32 FS_ConvertPathToFileID(FSFileID *fileID, const char *path) {
    FSFile b0;

    FS_InitFile(&b0);
    return FSi_FindPath(&b0, (const u8 *) path, (FileCommandData *) fileID, 0) != 0;
}

s32 FS_OpenFileDirect(FSFile *file, FSArchive *archive, s32 imageTop, s32 imageBottom, s32 fileIndex) {
    file->mArc = archive;
    file->mArg.w.mUnk_08 = fileIndex;
    file->mArg.w.mUnk_00 = imageTop;
    file->mArg.w.mUnk_04 = imageBottom;
    if (FSi_SendCommand(file, 7) == 0) {
        return 0;
    }
    file->mStat = file->mStat | 0x10;
    file->mStat = file->mStat & ~0x20;
    return 1;
}

u32 FS_OpenFileFast(FSFile *file, FSFileID fileID) {
    if (fileID.mArc == 0) {
        return 0;
    }
    file->mArc = fileID.mArc;
    file->mArg.d.mId = fileID;
    if (FSi_SendCommand(file, 6) == 0) {
        return 0;
    }
    file->mStat |= 0x10;
    file->mStat &= ~0x20;
    return 1;
}
