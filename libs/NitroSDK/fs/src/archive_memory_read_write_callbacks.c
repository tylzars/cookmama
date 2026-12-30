#include "archive_memory_read_write_callbacks.h"
#include "file_path_and_open_close_commands.h"
#include "archive_register_load_and_async_end.h"

FSResult FSi_ReadMemCallback(FSArchive *archive, void *dst, u32 pos, u32 size) {
    MI_CpuCopy8((void *) (archive->mBase + pos), dst, size);
    return 0;
}

FSResult FSi_WriteMemCallback(FSArchive *archive, const void *src, u32 pos, u32 size) {
    MI_CpuCopy8(src, (void *) (archive->mBase + pos), size);
    return 0;
}
