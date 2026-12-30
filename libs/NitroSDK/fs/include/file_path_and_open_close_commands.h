#pragma once

#include "types.h"
#include "archive_lookup_by_name.h"

struct FSArchiveFAT;

struct FSArchiveFAT {
    /* 0 */ u32 mTop;
    /* 4 */ u32 mBottom;
};

extern u8 gArchivePathDelimiter[];
void MI_CpuCopy8(const void *, void *, u32);

s32 FSi_CloseFileCommand(void);
s32 FSi_OpenFileDirectCommand(FSFile *file);
s32 FSi_OpenFileFastCommand(FSFile *file);
s32 FSi_GetPathCommand(FSFile *file);
