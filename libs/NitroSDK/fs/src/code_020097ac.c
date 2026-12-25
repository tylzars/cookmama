#include "code_020097ac.h"
#include "code_02008ea4.h"
#include "code_02009990.h"

s32 FS_ReadFile(void *file, void *dst, s32 len) {
    return FSi_ReadFileCore(file, dst, len, FALSE);
}

BOOL FS_SeekFile(FSFile *file, s32 offset, s32 origin) {
    switch (origin) {
        case 0:
            offset += file->mProp.p.mUnk_04;
            break;
        case 1:
            offset += file->mPosition;
            break;
        case 2:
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
