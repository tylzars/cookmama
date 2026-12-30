#pragma once

#include "types.h"
struct Picture;

struct IconFileView;

struct IconFileView {
    /* 00 */ s32 pad_00[9];
    /* 24 */ s32 mStartPos;
    /* 28 */ s32 mEndPos;
    /* 2c */ s32 pad_2c[7];
};

u32 MBi_ReadIconInfo(const u8 *path, void *buffer, BOOL isLarge);
