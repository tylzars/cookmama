#pragma once

#include "types.h"

struct MemoryBlock {
    /* 0 */ u8 pad_00[0x8];
    /* 8 */ s32 mUnk_08;
    /* c */ s32 mUnk_0c;
};

struct Task {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ struct Task *mPrev;
    /* 08 */ struct Task *mNext;
    /* 0c */ s32 mArg;
    /* 10 */ BOOL mRemoveRequested;
    /* 14 */ void (*mExitCallback)();
    /* 18 */ u16 mPriority;
    /* 1a */ u16 mPaused;
    /* 1c */ u8 pad_1c[0x50];
    /* 6c */ s32 mUnk_6c;
    /* 70 */ s32 mUnk_70;
    /* 74 */ s32 mUnk_74;
    /* 78 */ u8 pad_78[0x24];
};
