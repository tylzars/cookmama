#pragma once

#include "types.h"
#include "multiboot_beacon_and_game_info.h"
#include "wireless_library_init_and_messaging.h"
#include "wireless_power_and_parent_setup.h"
#include "multiboot_message_headers_and_request_pieces.h"
#include "wireless_scan_start.h"

#define MULTIBOOT_PARENT_RECEIVE_DATA_SIZE 8

// One scan result of the multiboot parent list; mMessage holds the received message.
typedef struct ScanEntry {
    /* 000 */ u8 mBssDesc[0xc0];
    /* 0c0 */ WirelessMessage mMessage;
    /* 178 */ u8 mUnk_178[8];
} ScanEntry;

typedef struct MBiParam {
    /* 000 */ u8 mUnk_000[8];
    /* 008 */ u32 mGgid;
    /* 00c */ u16 mTgid;
    /* 00e */ u16 mEntryFlag;
    /* 010 */ u16 mMaxChildren;
    /* 012 */ u16 mMultiBootFlag;
    /* 014 */ u16 mKsFlag;
    /* 016 */ u16 mCsFlag;
    /* 018 */ u16 mBeaconPeriod;
    /* 01a */ u8 mUnk_01a[0x32 - 0x1a];
    /* 032 */ u16 mChannel;
    /* 034 */ u16 mParentMaxSize;
    /* 036 */ u16 mChildMaxSize;
    /* 038 */ u8 mReserved[8];
    /* 040 */ u8 mSendBuffer[0x400];
    /* 440 */ u8 mScanBuffer[0xc0];
    /* 500 */ u16 mSendDataSize;
    /* 502 */ u16 mReceiveDataSize;
    /* 504 */ void *mReceiveBuffer;
    /* 508 */ WirelessMessageCallback mCommandCallback;
    /* 50c */ u8 mDataQueued;
    /* 50d */ u8 mMbIsStarted;
    /* 50e */ u8 mReserved0[0x518 - 0x50e];
    /* 518 */ u16 mSendBufferSize;
    /* 51a */ u16 mReceiveBufferSize;
    /* 51c */ void (*mCallback)(s32, void *);
    /* 520 */ WMBssDesc *mPInfo;
    /* 524 */ u16 mMode;
    /* 526 */ u16 mResetting;
    /* 528 */ u16 mMPStarted;
    /* 52a */ u16 mConnectedAids;
    /* 52c */ u16 mContSend;
    /* 52e */ u8 mReserved1[2];
    /* 530 */ u16 mUname[4];
    /* 538 */ u16 mGname[16];
    /* 558 */ u8 mUnk_558[0x5e0 - 0x558];
    /* 5e0 */ u16 mScanEntryCount;
    /* 5e2 */ u16 mMyAid;
    /* 5e4 */ u32 mRepeatScan;
    /* 5e8 */ u32 mScanChannelFlag;
    /* 5ec */ u32 mLastScanEntry;
    /* 5f0 */ u8 mReserved8[0x10];
    /* 600 */ ScanEntry mScanEntries[16];
} MBiParam;

// Event codes sent to MBi_CommParentCallback through mCallback; the callback ignores every other code it is given.
enum {
    MULTIBOOT_PARENT_EVENT_CHILD_CONNECTED = 0,
    MULTIBOOT_PARENT_EVENT_CHILD_DISCONNECTED = 1,
    MULTIBOOT_PARENT_EVENT_MP_DATA_RECEIVED = 3,
    MULTIBOOT_PARENT_EVENT_ENDED = 0x11,
    MULTIBOOT_PARENT_EVENT_PARENT_STARTED = 0x15,
    MULTIBOOT_PARENT_EVENT_MP_SEND_READY = 0x19,
    MULTIBOOT_PARENT_EVENT_BEACON_INDICATION = 0x1c,
    MULTIBOOT_PARENT_EVENT_CALL_ERROR = 0xff,
    MULTIBOOT_PARENT_EVENT_REQUEST_FAILED = 0x100,
};

// Values of MBiParam.mMode: the parent side is set up here, the child side is never entered in this build.
enum {
    MULTIBOOT_MODE_PARENT = 1,
    MULTIBOOT_MODE_CHILD = 2,
};

// Values of MB_CommPWork.mPCommState.
enum {
    MULTIBOOT_PARENT_STARTED = 1,
    MULTIBOOT_PARENT_CHILD_CONNECTED = 2,
    MULTIBOOT_PARENT_CHILD_DISCONNECTED = 3,
    MULTIBOOT_PARENT_CHILD_REFUSED = 4,
    MULTIBOOT_PARENT_CHILD_ENTERED = 5,
    MULTIBOOT_PARENT_DOWNLOAD_STARTED = 6,
    MULTIBOOT_PARENT_DOWNLOAD_DONE = 7,
    MULTIBOOT_PARENT_BOOT_ACKED = 8,
    MULTIBOOT_PARENT_CHILD_BOOTED = 9,
    MULTIBOOT_PARENT_CHILD_REQUESTED = 10,
    MULTIBOOT_PARENT_ENTRY_FULL = 11,
    MULTIBOOT_PARENT_ENDED = 12,
    MULTIBOOT_PARENT_ERROR = 13,
    MULTIBOOT_PARENT_CHILD_WAITING = 14,
};

// What MBi_CommCallParentError reports: the game goes on after the first and stops at the second.
enum {
    MULTIBOOT_ERROR_RECOVERABLE = 8,
    MULTIBOOT_ERROR_FATAL = 9,
};

// What the parent asks of one child (MB_CommPWork.mReq2child).
enum {
    MULTIBOOT_CHILD_REQUEST_DOWNLOAD = 2,
    MULTIBOOT_CHILD_REQUEST_ACCEPT = 3,
    MULTIBOOT_CHILD_REQUEST_REFUSE = 4,
    MULTIBOOT_CHILD_REQUEST_BOOT = 5,
};

// The answers MB_CommResponseRequest takes.
enum {
    MULTIBOOT_RESPONSE_REFUSE = 0,
    MULTIBOOT_RESPONSE_ACCEPT = 1,
    MULTIBOOT_RESPONSE_SEND = 2,
    MULTIBOOT_RESPONSE_BOOT = 3,
};

// Values of MBiCacheInfo.mState.
enum {
    MULTIBOOT_CACHE_LOADING = 1,
    MULTIBOOT_CACHE_LOADED = 2,
};

// The segments of a downloaded program.
enum {
    MULTIBOOT_SEGMENT_MAIN_RAM = 0,
    MULTIBOOT_SEGMENT_SUB_RAM = 1,
    MULTIBOOT_SEGMENT_HEADER_AREA = 2,
};

// Where a child keeps the header of the program it was sent.
#define MULTIBOOT_HEADER_AREA_ADDRESS 0x027ffe00

typedef struct MBiCacheInfo {
    /* 00 */ u32 mSrc;
    /* 04 */ u32 mLen;
    /* 08 */ u8 *mPtr;
    /* 0c */ u32 mState;
} MBiCacheInfo;

typedef struct MBiCacheList {
    /* 00 */ u32 mLifetime;
    /* 04 */ u8 mUnk_04[0xc];
    /* 10 */ u8 mArcName[4];
    /* 14 */ u32 mArcNameLen;
    /* 18 */ u8 mUnk_18[0x18];
    /* 30 */ MBiCacheInfo mList[4];
} MBiCacheList;

typedef struct SegmentBuffer {
    /* 000 */ u8 mUnk_000[32];
    /* 020 */ u32 mUnk_020;
    /* 024 */ u32 mMainEntryAddress;
    /* 028 */ u32 mMainRamRange[2];
    /* 030 */ u32 mUnk_030;
    /* 034 */ u32 mSubEntryAddress;
    /* 038 */ u32 mSubRamRange[2];
    /* 040 */ u8 mUnk_040[32];
    /* 060 */ u32 mUnk_060;
    /* 064 */ u8 mUnk_064[28];
    /* 080 */ u32 mUnk_080;
    /* 084 */ u8 mUnk_084[220];
    /* 160 */ u8 mAuthCode[136];
    /* 1e8 */ MBiCacheList mCacheList;
    /* 258 */ u32 mCardMapping[1];
} SegmentBuffer;

typedef struct MbSegmentInfo {
    /* 00 */ u32 mRecvAddr;
    /* 04 */ u32 mLoadAddr;
    /* 08 */ u32 mSize;
    /* 0c */ u32 mTarget : 1;
} MbSegmentInfo;

typedef struct DataRangeLoadJob {
    /* 00 */ u8 mTask[16];
    /* 10 */ MBiCacheInfo *mDataRange;
    /* 14 */ MBiCacheList *mDataRangeTable;
    /* 18 */ u8 mUnk_18[8];
} DataRangeLoadJob;

typedef struct DownloadBlockTable {
    /* 00 */ u32 mRangeOffsets[3];
    /* 0c */ u16 mChunkStarts[3];
    /* 12 */ u16 mChunkTotal;
} DownloadBlockTable;

typedef struct DownloadFileEntry {
    /* 000 */ u32 mArm9EntryAddr;
    /* 004 */ u32 mArm7EntryAddr;
    /* 008 */ u8 mUnk_008[4];
    /* 00c */ MbSegmentInfo mSeg[3];
    /* 03c */ u8 mAuthCode[136];
    /* 0c4 */ u8 mReserved[32];
    /* 0e4 */ u8 mGameInfo[1203];
    /* 597 */ u8 mSeqNoFixed;
    /* 598 */ u8 mSeqNoVolat;
    /* 599 */ u8 mFileNo;
    /* 59a */ u8 mUnk_59a[10];
    /* 5a4 */ DownloadBlockTable mBlockInfoTable;
    /* 5b8 */ u8 *mGameReg;
    /* 5bc */ struct SegmentBuffer *mSrcAdr;
    /* 5c0 */ u16 mCurrentb;
    /* 5c2 */ u16 mNextb;
    /* 5c4 */ u16 mPollbmp;
    /* 5c6 */ u16 mGameinfoChildBmp;
    /* 5c8 */ u16 mGameinfoChangedBmp;
    /* 5ca */ u8 mEntryUsed;
    /* 5cb */ u8 mUpdate;
    /* 5cc */ MBiCacheList *mCacheList;
    /* 5d0 */ u32 *mCardMapping;
} DownloadFileEntry;

typedef struct MB_CommPWork {
    /* 0000 */ u8 mSendBuffer[0x400];
    /* 0400 */ u8 mRecvBuffer[0xf00];
    /* 1300 */ MBUserInfo mUser;
    /* 1316 */ u16 mIsMbInitialized;
    /* 1318 */ u32 mBlockSizeMax;
    /* 131c */ u32 mStartMpBusy;
    /* 1320 */ u32 mIsStartedEx;
    /* 1324 */ u8 mPadding[28];
    /* 1340 */ MBUserInfo mChildUser[15];
    /* 148a */ u16 mChildversion[15];
    /* 14a8 */ u32 mChildggid[15];
    /* 14e4 */ void (*mParentCallback)(s32 child, s32 value, s32 data);
    /* 14e8 */ s32 mPCommState[15];
    /* 1524 */ u8 mEntryCount;
    /* 1525 */ u8 mCurFileid;
    /* 1526 */ s8 mChildEntryIndex[15];
    /* 1535 */ u8 mChildNum;
    /* 1536 */ u16 mChildEntryBmp;
    /* 1538 */ MbRequestPieceBuf mReqDataBuf;
    /* 1754 */ u16 mReq2child[15];
    /* 1772 */ u8 mChildUserBuf[22];
    /* 1788 */ DownloadFileEntry mFileInfo[16];
    /* 74c8 */ u32 mUseWvrFlag;
    /* 74cc */ u8 mPadding2[20];
    /* 74e0 */ u8 mTaskWork[2048];
    /* 7ce0 */ DataRangeLoadJob mCurTask;
} MB_CommPWork;

extern MB_CommPWork *mbc;
extern ScanParam gScanParams;
extern MBiParam *p_mbi_param;
extern u16 gDmaNo;
extern void *wmBuf;
extern u16 *gMultiBootGameNameCursor;
extern u32 mbi_power_save_mode;
extern u16 mbi_life_table_no;
extern u16 mbi_life_mp;
extern u16 mbi_life_frame;
extern u16 mbi_life_cam;

void MBi_CheckWmErrcode(u16 command, s32 resultCode);
u32 MBi_IsStarted(void);
u8 MBi_GetAttribute(void);
u16 MBi_GetTgid(void);
s32 MBi_GetGgid(void);
int MBi_SendMP(void *data, u32 size, u32 childMask);
s32 MBi_SetMPData(WirelessMessageCallback callback, u32 data, u16 dataSize, u16 unusedValue, u16 childMask);
void MBi_SetMaxScanTime(u16 maxChannelTime);
void MB_DisconnectChild(u32 childIndex);
void MB_EndToIdle(void);
u32 MBi_CommEnd(void);
void MBi_OnReset(void);
s32 MBi_CallReset(void);
s32 MB_StartParentFromIdle(u16 channel);
s32 MBi_StartParentCore(u16 channel);
s32 MBi_StartCommon(void);
u32 MB_SetParentCommParam(u32 sendDataSize, u32 maxChildren);
u32 MBi_IsCommSizeValid(u32 sendDataSize, u32 receiveDataSize, u32 maxChildren);
s32 MB_Init(u32 buffer, struct MBUserInfo *user, u32 ggid, u32 tgid, u32 dmaNo);
u32 MBi_GetBeaconPeriodDispersion(void);
void MBi_ChildCallback(WirelessMessage *result);
void MBi_ChildPortCallback(WirelessMessage *portMessage);
void MBi_ParentCallback(WirelessMessage *result);
void MBi_OnInitializeDone(void);
u32 MBi_IsSendEnabled(void);
u32 changeScanChannel(ScanParam *scanParams);
u32 MBi_ReadFromCache(MBiCacheList *table, s32 offset, void *destination, u32 byteCount);
void MBi_AttachCacheBuffer(MBiCacheList *table, u32 offset, u32 size, u8 *data, u32 value);

static inline s32 SetMPData_inline(s32 value) {
    return (u8) value;
}
