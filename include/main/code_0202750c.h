#pragma once

#include "types.h"

struct OpeningWork;

struct OpeningWork {
    /* 00 */ s32 pad_00[7];
    /* 1c */ s32 mStateFrames;
    /* 20 */ s32 mState;
};

extern void (*gOpeningNextScene)();

void AdvanceOpening(void);
