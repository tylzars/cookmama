#pragma once

#include "types.h"
#include "interrupt_wait_queue_init.h"

// Values of WirelessMessage.mState and mReplyState.
enum {
    WIRELESS_STATE_SESSION_START = 0x0,
    WIRELESS_STATE_FORWARD_UNLESS_RESETTING = 0x2,
    WIRELESS_STATE_SEARCH_NO_ACTION = 0x3,
    WIRELESS_STATE_SEARCH_EMPTY = 0x4,
    WIRELESS_STATE_HOST_SIGHTED = 0x5,
    WIRELESS_STATE_CHILD_SESSION_START = 0x6,
    WIRELESS_STATE_LINKED = 0x7,
    WIRELESS_STATE_UNLINKED = 0x9,
    WIRELESS_STATE_EXCHANGE_BEGUN = 0xa,
    WIRELESS_STATE_EXCHANGE_PASS_RECV_BUFFER = 0xb,
    WIRELESS_STATE_EXCHANGE_IGNORED_FIRST = 0xc,
    WIRELESS_STATE_EXCHANGE_IGNORED_SECOND = 0xd,
    WIRELESS_STATE_EVENT_FORWARD_FIRST = 0x10,
    WIRELESS_STATE_EVENT_FORWARD_SECOND = 0x11,
    WIRELESS_STATE_EVENT_FORWARD_THIRD = 0x12,
    WIRELESS_STATE_EVENT_FORWARD_FOURTH = 0x13,
    WIRELESS_STATE_PORT_DATA_ARRIVED = 0x15,
    WIRELESS_STATE_EVENT_FATAL = 0x16,
    WIRELESS_STATE_EVENT_IGNORED = 0x17,
    WIRELESS_STATE_PORT_CALLBACK_SET = 0x19,
};

// Values of WirelessMessage.mResultCode.
enum {
    WIRELESS_RESULT_SUCCEEDED = 0,
    WIRELESS_RESULT_REFUSED = 1,
    WIRELESS_RESULT_OCCUPIED = 2,
    WIRELESS_RESULT_BAD_PHASE = 3,
    WIRELESS_RESULT_SWITCHED_OFF = 4,
    WIRELESS_RESULT_NOT_SET_UP = 5,
    WIRELESS_RESULT_BAD_INPUT = 6,
    WIRELESS_RESULT_NO_REMOTE = 7,
    WIRELESS_RESULT_PIPE_ERROR = 8,
    WIRELESS_RESULT_NO_ANSWER = 9,
    WIRELESS_RESULT_SEND_BACKLOG = 10,
    WIRELESS_RESULT_NOT_LISTED = 11,
    WIRELESS_RESULT_LIST_FULL = 12,
    WIRELESS_RESULT_EMPTY_STATION_MASK = 13,
    WIRELESS_RESULT_TRANSMIT_ERROR = 15,
    WIRELESS_RESULT_STORAGE_ERROR = 19,
};

// The bit of WirelessMessage.mCommand that marks a ring message as free, and the mSeqNo of a message without one.
#define WIRELESS_FREE_FLAG 0x8000
#define WIRELESS_SEQ_NO_NONE 0xffff

typedef struct WirelessMessage WirelessMessage;

#define va_start(ap, parm) ((ap) = (va_list) (((unsigned) &(parm) & ~3) + 4))
#define va_arg(ap, type) (*(type *) (((ap) += sizeof(type)) - sizeof(type)))

struct WMPortRecvCallback {
    /* 00 */ u16 mCommand;
    /* 02 */ u16 mResultCode;
    /* 04 */ u16 mState;
    /* 06 */ u16 mPort;
    /* 08 */ s32 mRecvBuf;
    /* 0c */ s32 mData;
    /* 10 */ u16 mLength;
    /* 12 */ u16 mAid;
    /* 14 */ u8 mPeerBytes[6];
    /* 1a */ u16 mSeqNo;
    /* 1c */ void *mArg;
    /* 20 */ u16 mOwnIndex;
    /* 22 */ u16 mConnectedAids;
    /* 24 */ u8 mSsid[0x18];
    /* 3c */ u16 mUnk_3c;
    /* 3e */ u16 mUnk_3e;
    /* 40 */ u16 mUnk_40;
    /* 42 */ u16 mUnk_42;
};

typedef void (*WirelessMessageCallback)(WirelessMessage *);

typedef struct WirelessRequestArea {
    /* 000 */ u8 mRequest[0x100];
    /* 100 */ u8 mMessageStart[4];
} WirelessRequestArea;

typedef struct WMStatus {
    /* 00 */ u16 mState;
    /* 02 */ u16 mUnk_02;
    /* 04 */ u8 mUnk_04[8];
    /* 0c */ u32 mMpFlag;
    /* 10 */ u8 mUnk_10[0x2c];
    /* 3c */ u16 mMpMaxSendSize;
    /* 3e */ u16 mMpMaxRecvSize;
    /* 40 */ u8 mUnk_40[6];
    /* 46 */ u16 mUnk_46;
    /* 48 */ u8 mUnk_48[8];
    /* 50 */ void *mUnk_50;
    /* 54 */ u8 mUnk_54[0x1e];
    /* 72 */ u16 mMpRecvBufSize;
    /* 74 */ u8 mUnk_74[8];
    /* 7c */ void *mMpSendBuf;
    /* 80 */ u8 mUnk_80[6];
    /* 86 */ u16 mMpReadyBitmap;
    /* 88 */ u8 mUnk_88[0x10];
    /* 98 */ u16 mUnk_98;
    /* 9a */ u8 mUnk_9a[0x2];
    /* 9c */ u16 mSkipSizeCheck;
    /* 09e */ u8 pad_9e[0x1e];
    /* 0bc */ u16 mLinkLevel;
    /* 0be */ u8 mUnk_be[0x8];
    /* 0c6 */ u16 mPwrMgtMode;
    /* 0c8 */ u8 pad_c8[0x30];
    /* 0f8 */ u16 mMaxEntry;
    /* 0fa */ u8 mUnk_fa[0x88];
    // Bit n is set while child n is connected.
    /* 182 */ u16 mConnectedChildren;
    /* 184 */ u8 mUnk_184[0x4];
    // This station's number: 0 for the parent.
    /* 188 */ u16 mOwnMemberIndex;
    /* 18a */ u8 mUnk_18a[0x676];
    /* 800 */ WirelessRequestArea mRequestStart;
} WMStatus;

typedef struct WirelessArm7Buffer {
    /* 000 */ u8 mUnk_000[0x300];
    /* 300 */ WMStatus mStatus;
} WirelessArm7Buffer;

// Called with the message of the port; each user reads it through its own view of it (for example data sharing, ROM
// archive, MP link, multiboot).
typedef void (*WirelessPortCallback)(void *portMessage);

typedef struct WMArm9Buf {
    /* 000 */ WirelessArm7Buffer *mWM7;
    /* 004 */ WMStatus *mStatusArea;
    /* 008 */ u32 mIndBuf;
    // Set once at initialization, after mStatusArea; only used to place mMessageArea.
    /* 00c */ WirelessRequestArea *mRequestArea;
    /* 010 */ WirelessMessage *mMessageArea;
    /* 014 */ u16 mDmaNo;
    /* 016 */ u16 mScanOnlyFlag;
    /* 018 */ WirelessMessageCallback mCommandCallbacks[0x2c];
    /* 0c8 */ void (*mIndicationCallback)(void *message);
    /* 0cc */ WirelessPortCallback mPortCallbacks[16];
    /* 10c */ void *mPortCallbackArgs[16];
    /* 14c */ u32 mConnectedAidBitmap;
    /* 150 */ u16 mOwnAid;
    /* 152 */ u8 pad_152[0xae];
    /* 200 */ WirelessArm7Buffer mArm7Buffer;
} WMArm9Buf;

// The name part of UserGameDetails: mName.
typedef struct UserGameNameBlock {
    /* 00 */ u8 mUnk_00[2];
    /* 02 */ u8 mName[0x14];
    /* 16 */ u8 mUnk_16[0x16];
} UserGameNameBlock;

// The details of a game in a beacon: child count, language and mNameInfo.
typedef struct UserGameDetails {
    /* 00 */ u8 mUnk_00[6];
    /* 06 */ union {
        u8 mUnk_06;
        struct {
            u8 mChildCount : 4;
            u8 mLanguageIndex : 4;
        };
    };
    /* 07 */ union {
        u8 mUnk_07;
        struct {
            u8 pad_07_0 : 1;
            u8 pad_07_1 : 6;
        };
    };
    /* 08 */ u8 mUnk_08[2];
    /* 0a */ u8 mUnk_0a[4];
    /* 0e */ u8 mUnk_0e[0x28];
    /* 36 */ UserGameNameBlock mNameInfo;
} UserGameDetails;

typedef struct UserGameInfo {
    union {
        struct {
            /* 00 */ u8 mUnk_00[7];
            /* 07 */ u8 mKind;
            /* 08 */ u8 mUnk_08[2];
            /* 0a */ u8 mMemberCount;
            /* 0b */ u8 mUnk_0b[3];
            /* 0e */ UserGameDetails mGameInfoPart;
        };
        struct {
            /* 00 */ u16 pad_00_h;
            /* 02 */ u16 pad_02_h;
            /* 04 */ u32 pad_04_w;
            /* 08 */ u8 pad_08_b[0x68];
        };
    };
} UserGameInfo;

typedef struct WMGameInfo {
    /* 00 */ u16 mMagicNumber;
    /* 02 */ u8 mVer;
    /* 03 */ u8 mPlatform;
    /* 04 */ u32 mGgid;
    /* 08 */ u16 mTgid;
    /* 0a */ u8 mUserGameInfoLength;
    /* 0b */ u8 mAttribute;
    /* 0c */ u16 mParentMaxSize;
    /* 0e */ u16 mChildMaxSize;
    /* 10 */ UserGameInfo mUserGameInfo;
} WMGameInfo;

struct WirelessMessage {
    // Command number; 0x80, 0x81 and 0x82 are indications and port messages. Bit 15 marks a ring message as free.
    /* 00 */ u16 mCommand;
    // 0 on success, otherwise an error number.
    /* 02 */ u16 mResultCode;
    /* 04 */ u16 mState;
    /* 06 */ u16 mPort;
    /* 08 */ union {
        struct {
            void *mRecvBuf;
            void *mData;
        };
        struct {
            u16 mReplyState;
            union {
                u16 mBusyRatio;
                u16 mOwnAid;
                u16 mAidBitmap;
            };
            u16 mUnk_0c;
        };
        struct {
            u8 pad_08_b[2];
            u8 mMacAddress[6];
        };
    };
    /* 10 */ union {
        u16 mLength;
        u16 mUnk_10;
    };
    /* 12 */ u16 mAid;
    union {
        /* 14 */ u8 mPeerBytes[6];
        struct {
            /* 14 */ u8 mUnk_14[2];
            /* 16 */ u16 mUnk_16;
            /* 18 */ u16 mUnk_18;
        };
    };
    /* 1a */ u16 mSeqNo;
    /* 1c */ void *mArg;
    /* 20 */ u16 mOwnIndex;
    /* 22 */ u16 mConnectedAids;
    union {
        /* 24 */ u8 mSsid[0x12];
        struct {
            /* 24 */ u8 mUnk_24[8];
            /* 2c */ u16 mUnk_2c;
            /* 2e */ u16 mUnk_2e;
        };
    };
    /* 36 */ u16 mGameInfoLength;
    /* 38 */ WMGameInfo mGameInfo;
};

typedef u8 *va_list;

typedef void *OSMessage;

typedef struct OSMessageQueue {
    /* 00 */ OSThreadQueue mFullWaiters;
    /* 08 */ OSThreadQueue mEmptyWaiters;
    /* 10 */ OSMessage *mBuffer;
    /* 14 */ s32 mCapacity;
    /* 18 */ s32 mHeadIndex;
    /* 1c */ s32 mCount;
} OSMessageQueue;

typedef struct CommandMessage {
    /* 00 */ u16 mCommand;
    /* 02 */ u8 mUnk_02[2];
    /* 04 */ u32 mArgs[63];
} CommandMessage;

struct CommandBuffer {
    /* 0 */ u16 mCommand;
    /* 2 */ u8 pad_02[0xfe];
};

extern WMArm9Buf *wm9buf;
extern struct WMPortRecvCallback gPortCallbackEvent;
extern u16 wmInitialized;
extern OSMessageQueue bufMsgQ;
extern u8 bufMsg[];
extern struct CommandBuffer fifoBuf[10];

s32 WM_GetConnectedAIDs(void);
s32 WM_GetAID(void);
void WmClearFifoRecvFlag(void);
void WmReceiveFifo(u32 tag, struct WirelessMessage *message, s32 err);
s32 WMi_CheckStateEx(s32 paramNum, ...);
s32 WMi_CheckIdle(void);
s32 WMi_CheckInitialized(void);
WMArm9Buf *WMi_GetSystemWork(void);
s32 WMi_SendCommandDirect(void *data, u32 length);
s32 WMi_SendCommand(u32 id, u16 paramNum, ...);
CommandMessage *WmGetCommandBuffer4Arm7(void);
void WMi_SetCallbackTable(u32 id, WirelessMessageCallback callback);
s32 WM_Finish(void);
s32 WmInitCore(WMArm9Buf *wmSysBuf, u16 dmaNo, u32 bufSize);
s32 WM_Init(void *wmSysBuf, u16 dmaNo);
