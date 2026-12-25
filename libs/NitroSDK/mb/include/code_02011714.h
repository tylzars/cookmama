#pragma once

#include "types.h"
#include "code_020091a8.h"

struct Unk02011714X;
struct Unk02011714Y;

struct Unk02011714X {
    /* 00 */ s32 mUnk_00;
    /* 04 */ s32 mUnk_04;
    /* 08 */ s32 mUnk_08;
    /* 0c */ s32 pad_0c[1];
};

struct Unk02011714Y {
    /* 00 */ s32 mUnk_00;
    /* 04 */ s32 mUnk_04;
};

extern const struct Unk02011714Y data_02080ab4[3];
extern const struct Unk02011714Y *data_02084eac;
extern char data_02084eb0[];

s32 MB_ReadSegment(FSFile *a0, void *a1, u32 a2);
s32 MB_GetSegmentLength(FSFile *file);
