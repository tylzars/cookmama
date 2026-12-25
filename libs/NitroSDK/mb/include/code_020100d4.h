#pragma once

#include "types.h"
#include "code_02012770.h"

#define UNK_ENTRY(g) (((Unk0200ff24 *)((u8 *)mbc + (g) * sizeof(Unk0200fbc4D)))->mEntries[0])

typedef struct Unk0200ff24B {
    /* 00 */ u8 mUnk_00;
    /* 02 */ u16 mUnk_02;
    /* 04 */ u16 mUnk_04;
} Unk0200ff24B;

typedef struct Unk020100d4B {
    /* 00 */ u8 mUnk_00;
    /* 02 */ u16 mUnk_02;
    /* 04 */ u8 mUnk_04[16];
    /* 14 */ u32 mUnk_14;
    /* 18 */ u8 mUnk_18[22];
    /* 2e */ u16 mUnk_2e;
    /* 30 */ u8 mUnk_30[1];
} Unk020100d4B;

typedef struct WMMpRecvData {
    /* 00 */ u8 mLength[4];
    /* 04 */ u16 mAid;
} WMMpRecvData;

typedef struct WMMpRecvHeader {
    /* 00 */ u8 mUnk_00[4];
    /* 04 */ u16 mCount;
    /* 06 */ u16 mLength;
    /* 08 */ u8 mUnk_08[2];
    /* 0a */ WMMpRecvData mData;
} WMMpRecvHeader;

s32 MBi_CommParentSendMsg(u32 messageKind, u16 childMask);
void MBi_CommParentRecvData(void *header);
void MBi_CommParentRecvDataPerChild(u8 *childData, u32 child);
void MBi_CommParentCallback(s32 eventCode, WirelessMessage *eventData);
s32 MBi_CommChangeParentStateCallbackOnly(s32 a, s32 b, s32 c);
void MBi_CommChangeParentState(s32 child, s32 value, s32 data);
s32 MB_CommResponseRequest(s32 child, s32 pairIndex);
