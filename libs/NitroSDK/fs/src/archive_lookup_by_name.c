#include "thread_scheduler.h"
#include "archive_register_load_and_async_end.h"
#include "archive_lookup_by_name.h"
#include "packed_archive_name.h"

FSArchive *FS_FindArchive(const char *name, s32 nameLen) {
    OSIntrMode enabled;
    u32 packedName;
    FSArchive *arc;

    packedName = FSi_GetPackedName((const u8 *) name, nameLen);
    enabled = OS_DisableInterrupts();
    arc = arc_list;
    while (arc != 0 && arc->mName != packedName) {
        arc = arc->mNext;
    }
    OS_RestoreInterrupts(enabled);
    return arc;
}
