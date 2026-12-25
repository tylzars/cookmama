#pragma once

#include "types.h"
#include "interrupt_table_init.h"

typedef void *OSMessage;

typedef struct OSMessageQueue {
    /* 00 */ OSThreadQueue mFullWaiters;
    /* 08 */ OSThreadQueue mEmptyWaiters;
    /* 10 */ OSMessage *mBuffer;
    /* 14 */ s32 mCapacity;
    /* 18 */ s32 mHeadIndex;
    /* 1c */ s32 mCount;
} OSMessageQueue;

typedef struct Unk0200e17c {
    /* 00 */ u16 mUnk_00;
    /* 02 */ u8 mUnk_02[2];
    /* 04 */ u32 mUnk_04[63];
} Unk0200e17c;

s32 WMi_SendCommandDirect(void *data, u32 length);
s32 WMi_SendCommand(u32 id, u16 paramNum, ...);
Unk0200e17c *WmGetCommandBuffer4Arm7(void);
