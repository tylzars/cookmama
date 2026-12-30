#include "file_read_and_seek.h"
#include "archive_register_load_and_async_end.h"
#include "file_lookup_open_and_read_request.h"

s32 FS_ReadFile(void *file, void *dst, s32 len) {
    return FSi_ReadFileCore(file, dst, len, FALSE);
}

BOOL FS_SeekFile(FSFile *file, s32 offset, s32 origin) {
    switch (origin) {
        case FILE_SEEK_START:
            offset += file->mProp.p.mUnk_04;
            break;
        case FILE_SEEK_CURRENT:
            offset += file->mPosition;
            break;
        case FILE_SEEK_END:
            offset += file->mProp.p.mUnk_08;
            break;
        default:
            return FALSE;
    }
    if (offset < file->mProp.p.mUnk_04) {
        offset = file->mProp.p.mUnk_04;
    }
    if (offset > file->mProp.p.mUnk_08) {
        offset = file->mProp.p.mUnk_08;
    }
    file->mPosition = offset;
    return TRUE;
}
