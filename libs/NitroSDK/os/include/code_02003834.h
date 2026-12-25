#pragma once

#include "types.h"

struct Unk02003838Z;

struct Unk02003838Z {
    /* 0000 */ s32 pad_00[3808];
    /* 3b80 */ s32 mUnk_3b80;
    /* 3b84 */ s32 pad_3b84[254];
    /* 3f7c */ s32 mUnk_3f7c;
};

extern struct Unk02003838Z OSi_IrqThreadQueue;
extern char SDK_IRQ_STACKSIZE[];

void OS_IrqDummy(void);
void OS_SetIrqStackChecker(void);
