#include "multiboot_parent_cache_reload.h"
#include "terminate_by_endless_halt.h"
#include "file_command_translation.h"
#include "archive_register_load_and_async_end.h"
#include "archive_lookup_by_name.h"
#include "file_read_and_seek.h"
#include "file_open_and_close.h"
#include "file_lookup_open_and_read_request.h"
#include "multiboot_communication.h"

void MBi_ReloadCache(DataRangeLoadJob *job) {
    MBiCacheList *table;
    MBiCacheInfo *range;
    s32 offset;
    FSFile file;

    table = job->mDataRangeTable;
    range = job->mDataRange;
    FS_InitFile(&file);
    offset = range->mSrc;
    if (FS_OpenFileDirect(&file, FS_FindArchive((char *) table->mArcName, table->mArcNameLen), offset,
                          offset + range->mLen, -1) != 0) {
        if (range->mLen == FS_ReadFile(&file, range->mPtr, range->mLen)) {
            range->mState = MULTIBOOT_CACHE_LOADED;
        }
        FS_CloseFile(&file);
    }
    if (range->mState == MULTIBOOT_CACHE_LOADED) {
        return;
    }
    OS_Terminate();
}
