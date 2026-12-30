#include "dummy_rom_write_callback.h"
#include "archive_lookup_by_name.h"

s32 FSi_WriteDummyCallback(FSArchive *archive, const void *src, u32 dst, u32 len) {
    return 1;
}
