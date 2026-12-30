#include "card_rom_read_from_cache.h"
#include "thread_scheduler.h"
#include "file_path_and_open_close_commands.h"
#include "card_enable_and_async_wait.h"
#include "card_init_rom_read_and_backup_commands.h"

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
