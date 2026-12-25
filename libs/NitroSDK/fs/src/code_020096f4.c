#include "code_020096f4.h"
#include "code_020084c8.h"
#include "code_02008ea4.h"

FSResult FSi_ReadMemCallback(FSArchive *archive, void *dst, u32 pos, u32 size) {
    MI_CpuCopy8((void *) (archive->mBase + pos), dst, size);
    return 0;
}

FSResult FSi_WriteMemCallback(FSArchive *archive, const void *src, u32 pos, u32 size) {
    MI_CpuCopy8(src, (void *) (archive->mBase + pos), size);
    return 0;
}
