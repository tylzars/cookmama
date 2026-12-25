#include "code_020123bc.h"
#include "code_020082e8.h"
#include "code_020091a8.h"
#include "code_020097ac.h"
#include "code_020098f8.h"
#include "code_02009990.h"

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
