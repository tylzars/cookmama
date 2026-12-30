#include "file_path_and_open_close_commands.h"
#include "loaded_archive_table_read.h"
#include "synchronous_archive_command.h"

FSResult FSi_ReadMemoryCore(FSArchive *archive, void *dst, u32 pos, u32 size) {
    MI_CpuCopy8((const void *) pos, dst, size);
    return ARCHIVE_COMMAND_RESULT_SUCCESS;
}
