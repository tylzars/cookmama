#pragma once

#include "types.h"
#include "code_02011324.h"
#include "code_02014400.h"
#include "thread_scheduler_2.h"

// Called with the child index, the new MBCommPState value and a pointer that is the wireless message, the child's user
// info, an error code (u16) or NULL, depending on the value.
typedef void (*MBParentStateCallback)(u32 child, u32 code, void *data);

// A multiboot worker task: mNext link, mInUse flag, mPriority and the mRun and mDone functions; the queue keeps tasks
// in order of mPriority, except mStopTask, which goes last.
typedef struct WorkerTask {
    /* 00 */ struct WorkerTask *mNext;
    /* 04 */ union {
        u32 mUnk_04;
        struct {
            u32 mInUse : 1;
            u32 mPriority : 31;
        };
    };
    /* 08 */ void *mRun;
    /* 0c */ void *mDone;
} WorkerTask;

// A worker task that reloads a data range: mTask, the range (mDataRange) and the range table.
typedef struct DataRangeLoadJob {
    /* 00 */ WorkerTask mTask;
    /* 10 */ MBiCacheInfo *mDataRange;
    /* 14 */ MBiCacheList *mDataRangeTable;
} DataRangeLoadJob;

// What gWorkerQueue points to: the OSThread, then the first and the last object of the list.
typedef struct WorkerQueue {
    /* 00 */ OSThread mThread;
    /* c0 */ WorkerTask *volatile mFirstTask;
    /* c4 */ WorkerTask mStopTask;
    /* d4 */ u8 mUnk_d4[0x10];
} WorkerQueue;

typedef struct MB_CommPWork {
    /* 0000 */ u8 mSendBuffer[0x400];
    /* 0400 */ u8 mRecvBuffer[0x1300 - 0x400];
    /* 1300 */ MBUserInfo mUser;
    /* 1316 */ u16 mIsMbInitialized;
    /* 1318 */ s32 mBlockSizeMax;
    /* 131c */ u32 mStartMpBusy;
    /* 1320 */ u32 mIsStartedEx;
    /* 1324 */ u8 mPadding[0x1340 - 0x1324];
    /* 1340 */ MBUserInfo mChildUser[15];
    /* 148a */ u16 mChildversion[15];
    /* 14a8 */ u32 mChildggid[15];
    /* 14e4 */ MBParentStateCallback mParentCallback;
    /* 14e8 */ u32 mPCommState[15];
    /* 1524 */ u8 mEntryCount;
    /* 1525 */ u8 mCurFileid;
    /* 1526 */ s8 mChildEntryIndex[15];
    /* 1535 */ u8 mChildNum;
    /* 1536 */ u16 mChildEntryBmp;
    /* 1538 */ MbRequestPieceBuf mReqDataBuf;
    /* 1754 */ u16 mReq2child[15];
    /* 1772 */ u8 mChildUserBuf[0x16];
    /* 1788 */ u8 mFileInfo[0x1d1f - 0x1788];
    /* 1d1f */ u8 mSeqNoFixed;
    /* 1d20 */ u8 mSeqNoVolat;
    /* 1d21 */ u8 mFileNo;
    /* 1d22 */ u8 mUnk_1d22[0x1d2c - 0x1d22];
    /* 1d2c */ u8 mBlockInfoTable[0x14];
    /* 1d40 */ struct MBGameRegistry *mGameReg;
    /* 1d44 */ struct SegmentBuffer *mSrcAdr;
    /* 1d48 */ u16 mCurrentb;
    /* 1d4a */ u16 mNextb;
    /* 1d4c */ u16 mPollbmp;
    /* 1d4e */ u16 mGameinfoChildBmp;
    /* 1d50 */ u16 mGameinfoChangedBmp;
    /* 1d52 */ u8 mEntryUsed;
    /* 1d53 */ u8 mUpdate;
    /* 1d54 */ MBiCacheList *mCacheList;
    /* 1d58 */ u32 *mCardMapping;
    /* 1d5c */ u8 mUnk_1d5c[0x74c8 - 0x1d5c];
    /* 74c8 */ s32 mUseWvrFlag;
    /* 74cc */ u8 mPadding2[0x74e0 - 0x74cc];
    /* 74e0 */ WorkerQueue mTaskWork;
    /* ---- */ u8 mUnk_74e0_end[0x800 - sizeof(WorkerQueue)];
    /* 7ce0 */ DataRangeLoadJob mCurTask;
    /* 7cf8 */ u8 mUnk_7cf8[8];
} MB_CommPWork;

void MB_EndToIdle(void);
