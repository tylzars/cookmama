#include "code_02008934.h"
#include "code_02004b18.h"
#include "code_020082e8.h"
#include "code_020084c8.h"
#include "code_02008e40.h"
#include "code_020091a8.h"

void func_02008d9c(struct Unk02008d9c *a0, void *a1, s32 a2) {
    FSArchive *v1;
    s32 v2;
    s32 v3;
    OSThreadQueue *v4;

    v1 = a0->mUnk_00;
    v1->mFlag = v1->mFlag | 0x200;
    v2 = v1->mTable(v1, a1, a0->mUnk_04, a2);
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
    a0->mUnk_04 = a0->mUnk_04 + a2;
}

void func_02008d68(FSFile *a0, s32 a1) {
    a0->mStat = a0->mStat | 4;
    a0->mArg.h.mArc = a0->mArc;
    a0->mArg.h.mPos = 0;
    a0->mArg.h.mIndex = 0;
    a0->mArg.h.mOwnId = a1;
    func_020082e8(a0, 2);
}

void func_02008d30(FSFile *a0) {
    s32 v1;
    s32 v2;
    FSArchive *v3;
    void *v4;

    v1 = a0->mPosition;
    v2 = a0->mArg.p.mUnk_08;
    v3 = a0->mArc;
    v4 = a0->mArg.p.mUnk_00;
    a0->mPosition = v1 + v2;
    v3->mRead(v3, v4, v1, v2);
}

void func_02008cf8(FSFile *a0) {
    s32 v1;
    s32 v2;
    FSArchive *v3;
    void *v4;

    v1 = a0->mPosition;
    v2 = a0->mArg.p.mUnk_08;
    v3 = a0->mArc;
    v4 = a0->mArg.p.mUnk_00;
    a0->mPosition = v1 + v2;
    v3->mWrite(v3, v4, v1, v2);
}

s32 func_02008c60(FSFile *a0) {
    FSArchive *v1;
    FileCommandData *v2;
    struct Unk02008c60Z b0;
    struct Unk02008d9c b8;

    v1 = a0->mArc;
    v2 = &a0->mArg;
    b8.mUnk_00 = v1;
    b8.mUnk_04 = v1->mFnt + (v2->h.mOwnId << 3);
    func_02008d9c(&b8, &b0, 8);
    a0->mProp = *v2;
    if (v2->h.mIndex == 0 && v2->h.mPos == 0) {
        a0->mProp.h.mIndex = b0.mUnk_04;
        a0->mProp.h.mPos = v1->mFnt + b0.mUnk_00;
    }
    a0->mParentId = b0.mUnk_06 & 0xfff;
    return 0;
}

s32 func_02008b50(FSFile *a0) {
    struct FSDirEntry *v1;
    s32 v2;
    s32 v3;
    u8 b0;
    u16 b2;
    struct Unk02008d9c b4;

    v1 = a0->mArg.e.mEntry;
    b4.mUnk_00 = a0->mArc;
    b4.mUnk_04 = a0->mProp.h.mPos;
    func_02008d9c(&b4, &b0, 1);
    v2 = b0;
    v1->mUnk_10 = v2 & 0x7f;
    v1->mUnk_0c = (v2 >> 7) & 1;
    v3 = v1->mUnk_10;
    if (v3 == 0) {
        return 1;
    }
    if (a0->mArg.e.mSkipString != 0) {
        b4.mUnk_04 = b4.mUnk_04 + v3;
    } else {
        func_02008d9c(&b4, v1->mUnk_14, v3);
        v1->mUnk_14[v1->mUnk_10] = 0;
    }
    if (v1->mUnk_0c != 0) {
        func_02008d9c(&b4, &b2, 2);
        v1->mUnk_00.h.mArc = a0->mArc;
        v1->mUnk_00.h.mOwnId = b2 & 0xfff;
        v1->mUnk_00.h.mIndex = 0;
        v1->mUnk_00.h.mPos = 0;
    } else {
        v1->mUnk_00.d.mId.mArc = a0->mArc;
        v1->mUnk_00.d.mId.mFileId = a0->mProp.h.mIndex;
        a0->mProp.h.mIndex = a0->mProp.h.mIndex + 1;
    }
    a0->mProp.h.mPos = b4.mUnk_04;
    return 0;
}

static inline BOOL func_02008934_inline(u32 c) {
    BOOL v1 = FALSE;

    if (c != 0 && c != '/' && c != '\\') {
        v1 = TRUE;
    }
    return v1;
}

s32 func_02008934(FSFile *v1) {
    struct FSDirEntry v2;
    const u8 *v3;
    u32 v4;
    u32 c;
    s32 v5;

    v3 = v1->mPath;
    v4 = v1->mFindDirectory;
    func_020082e8(v1, 2);
    while (*v3 != 0) {
        for (v5 = 0; func_02008934_inline(c = v3[v5]); v5++) {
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
                if (v1->mProp.h.mOwnId != 0) {
                    func_02008d68(v1, v1->mParentId);
                }
                v3 = v3 + 2;
                goto next;
            }
        }
        if (v5 > 0x7f) {
            return 1;
        }
        v1->mArg.e.mEntry = &v2;
        v1->mArg.e.mSkipString = 0;
        do {
            if (func_020082e8(v1, 3) != 0) {
                return 1;
            }
        } while (c != v2.mUnk_0c || v5 != v2.mUnk_10 || FSi_StrNICmp(v3, v2.mUnk_14, v5) != 0);
        if (c != 0) {
            v1->mArg = v2.mUnk_00;
            v3 = v3 + v5;
            func_020082e8(v1, 2);
        } else {
            if (v4 != 0) {
                return 1;
            }
            v1->mResult->d.mId = v2.mUnk_00.d.mId;
            return 0;
        }
    next:
        v3 += *v3 != 0;
    }

    if (v4 == 0) {
        return 1;
    }
    *v1->mResult = v1->mProp;
    return 0;
}
