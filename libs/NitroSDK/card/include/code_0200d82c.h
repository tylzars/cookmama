#pragma once

#include "types.h"
#include "code_0200c754.h"

struct Unk0200d9dcZ;

struct Unk0200d9dcZ {
    /* 000 */ s32 pad_00[65];
    /* 104 */ s32 mUnk_104;
    /* 108 */ s32 pad_108[3];
    /* 114 */ s32 mUnk_114;
};

void OS_SpinWait(u32);

s32 CARDi_Request(CARDiCommon *common, s32 reqType, s32 retryCount);
void CARDi_TaskThread(void);
void CARDi_OnFifoRecv(s32 tag, s32 data, s32 err);
