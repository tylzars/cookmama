#include "code_020096d0.h"
#include "code_020093ec.h"

void MI_CpuCopy8(const void *srcp, void *dstp, u32 c);

FSResult FSi_ReadMemoryCore(FSArchive *archive, void *dst, u32 pos, u32 size) {
    MI_CpuCopy8((const void *) pos, dst, size);
    return ARCHIVE_COMMAND_RESULT_SUCCESS;
}
