#pragma once

#include "types.h"

struct PortMessageTail;
struct PortMessageHead;

struct PortMessageTail {
    /* 00 */ u8 pad_00[0x6];
    /* 06 */ u16 mSeqNo;
    /* 08 */ void *mArg;
    /* 0c */ u16 mOwnIndex;
    /* 0e */ u16 mConnectedAids;
    /* 10 */ s32 pad_10[9];
};

struct PortMessageHead {
    /* 00 */ u16 mCommand;
    /* 02 */ u16 mResultCode;
    /* 04 */ u16 mState;
    /* 06 */ u16 mPort;
    /* 08 */ s32 mRecvBuf;
    /* 0c */ s32 mData;
    /* 10 */ u16 mLength;
    /* 12 */ u16 mAid;
};

s32 WM_SetPortCallback(s32 port, void (*callback)(), void *arg);
s32 WM_SetIndCallback(void (*callback)(void *));
