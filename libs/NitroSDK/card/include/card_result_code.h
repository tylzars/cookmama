#pragma once

#include "types.h"
#include "thread_scheduler.h"

#define ROM_READ_PAGE_SIZE 0x200
#define BACKUP_DEVICE_LARGE_SECTOR_SIZE 0x10000
#define ACCESS_TASK_THREAD_PRIORITY 4
#define ROM_CARD_LAST_DMA_CHANNEL 3
#define CARD_ROMCNT_BUSY 0x80000000
#define CARD_ROMCNT_DATA_READY 0x800000
#define CARD_ROMDATA_ADDR 0x4100010

typedef struct CardCommandArg {
    /* 00 */ s32 mResult;
    /* 04 */ s32 mType;
    /* 08 */ u8 mUnk_08[4];
    /* 0c */ u8 *mUnk_0c;
    /* 10 */ u8 *mUnk_10;
    /* 14 */ s32 mLength;
    /* 18 */ u32 mTotalSize;
    /* 1c */ u32 mSectSize;
    /* 20 */ u32 mPageSize;
    /* 24 */ u32 mAddrWidth;
    /* 28 */ u32 mUnk_28;
    /* 2c */ u32 mUnk_2c;
    /* 30 */ u32 mUnk_30;
    /* 34 */ u32 mUnk_34;
    /* 38 */ u32 mUnk_38;
    /* 3c */ u32 mUnk_3c;
    /* 40 */ u8 mUnk_40;
} CardCommandArg;

typedef struct CARDiCommon {
    /* 000 */ CardCommandArg *mCmd;
    /* 004 */ s32 mCommand;
    /* 008 */ volatile s32 mLockOwner;
    /* 00c */ volatile s32 mLockRef;
    /* 010 */ OSThreadQueue mLockQueue;
    /* 018 */ u32 mLockTarget;
    /* 01c */ u32 mSrc;
    /* 020 */ u8 *mDst;
    /* 024 */ u32 mLen;
    /* 028 */ u32 mDma;
    /* 02c */ u32 mReqType;
    /* 030 */ u32 mReqRetry;
    /* 034 */ u32 mReqMode;
    /* 038 */ void (*mCallback)(void *arg);
    /* 03c */ void *mCallbackArg;
    /* 040 */ void (*mTaskFunc)(void *common);
    /* 044 */ OSThread mThread;
    /* 104 */ OSThread *mCurTh;
    /* 108 */ s32 mPriority;
    /* 10c */ OSThreadQueue mBusyQ;
    /* 114 */ vu32 mFlag;
    /* 118 */ u8 mUnk_118[8];
    /* 120 */ u8 mBackupCachePageBuf[0x100];
    /* 220 */ u8 mUnk_220[0x400];
} CARDiCommon;

// CARDiCommon with mFlag declared without volatile
typedef struct CardCommonView {
    /* 000 */ s32 *mCmd;
    /* 004 */ s32 pad_04[6];
    /* 01c */ u16 *mSrc;
    /* 020 */ u16 *mDst;
    /* 024 */ s32 mLen;
    /* 028 */ s32 pad_28[1];
    /* 02c */ s32 mReqType;
    /* 030 */ s32 mReqRetry;
    /* 034 */ s32 mReqMode;
    /* 038 */ s32 mCallback;
    /* 03c */ s32 mCallbackArg;
    /* 040 */ s32 pad_40[1];
    /* 044 */ u8 mThread[0xc0];
    /* 104 */ s32 mCurTh;
    /* 108 */ s32 pad_108[1];
    /* 10c */ OSThreadQueue mBusyQ;
    /* 114 */ s32 mFlag;
} CardCommonView;

typedef enum CARDResult {
    BACKUP_RESULT_SUCCESS = 0
} CARDResult;

CARDResult CARD_GetResultCode(void);
