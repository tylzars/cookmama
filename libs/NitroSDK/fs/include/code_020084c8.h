#pragma once

#include "types.h"
#include "code_020091a8.h"

struct Unk02008cf8B;
struct Unk020084f8Y;
struct Unk020084f8Z;
struct Unk02008d9c;

struct Unk020084f8Y {
    /* 0 */ FSArchive *mArc;
    /* 4 */ s32 mPos;
    /* 8 */ s32 pad_08[1];
};

struct Unk020084f8Z {
    /* 0 */ u32 mTop;
    /* 4 */ u32 mBottom;
};

struct Unk02008cf8B {
    /* 00 */ void (*mUnk_00)();
    /* 04 */ s32 pad_04[1];
    /* 08 */ void (*mUnk_08)();
    /* 0c */ s32 pad_0c[2];
    /* 14 */ void (*mUnk_14)();
    /* 18 */ s32 pad_18[1];
    /* 1c */ void (*mUnk_1c)();
    /* 20 */ s32 pad_20[10];
    /* 48 */ void (*mUnk_48)();
    /* 4c */ void (*mUnk_4c)();
};

struct Unk02008d9c {
    /* 0 */ FSArchive *mArc;
    /* 4 */ s32 mPos;
};

extern u8 data_02084e9c[];
void MI_CpuCopy8(const void *, void *, u32);

s32 FSi_CloseFileCommand(void);
s32 FSi_OpenFileDirectCommand(FSFile *file);
s32 FSi_OpenFileFastCommand(FSFile *file);
s32 FSi_GetPathCommand(FSFile *file);
