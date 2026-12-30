#include "multiboot_file_register_and_segment_copy.h"
#include "multiboot_parent_callback_and_block_info.h"
#include "multiboot_communication.h"
#include "multiboot_task_info_and_state.h"
#include "thread_scheduler.h"

void MI_CpuFill8(void *dstp, u32 data, u32 size);
void MI_CpuCopy8(const void *srcp, void *dstp, u32 size);
u32 OS_RestoreInterrupts(u32 state);
void MBi_MakeGameInfo(GameInfoEntry *entry, MBGameRegistry *params, void *record);
s32 MBi_IsTaskAvailable(void);
u32 OS_DisableInterrupts(void);
void MBi_InitTaskThread(WorkerQueue *workerQueue, u32 totalSize);
u8 gNextSeqNoFixed;
void MBi_InitTaskInfo(void *taskInfo);
void MB_AddGameInfo(GameInfoEntry *newEntry);
const u32 MBi_defaultLoadSegList[3] = { 2, 0, 1 };
void MBi_SetSegmentInfo(SegmentBuffer *source, u32 *kindWord, MbSegmentInfo *range, u32 *nextAddress);

void MBi_ReadSegmentHeader(MBiSegmentHeaderInfo *segmentHeader, u32 offsetStart, u32 offsetEnd, BOOL fillFlag) {
    if (offsetStart < 16384) {
        offsetStart = 16384;
    }
    if (offsetEnd > 32768) {
        offsetEnd = 32768;
    }
    if (offsetStart < segmentHeader->mRomSrc) {
        offsetStart = segmentHeader->mRomSrc;
    }
    if (offsetEnd > segmentHeader->mRomSrc + segmentHeader->mLen) {
        offsetEnd = segmentHeader->mRomSrc + segmentHeader->mLen;
    }
    if (offsetStart >= offsetEnd) {
        return;
    }
    if (fillFlag != 0) {
        MI_CpuFill8(segmentHeader->mMemDst + offsetStart, 0, offsetEnd - offsetStart);
    } else {
        MI_CpuCopy8(segmentHeader->mMemSrc + offsetStart, segmentHeader->mMemDst + offsetStart,
                    offsetEnd - offsetStart);
    }
}

BOOL MB_RegisterFile(u8 *rangeTable, SegmentBuffer *source) {
    DownloadFileEntry *record;
    u8 entryIndex;
    u32 savedInterrupts;
    u8 slotIndex;

    entryIndex = 255;
    savedInterrupts = OS_DisableInterrupts();
    if (MBi_IsStarted() == 0) {
        OS_RestoreInterrupts(savedInterrupts);
        return FALSE;
    }
    if (mbc->mEntryCount + 1 > 16) {
        OS_RestoreInterrupts(savedInterrupts);
        return FALSE;
    }
    slotIndex = 0;
    do {
        if (mbc->mFileInfo[slotIndex].mGameReg == rangeTable) {
            OS_RestoreInterrupts(savedInterrupts);
            return FALSE;
        }
        if (mbc->mFileInfo[slotIndex].mEntryUsed == 0) {
            entryIndex = slotIndex;
            break;
        }
        slotIndex++;
    } while (slotIndex < 16);
    if (slotIndex == 16) {
        OS_RestoreInterrupts(savedInterrupts);
        return FALSE;
    }
    mbc->mFileInfo[entryIndex].mGameReg = rangeTable;
    record = &mbc->mFileInfo[entryIndex];
    MBi_MakeDownloadFileInfo(record, source);
    MI_CpuCopy8(rangeTable + 28, record->mReserved, 32);
    if (MBi_MakeBlockInfoTable(&mbc->mFileInfo[entryIndex].mBlockInfoTable, record) == 0) {
        OS_RestoreInterrupts(savedInterrupts);
        return FALSE;
    }
    MBi_MakeGameInfo((struct GameInfoEntry *) (mbc->mFileInfo[entryIndex].mGameInfo),
                     (struct MBGameRegistry *) rangeTable, &mbc->mUser);
    mbc->mFileInfo[entryIndex].mFileNo = entryIndex;
    MB_AddGameInfo((struct GameInfoEntry *) (mbc->mFileInfo[entryIndex].mGameInfo));
    mbc->mFileInfo[entryIndex].mSeqNoFixed = gNextSeqNoFixed++;
    mbc->mFileInfo[entryIndex].mGameinfoChildBmp = 1;
    mbc->mFileInfo[entryIndex].mSrcAdr = source;
    mbc->mFileInfo[entryIndex].mCacheList = &source->mCacheList;
    mbc->mFileInfo[entryIndex].mCardMapping = source->mCardMapping;
    if (mbc->mFileInfo[entryIndex].mCacheList->mList[3].mState != 0) {
        if (MBi_IsTaskAvailable() == 0) {
            MBi_InitTaskInfo(&mbc->mCurTask);
            MBi_InitTaskThread((struct WorkerQueue *) mbc->mTaskWork, 2048);
        }
    }
    mbc->mFileInfo[entryIndex].mEntryUsed = 1;
    mbc->mEntryCount++;
    OS_RestoreInterrupts(savedInterrupts);
    return TRUE;
}

void MBi_MakeDownloadFileInfo(DownloadFileEntry *record, SegmentBuffer *source) {
    u32 *kinds;
    u32 nextAddress;
    MbSegmentInfo *range;
    s32 rangeIndex;
    u8 *headerTail;

    nextAddress = 0x022c0000;
    record->mArm9EntryAddr = source->mMainEntryAddress;
    headerTail = source->mAuthCode;
    record->mArm7EntryAddr = source->mSubEntryAddress;
    kinds = (u32 *) MBi_defaultLoadSegList;
    range = record->mSeg;
    for (rangeIndex = 0; rangeIndex < 3; rangeIndex++) {
        MBi_SetSegmentInfo(source, kinds, range, &nextAddress);
        range++;
        kinds++;
    }
    MI_CpuCopy8(headerTail, record->mAuthCode, 136);
}
