#include "code_0200fe88.h"
#include "code_02006440.h"
#include "code_020082e8.h"
#include "code_02008ea4.h"
#include "code_020091a8.h"
#include "code_020097ac.h"
#include "code_020098f8.h"
#include "code_02009990.h"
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
            range->mState = 2;
        }
        FS_CloseFile(&file);
    }
    if (range->mState == 2) {
        return;
    }
    OS_Terminate();
}
