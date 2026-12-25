#pragma once

#include "types.h"
#include "code_020100d4.h"

struct Unk0200e868;
struct Unk0200e868B;

struct Unk0200e868B {
    /* 0 */ u16 mUnk_00;
    /* 2 */ u8 pad_02[0x2];
    /* 4 */ u16 mUnk_04;
};

struct Unk0200e868 {
    /* 0 */ u8 pad_00[0x4];
    /* 4 */ u16 mUnk_04;
    /* 6 */ u16 mUnk_06;
    /* 8 */ u8 pad_08[0x2];
    /* a */ struct Unk0200e868B mUnk_0a;
};

WMMpRecvData *WM_ReadMPData(WMMpRecvHeader *header, u32 aid);
s32 WM_GetMPReceiveBufferSize(void);
