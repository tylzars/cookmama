#include "code_020084c8.h"
#include "code_020082e8.h"
#include "code_02008934.h"
#include "code_020091a8.h"
#include "code_02009990.h"

u8 data_02084e9c[4] = ":/";

s32 FSi_GetPathCommand(FSFile *file) {
    FSArchive *v1;
    struct FSDirEntry e;
    FSFile f;
    u32 b;
    u8 *p;
    u32 g;
    u32 h;
    u32 c;
    u32 i;
    FileCommandData *q;
    u32 j;
    u32 v2;

    v1 = file->mArc;
    q = &file->mArg;
    FS_InitFile(&f);
    f.mArc = file->mArc;
    v2 = (file->mStat & 0x20) != 0;
    if (v2 != 0) {
        b = file->mProp.h.mOwnId;
        c = 0x10000;
    } else if (c = file->mProp.w.mUnk_00, q->b.mTotalLen != 0) {
        b = q->b.mDirId;
    } else {
        g = 0;
        h = 0;
        b = 0x10000;
        do {
            FSi_SeekDirDirect(&f, g);
            if (g == 0) {
                h = f.mParentId;
            }
            f.mArg.e.mEntry = &e;
            f.mArg.e.mSkipString = 1;
            if (FSi_TranslateCommand(&f, 3) == 0) {
                do {
                    if (e.mUnk_0c == 0 && e.mUnk_00.d.mId.mFileId == c) {
                        b = f.mProp.h.mOwnId;
                        break;
                    }
                } while (FSi_TranslateCommand(&f, 3) == 0);
            }
            if (b != 0x10000) {
                break;
            }
            g++;
        } while (g < h);
    }
    if (b == 0x10000) {
        q->b.mTotalLen = 0;
        return 1;
    }
    if (q->b.mTotalLen == 0) {
        u32 n = 0;
        if (v1->mName <= 0xff) {
            n = n + 1;
        } else if (v1->mName <= 0xff00) {
            n = n + 2;
        } else {
            n = n + 3;
        }
        n = n + 2;
        if (c != 0x10000) {
            n = n + e.mUnk_10;
        }
        j = b;
        if (b != 0) {
            FSi_SeekDirDirect(&f, b);
            do {
                FSi_SeekDirDirect(&f, f.mParentId);
                f.mArg.e.mEntry = &e;
                f.mArg.e.mSkipString = 1;
                if (FSi_TranslateCommand(&f, 3) == 0) {
                    do {
                        if (e.mUnk_0c != 0 && e.mUnk_00.h.mOwnId == j) {
                            n = n + (e.mUnk_10 + 1);
                            break;
                        }
                    } while (FSi_TranslateCommand(&f, 3) == 0);
                }
                j = f.mProp.h.mOwnId;
            } while (j != 0);
        }
        q->b.mTotalLen = n + 1;
        q->b.mDirId = b;
    }
    p = q->b.mBuf;
    if (p == 0) {
        return 0;
    }
    i = q->b.mTotalLen;
    if (q->b.mBufLen < i) {
        return 1;
    }
    {
        u32 n = 0;
        u32 m;
        if (v1->mName <= 0xff) {
            m = 1;
        } else if (v1->mName <= 0xff00) {
            m = 2;
        } else {
            m = 3;
        }
        MI_CpuCopy8(&v1->mName, p + n, m);
        n += m;
        MI_CpuCopy8(data_02084e9c, p + n, 2);
    }
    FSi_SeekDirDirect(&f, b);
    if (c != 0x10000) {
        f.mArg.e.mEntry = &e;
        f.mArg.e.mSkipString = 0;
        if (FSi_TranslateCommand(&f, 3) == 0) {
            do {
                if (e.mUnk_0c == 0 && e.mUnk_00.d.mId.mFileId == c) {
                    break;
                }
            } while (FSi_TranslateCommand(&f, 3) == 0);
        }
        c = e.mUnk_10 + 1;
        MI_CpuCopy8(e.mUnk_14, p + i - c, c);
        i = i - c;
    } else {
        (p - 1)[i] = 0;
        i = i - 1;
    }
    if (b != 0) {
        do {
            FSi_SeekDirDirect(&f, f.mParentId);
            f.mArg.e.mEntry = &e;
            f.mArg.e.mSkipString = 0;
            *(p + i - 1) = 0x2f;
            i = i - 1;
            if (FSi_TranslateCommand(&f, 3) == 0) {
                do {
                    if (e.mUnk_0c != 0 && e.mUnk_00.h.mOwnId == b) {
                        u32 k = e.mUnk_10;
                        MI_CpuCopy8(e.mUnk_14, p + i - k, k);
                        i = i - k;
                        break;
                    }
                } while (FSi_TranslateCommand(&f, 3) == 0);
            }
            b = f.mProp.h.mOwnId;
        } while (b != 0);
    }
    return 0;
}

s32 FSi_OpenFileFastCommand(FSFile *file) {
    FSArchive *v1;
    s32 v2;
    struct Unk020084f8Z b0;
    struct Unk020084f8Y b8;

    v1 = file->mArc;
    v2 = file->mArg.d.mId.mFileId;
    if ((v2 << 3) >= v1->mFatSize) {
        return 1;
    }
    b8.mArc = v1;
    b8.mPos = v1->mFat + (v2 << 3);
    FSi_ReadTable((struct Unk02008d9c *) (&b8), &b0, 8);
    file->mArg.w.mUnk_00 = b0.mTop;
    file->mArg.w.mUnk_04 = b0.mBottom;
    file->mArg.w.mUnk_08 = v2;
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
