#pragma once

#include "types.h"
#include "code_0200e04c.h"
#include "wireless_init_and_command_send.h"

struct Unk0200e3acU;

struct Unk0200e3acU {
    /* 0 */ u16 mUnk_00;
    /* 2 */ u8 pad_02[0xfe];
};

extern OSMessageQueue bufMsgQ;
extern u8 data_020c5590[];
extern struct Unk0200e3acU data_020c5600[10];

s32 WmInitCore(WMArm9Buf *wmSysBuf, u16 dmaNo, u32 bufSize);
