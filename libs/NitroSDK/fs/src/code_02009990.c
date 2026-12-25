#include "code_02009990.h"
#include "code_02004850.h"
#include "code_020082e8.h"
#include "code_02008ea4.h"
#include "code_020091a8.h"
#include "code_020091f8.h"
#include "code_020097ac.h"
#include "code_020098f8.h"
#include "file_open_read_and_seek.h"

void func_02009c90(FSFile *a0) {
    a0->mLink.mPrev = 0;
    a0->mLink.mNext = a0->mLink.mPrev;
    a0->mQueue.mTail = 0;
    a0->mQueue.mHead = a0->mQueue.mTail;
    a0->mArc = 0;
    a0->mCommand = 0xe;
    a0->mStat = 0;
}

u32 func_02009b30(FSFile *v1, const u8 *v2, FileCommandData *v3, FileCommandData *v4) {
    FileCommandData v5;
    FSArchive *v6;
    s32 i;
    u32 c;

    if (*v2 == '/' || *v2 == '\\') {
        v5.h.mArc = data_020c4b2c.h.mArc;
        v5.h.mOwnId = 0;
        v5.h.mPos = 0;
        v5.h.mIndex = 0;
        v2++;
    } else {
        v5 = data_020c4b2c;
        for (i = 0; i <= 3; i++) {
            c = v2[i];
            if (c == 0 || c == '/' || c == '\\') {
                break;
            }
            if (c == ':') {
                v6 = FS_FindArchive((const char *) v2, i);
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
                v2 += i + 1;
                c = *v2;
                if (c == '/' || c == '\\') {
                    v2++;
                }
                break;
            }
        }
    }
    v1->mArc = v5.h.mArc;
    v1->mPath = v2;
    v1->mArg = v5;
    if (v4 != 0) {
        v1->mFindDirectory = 1;
        v1->mResult = v4;
    } else {
        v1->mFindDirectory = 0;
        v1->mResult = v3;
    }
    return func_02009230(v1, 4);
}

s32 func_02009aa8(FSFile *v1, void *v2, s32 v3, u32 v4) {
    s32 v5;
    s32 v6;

    v5 = v1->mPosition;
    v6 = v3;
    if (v3 > v1->mProp.p.mUnk_08 - v5) {
        v3 = v1->mProp.p.mUnk_08 - v5;
    }
    if (v3 < 0) {
        v3 = 0;
    }
    v1->mArg.p.mUnk_00 = v2;
    v1->mArg.p.mUnk_04 = v6;
    v1->mArg.p.mUnk_08 = v3;
    if (v4 == 0) {
        v1->mStat |= FILE_STATUS_BIT_SYNC;
    }
    func_02009230(v1, 0);
    if (v4 == 0) {
        if (FS_WaitAsync(v1) != 0) {
            v3 = v1->mPosition - v5;
        } else {
            v3 = -1;
        }
    }
    return v3;
}

u32 func_02009a64(FSFileID *a0, const char *a1) {
    FSFile b0;

    func_02009c90(&b0);
    return func_02009b30(&b0, (const u8 *) a1, (FileCommandData *) a0, 0) != 0;
}

s32 func_02009a0c(FSFile *a0, FSArchive *a1, s32 a2, s32 a3, s32 a4) {
    a0->mArc = a1;
    a0->mArg.w.mUnk_08 = a4;
    a0->mArg.w.mUnk_00 = a2;
    a0->mArg.w.mUnk_04 = a3;
    if (func_02009230(a0, 7) == 0) {
        return 0;
    }
    a0->mStat = a0->mStat | 0x10;
    a0->mStat = a0->mStat & ~0x20;
    return 1;
}

u32 func_02009990(FSFile *a0, FSFileID a1) {
    if (a1.mArc == 0) {
        return 0;
    }
    a0->mArc = a1.mArc;
    a0->mArg.d.mId = a1;
    if (func_02009230(a0, 6) == 0) {
        return 0;
    }
    a0->mStat |= 0x10;
    a0->mStat &= ~0x20;
    return 1;
}
