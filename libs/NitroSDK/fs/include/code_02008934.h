#pragma once

#include "types.h"
#include "code_020091a8.h"

struct Unk02008c60Z;

typedef struct FSiSyncReadParam {
    /* 0 */ FSArchive *mArc;
    /* 4 */ s32 mPos;
} FSiSyncReadParam;

struct Unk02008c60Z {
    /* 0 */ s32 mStart;
    /* 4 */ u16 mIndex;
    /* 6 */ u16 mParent;
};

s32 FSi_FindPathCommand(FSFile *a0);
s32 FSi_ReadDirCommand(FSFile *dir);
s32 FSi_SeekDirCommand(FSFile *dir);
void FSi_WriteFileCommand(FSFile *file);
void FSi_ReadFileCommand(FSFile *file);
void FSi_SeekDirDirect(FSFile *dir, s32 id);
void FSi_ReadTable(FSiSyncReadParam *param, void *dst, s32 len);
