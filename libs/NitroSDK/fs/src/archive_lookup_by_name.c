#include "archive_lookup_by_name.h"

u32 OS_DisableInterrupts(void);
u32 FSi_GetPackedName(const u8 *name, s32 nameLen);
u32 OS_RestoreInterrupts(u32 enabled);
extern FSArchive *arc_list;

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
