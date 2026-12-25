#pragma once

#include "types.h"
#include "code_02008ea4.h"
#include "code_020091a8.h"

u32 FS_OpenFileFast(FSFile *file, FSFileID fileID);
s32 FS_OpenFileDirect(FSFile *file, FSArchive *archive, s32 imageTop, s32 imageBottom, s32 fileIndex);
u32 FS_ConvertPathToFileID(FSFileID *fileID, const char *path);
s32 FSi_ReadFileCore(FSFile *a0, void *a1, s32 a2, u32 a3);
u32 FSi_FindPath(FSFile *a0, const u8 *a1, FileCommandData *a2, FileCommandData *a3);
void FS_InitFile(FSFile *file);
