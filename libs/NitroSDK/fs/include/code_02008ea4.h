#pragma once

#include "types.h"
#include "code_02004850.h"
#include "code_020091a8.h"

extern FSArchive *arc_list;
extern FileCommandData data_020c4b2c;
void MI_CpuFill8(void *, u32, u32);

void func_02008ea4(FSArchive *a0, s32 a1);
void func_02008f24(FSArchive *a0, FS_ARCHIVE_PROC_FUNC a1, s32 a2);
s32 func_02008f44(FSArchive *a0, s32 a1, u32 a2);
u32 func_02009070(FSArchive *a0, u8 *a1, u32 a2, u32 a3, u32 a4, u32 a5, FS_ARCHIVE_READ_FUNC a6,
                  FS_ARCHIVE_WRITE_FUNC a7);
u32 func_020090e8(FSArchive *a0, const char *a1, s32 a2);
