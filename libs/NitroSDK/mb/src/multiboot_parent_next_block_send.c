#include "terminate_by_endless_halt.h"
#include "multiboot_parent_block_send.h"
#include "multiboot_packet_send_and_checksum.h"
#include "multiboot_parent_next_block_send.h"
#include "multiboot_parent_cache_reload.h"
#include "multiboot_parent_events_and_receive.h"
#include "multiboot_communication.h"
#include "multiboot_cache_init.h"
#include "multiboot_task_info_and_state.h"
#include "multiboot_task_queue_and_shutdown.h"
#include "multiboot_parent_callback_and_block_info.h"
#include "multiboot_message_headers_and_request_pieces.h"

s32 MBi_CommParentSendBlock(void) {
    MBCommParentBlockHeader message;
    MultibootBlockInfo blockInfo;
    void *sendBlock;
    u32 readOffset;
    MBiCacheList *rangeTable;
    DataRangeLoadJob *loadJob;
    MBiCacheInfo *lowestRange;
    MBiCacheInfo *range;
    s32 rangeIndex;
    u8 attemptCount;

    if (mbc->mEntryCount == 0) {
        return 21;
    }
    attemptCount = 0;
    do {
        mbc->mCurFileid = (mbc->mCurFileid + 1) % 16;
        if (mbc->mFileInfo[mbc->mCurFileid].mEntryUsed != 0 && mbc->mFileInfo[mbc->mCurFileid].mPollbmp != 0) {
            break;
        }
        attemptCount++;
    } while (attemptCount < 16);
    if (attemptCount == 16) {
        return 21;
    }
    MBi_calc_sendblock(mbc->mCurFileid);
    if (MBi_get_blockinfo(&blockInfo, &mbc->mFileInfo[mbc->mCurFileid].mBlockInfoTable,
                          mbc->mFileInfo[mbc->mCurFileid].mCurrentb, &mbc->mFileInfo[mbc->mCurFileid]) == 0) {
        return 21;
    }
    message.mType = PARENT_MESSAGE_BEGIN_SEND;
    message.mFid = mbc->mCurFileid;
    message.mSeqno = mbc->mFileInfo[mbc->mCurFileid].mCurrentb;
    sendBlock = MBi_MakeParentSendBuffer(&message, (u8 *) mbc);
    readOffset = (blockInfo.mOffset - ((MB_CommPWork *) ((u8 *) mbc + mbc->mCurFileid * sizeof(DownloadFileEntry)))
                                          ->mFileInfo[0]
                                          .mBlockInfoTable.mRangeOffsets[blockInfo.mSegmentNo]) +
                 ((MB_CommPWork *) ((u8 *) mbc + mbc->mCurFileid * sizeof(DownloadFileEntry)))
                     ->mFileInfo[0]
                     .mCardMapping[blockInfo.mSegmentNo];
    rangeTable = ((MB_CommPWork *) ((u8 *) mbc + mbc->mCurFileid * sizeof(DownloadFileEntry)))->mFileInfo[0].mCacheList;
    if (MBi_ReadFromCache(rangeTable, readOffset, sendBlock, blockInfo.mSize) == 0) {
        loadJob = &mbc->mCurTask;
        if (MBi_IsTaskBusy((struct WorkerTask *) loadJob) == 0) {
            if (rangeTable->mLifetime != 0) {
                rangeTable->mLifetime = rangeTable->mLifetime - 1;
            } else {
                range = rangeTable->mList;
                lowestRange = NULL;
                for (rangeIndex = 0; rangeIndex < 4; rangeIndex++) {
                    if (range[rangeIndex].mState == MULTIBOOT_CACHE_LOADED) {
                        if (lowestRange == NULL || lowestRange->mSrc > range[rangeIndex].mSrc) {
                            lowestRange = &range[rangeIndex];
                        }
                    }
                }
                if (lowestRange == NULL) {
                    OS_Terminate();
                }
                rangeTable->mLifetime = 2;
                lowestRange->mState = MULTIBOOT_CACHE_LOADING;
                lowestRange->mSrc = readOffset & ~31;
                loadJob->mDataRange = lowestRange;
                loadJob->mDataRangeTable = rangeTable;
                MBi_SetTask((struct WorkerTask *) loadJob, MBi_ReloadCache, NULL, 4);
            }
        }
        return 21;
    }
    return MBi_BlockHeaderEnd(blockInfo.mSize + 6, mbc->mFileInfo[mbc->mCurFileid].mPollbmp, mbc);
}
