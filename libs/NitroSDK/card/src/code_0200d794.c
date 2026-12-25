#include "code_0200d794.h"
#include "code_02004850.h"
#include "code_020084c8.h"
#include "code_0200c768.h"
#include "code_0200ca98.h"

s32 CARDi_ReadFromCache(struct CARDRomStat *romStat) {
    CARDiCommon *const common = &gAccessState;
    u32 curPage;
    u32 offset;
    u32 remaining;
    u32 len;

    curPage = common->mSrc & ~0x1ff;
    if (curPage == romStat->mCachePage) {
        offset = gAccessState.mSrc - curPage;
        remaining = common->mLen;
        len = 0x200 - offset;
        if (len > remaining) {
            len = remaining;
        }
        MI_CpuCopy8((u8 *) romStat->mCacheBuf + offset, common->mDst, len);
        common->mSrc += len;
        common->mDst += len;
        common->mLen -= len;
    }
    return common->mLen != 0;
}
