#include "code_0200d794.h"
#include "code_02004850.h"
#include "code_020084c8.h"
#include "code_0200c768.h"
#include "code_0200ca98.h"

s32 CARDi_ReadFromCache(struct Unk0200d794Z *romStat) {
    CARDiCommon *const v1 = &gAccessState;
    u32 v2;
    u32 v3;
    u32 v4;
    u32 v5;

    v2 = v1->mSrc & ~0x1ff;
    if (v2 == romStat->mCachePage) {
        v3 = gAccessState.mSrc - v2;
        v4 = v1->mLen;
        v5 = 0x200 - v3;
        if (v5 > v4) {
            v5 = v4;
        }
        MI_CpuCopy8((u8 *) romStat->mCacheBuf + v3, v1->mDst, v5);
        v1->mSrc += v5;
        v1->mDst += v5;
        v1->mLen -= v5;
    }
    return v1->mLen != 0;
}
