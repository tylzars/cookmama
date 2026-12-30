#pragma once

#include "types.h"
#include "archive_register_load_and_async_end.h"
#include "archive_lookup_by_name.h"

u32 FS_OpenFileFast(FSFile *file, FSFileID fileID);
BOOL FS_OpenFileDirect(FSFile *file, FSArchive *archive, s32 imageTop, s32 imageBottom, s32 fileIndex);
u32 FS_ConvertPathToFileID(FSFileID *fileID, const char *path);
s32 FSi_ReadFileCore(FSFile *file, void *dst, s32 len, u32 async);
u32 FSi_FindPath(FSFile *dir, const u8 *path, FileCommandData *fileID, FileCommandData *dirPos);
void FS_InitFile(FSFile *file);
