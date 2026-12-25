#include "code_02008934.h"
#include "code_02004b18.h"
#include "code_020082e8.h"
#include "code_020084c8.h"
#include "code_02008e40.h"
#include "code_020091a8.h"

void FSi_ReadTable(struct Unk02008d9c *param, void *dst, s32 len) {
    FSArchive *v1;
    s32 v2;
    s32 v3;
    OSThreadQueue *v4;

    v1 = param->mArc;
    v1->mFlag = v1->mFlag | 0x200;
    v2 = v1->mTable(v1, dst, param->mPos, len);
    switch (v2) {
        case 0:
        case 1:
            v1->mFlag = v1->mFlag & ~0x200;
            break;
        case 6:
            v3 = OS_DisableInterrupts();
            if ((v1->mFlag & 0x200) != 0) {
                v4 = &v1->mSyncQ;
                do {
                    OS_SleepThread(v4);
                } while ((v1->mFlag & 0x200) != 0);
            }
            OS_RestoreInterrupts(v3);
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
    s32 v1;
    s32 v2;
    FSArchive *v3;
    void *v4;

    v1 = file->mPosition;
    v2 = file->mArg.p.mUnk_08;
    v3 = file->mArc;
    v4 = file->mArg.p.mUnk_00;
    file->mPosition = v1 + v2;
    v3->mRead(v3, v4, v1, v2);
}

void FSi_WriteFileCommand(FSFile *file) {
    s32 v1;
    s32 v2;
    FSArchive *v3;
    void *v4;

    v1 = file->mPosition;
    v2 = file->mArg.p.mUnk_08;
    v3 = file->mArc;
    v4 = file->mArg.p.mUnk_00;
    file->mPosition = v1 + v2;
    v3->mWrite(v3, v4, v1, v2);
}

s32 FSi_SeekDirCommand(FSFile *dir) {
    FSArchive *v1;
    FileCommandData *v2;
    struct Unk02008c60Z b0;
    struct Unk02008d9c b8;

    v1 = dir->mArc;
    v2 = &dir->mArg;
    b8.mArc = v1;
    b8.mPos = v1->mFnt + (v2->h.mOwnId << 3);
    FSi_ReadTable(&b8, &b0, 8);
    dir->mProp = *v2;
    if (v2->h.mIndex == 0 && v2->h.mPos == 0) {
        dir->mProp.h.mIndex = b0.mIndex;
        dir->mProp.h.mPos = v1->mFnt + b0.mStart;
    }
    dir->mParentId = b0.mParent & 0xfff;
    return 0;
}

s32 FSi_ReadDirCommand(FSFile *dir) {
    struct FSDirEntry *v1;
    s32 v2;
    s32 v3;
    u8 b0;
    u16 b2;
    struct Unk02008d9c b4;

    v1 = dir->mArg.e.mEntry;
    b4.mArc = dir->mArc;
    b4.mPos = dir->mProp.h.mPos;
    FSi_ReadTable(&b4, &b0, 1);
    v2 = b0;
    v1->mUnk_10 = v2 & 0x7f;
    v1->mUnk_0c = (v2 >> 7) & 1;
    v3 = v1->mUnk_10;
    if (v3 == 0) {
        return 1;
    }
    if (dir->mArg.e.mSkipString != 0) {
        b4.mPos = b4.mPos + v3;
    } else {
        FSi_ReadTable(&b4, v1->mUnk_14, v3);
        v1->mUnk_14[v1->mUnk_10] = 0;
    }
    if (v1->mUnk_0c != 0) {
        FSi_ReadTable(&b4, &b2, 2);
        v1->mUnk_00.h.mArc = dir->mArc;
        v1->mUnk_00.h.mOwnId = b2 & 0xfff;
        v1->mUnk_00.h.mIndex = 0;
        v1->mUnk_00.h.mPos = 0;
    } else {
        v1->mUnk_00.d.mId.mArc = dir->mArc;
        v1->mUnk_00.d.mId.mFileId = dir->mProp.h.mIndex;
        dir->mProp.h.mIndex = dir->mProp.h.mIndex + 1;
    }
    dir->mProp.h.mPos = b4.mPos;
    return 0;
}

static inline BOOL IsPathNameChar(u32 c) {
    BOOL v1 = FALSE;

    if (c != 0 && c != '/' && c != '\\') {
        v1 = TRUE;
    }
    return v1;
}

s32 FSi_FindPathCommand(FSFile *dir) {
    struct FSDirEntry v2;
    const u8 *v3;
    u32 v4;
    u32 c;
    s32 v5;

    v3 = dir->mPath;
    v4 = dir->mFindDirectory;
    FSi_TranslateCommand(dir, 2);
    while (*v3 != 0) {
        for (v5 = 0; IsPathNameChar(c = v3[v5]); v5++) {
        }

        if (c != 0 || v4 != 0) {
            c = 1;
        }
        if (v5 == 0) {
            return 1;
        }
        if (*v3 == '.') {
            if (v5 == 1) {
                v3 = v3 + 1;
                goto next;
            }
            if (v5 == 2 & v3[1] == '.') {
                if (dir->mProp.h.mOwnId != 0) {
                    FSi_SeekDirDirect(dir, dir->mParentId);
                }
                v3 = v3 + 2;
                goto next;
            }
        }
        if (v5 > 0x7f) {
            return 1;
        }
        dir->mArg.e.mEntry = &v2;
        dir->mArg.e.mSkipString = 0;
        do {
            if (FSi_TranslateCommand(dir, 3) != 0) {
                return 1;
            }
        } while (c != v2.mUnk_0c || v5 != v2.mUnk_10 || FSi_StrNICmp(v3, v2.mUnk_14, v5) != 0);
        if (c != 0) {
            dir->mArg = v2.mUnk_00;
            v3 = v3 + v5;
            FSi_TranslateCommand(dir, 2);
        } else {
            if (v4 != 0) {
                return 1;
            }
            dir->mResult->d.mId = v2.mUnk_00.d.mId;
            return 0;
        }
    next:
        v3 += *v3 != 0;
    }

    if (v4 == 0) {
        return 1;
    }
    *dir->mResult = dir->mProp;
    return 0;
}
