#pragma once

#include "types.h"
#include "thread_scheduler.h"
#include "archive_lookup_by_name.h"

extern FSArchive *arc_list;
extern FileCommandData current_dir_pos;
void MI_CpuFill8(void *, u32, u32);

void FS_NotifyArchiveAsyncEnd(FSArchive *archive, s32 result);
void FS_SetArchiveProc(FSArchive *archive, FS_ARCHIVE_PROC_FUNC proc, s32 flags);
s32 FS_LoadArchiveTables(FSArchive *archive, s32 mem, u32 maxSize);
u32 FS_LoadArchive(FSArchive *archive, u8 *base, u32 fat, u32 fatSize, u32 fnt, u32 fntSize,
                   FS_ARCHIVE_READ_FUNC readFunc, FS_ARCHIVE_WRITE_FUNC writeFunc);
u32 FS_RegisterArchiveName(FSArchive *archive, const char *name, s32 nameLen);
