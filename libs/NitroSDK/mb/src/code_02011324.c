#include "code_02011324.h"
#include "multiboot_parent_callback_and_block_info.h"
#include "multiboot_communication.h"
#include "code_0201478c.h"
#include "code_02004850.h"

void MI_CpuFill8(void *dstp, u32 data, u32 size);
void MI_CpuCopy8(const void *srcp, void *dstp, u32 c);
u32 OS_RestoreInterrupts(u32 a);
void MBi_MakeGameInfo(GameInfoEntry *entry, MBGameRegistry *params, void *record);
s32 MBi_IsTaskAvailable(void);
u32 OS_DisableInterrupts(void);
void MBi_InitTaskThread(Unk02011324D *workerQueue, u32 totalSize);
u8 gNextSeqNoFixed;
void MBi_InitTaskInfo(void *a);
void MB_AddGameInfo(GameInfoEntry *a);
const u32 MBi_defaultLoadSegList[3] = { 2, 0, 1 };
void MBi_SetSegmentInfo(SegmentBuffer *source, u32 *kindWord, MbSegmentInfo *range, u32 *nextAddress);

void MBi_ReadSegmentHeader(MBiSegmentHeaderInfo *segmentHeader, u32 offsetStart, u32 offsetEnd, s32 fillFlag) {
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

s32 MB_RegisterFile(u8 *rangeTable, SegmentBuffer *source) {
    DownloadFileEntry *e;
    u8 idx;
    u32 intr;
    u8 i;

    idx = 255;
    intr = OS_DisableInterrupts();
    if (MBi_IsStarted() == 0) {
        OS_RestoreInterrupts(intr);
        return 0;
    }
    if (mbc->mEntryCount + 1 > 16) {
        OS_RestoreInterrupts(intr);
        return 0;
    }
    i = 0;
    do {
        if (mbc->mFileInfo[i].mGameReg == rangeTable) {
            OS_RestoreInterrupts(intr);
            return 0;
        }
        if (mbc->mFileInfo[i].mEntryUsed == 0) {
            idx = i;
            break;
        }
        i++;
    } while (i < 16);
    if (i == 16) {
        OS_RestoreInterrupts(intr);
        return 0;
    }
    mbc->mFileInfo[idx].mGameReg = rangeTable;
    e = &mbc->mFileInfo[idx];
    MBi_MakeDownloadFileInfo(e, source);
    MI_CpuCopy8(rangeTable + 28, e->mUnk_0c4, 32);
    if (MBi_MakeBlockInfoTable(&mbc->mFileInfo[idx].mBlockInfoTable, e) == 0) {
        OS_RestoreInterrupts(intr);
        return 0;
    }
    MBi_MakeGameInfo((struct GameInfoEntry *) (mbc->mFileInfo[idx].mUnk_0e4),
                     (struct MBGameRegistry *) rangeTable, &mbc->mUser);
    mbc->mFileInfo[idx].mFileNo = idx;
    MB_AddGameInfo((struct GameInfoEntry *) (mbc->mFileInfo[idx].mUnk_0e4));
    mbc->mFileInfo[idx].mSeqNoFixed = gNextSeqNoFixed++;
    mbc->mFileInfo[idx].mGameinfoChildBmp = 1;
    mbc->mFileInfo[idx].mSrcAdr = source;
    mbc->mFileInfo[idx].mCacheList = &source->mCacheList;
    mbc->mFileInfo[idx].mCardMapping = source->mCardMapping;
    if (mbc->mFileInfo[idx].mCacheList->mList[3].mState != 0) {
        if (MBi_IsTaskAvailable() == 0) {
            MBi_InitTaskInfo(&mbc->mCurTask);
            MBi_InitTaskThread((struct Unk02011324D *) mbc->mTaskWork, 2048);
        }
    }
    mbc->mFileInfo[idx].mEntryUsed = 1;
    mbc->mEntryCount++;
    OS_RestoreInterrupts(intr);
    return 1;
}

void MBi_MakeDownloadFileInfo(DownloadFileEntry *record, SegmentBuffer *source) {
    u32 *t;
    u32 limit;
    MbSegmentInfo *s;
    s32 i;
    u8 *src;

    limit = 0x022c0000;
    record->mUnk_000 = source->mMainEntryAddress;
    src = source->mAuthCode;
    record->mUnk_004 = source->mSubEntryAddress;
    t = (u32 *) MBi_defaultLoadSegList;
    s = record->mUnk_00c;
    for (i = 0; i < 3; i++) {
        MBi_SetSegmentInfo(source, t, s, &limit);
        s++;
        t++;
    }
    MI_CpuCopy8(src, record->mUnk_03c, 136);
}
