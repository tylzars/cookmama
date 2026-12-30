#include "dummy_rom_read_callback.h"
#include "archive_lookup_by_name.h"

s32 FSi_ReadDummyCallback(FSArchive *archive, void *dst, u32 src, u32 len) {
    return 1;
}
