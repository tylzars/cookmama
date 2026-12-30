#include "multiboot_icon_info_read.h"
#include "file_command_translation.h"
#include "archive_lookup_by_name.h"
#include "file_read_and_seek.h"
#include "file_open_and_close.h"
#include "file_lookup_open_and_read_request.h"

u32 MBi_ReadIconInfo(const u8 *path, void *buffer, BOOL isLarge) {
    s32 expectedSize;
    s32 destination;
    struct IconFileView file;

    expectedSize = isLarge != 0 ? 0x200 : 0x20;
    destination = ((s32) buffer);
    if (isLarge != 0) {
        destination += 0x20;
    }
    if (((char *) path) == NULL) {
        return FALSE;
    }
    FS_InitFile((FSFile *) (&file));
    if (FS_OpenFile((FSFile *) (&file), ((char *) path)) == 0) {
        return FALSE;
    }
    if (expectedSize != file.mEndPos - file.mStartPos) {
        FS_CloseFile((FSFile *) (&file));
        return FALSE;
    }
    FS_ReadFile(&file, (void *) destination, expectedSize);
    FS_CloseFile((FSFile *) (&file));
    return TRUE;
}
