#pragma once

#include "types.h"
#include "thread_scheduler.h"
#include "card_result_code.h"

struct Unk0200c768Z;
struct Unk0200c768Y;

struct Unk0200c768Z {
    /* 0 */ s32 pad_00[1];
};

struct Unk0200c768Y {
    /* 000 */ s32 *mCmd;
    /* 004 */ s32 pad_04[66];
    /* 10c */ struct Unk0200c768Z mBusyQ;
    /* 110 */ s32 pad_110[1];
    /* 114 */ s32 mFlag;
};

extern s32 data_020c4c9c;
extern CARDiCommon gAccessState;

s32 CARDi_WaitAsync(void);
void CARD_Enable(s32 enable);
