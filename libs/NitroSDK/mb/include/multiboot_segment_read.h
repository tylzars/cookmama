#pragma once

#include "types.h"
#include "archive_lookup_by_name.h"

struct RomOffsetTable;
struct SegmentReadRange;

struct RomOffsetTable {
    /* 00 */ s32 mHeaderOffset;
    /* 04 */ s32 mMainOffset;
    /* 08 */ s32 mSubOffset;
    /* 0c */ s32 pad_0c[1];
};

struct SegmentReadRange {
    /* 00 */ s32 mOffset;
    /* 04 */ s32 mSize;
};

extern const struct SegmentReadRange data_02080ab4[3];
extern const struct SegmentReadRange *data_02084eac;
extern char data_02084eb0[];

s32 MB_ReadSegment(FSFile *file, void *buffer, u32 bufferSize);
s32 MB_GetSegmentLength(FSFile *file);
