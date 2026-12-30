#pragma once

#include "types.h"
#include "multiboot_communication.h"
#include "multiboot_message_headers_and_request_pieces.h"

typedef struct ChildMessageBuffer {
    /* 00 */ u8 mKind;
    /* 02 */ u16 mPieceRequest;
    /* 04 */ u8 mData[16];
    /* 14 */ u32 mGgid;
    /* 18 */ u8 mUserInfo[22];
    /* 2e */ u16 mVersion;
    /* 30 */ u8 mFileId[1];
} ChildMessageBuffer;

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
s32 MBi_CommChangeParentStateCallbackOnly(s32 child, s32 value, s32 data);
void MBi_CommChangeParentState(s32 child, s32 value, s32 data);
BOOL MB_CommResponseRequest(s32 child, s32 pairIndex);
