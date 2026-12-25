#include "code_02011324.h"
#include "multiboot_communication.h"
#include "code_0201478c.h"
#include "thread_scheduler_2.h"

void MI_CpuFill8(void *dstp, u32 data, u32 size);
void MI_CpuCopy8(const void *srcp, void *dstp, u32 c);
s32 MBi_MakeBlockInfoTable(Unk0200fbc4C *a, Unk0200fbc4D *b);
u32 OS_RestoreInterrupts(u32 a);
void MBi_MakeGameInfo(GameInfoEntry *entry, MBGameRegistry *params, void *record);
s32 MBi_IsTaskAvailable(void);
extern Unk0200ff24 *mbc;
u32 OS_DisableInterrupts(void);
void MBi_InitTaskThread(Unk02011324D *workerQueue, u32 totalSize);
extern u8 gNextSeqNoFixed;
void MBi_InitTaskInfo(void *a);
void MB_AddGameInfo(GameInfoEntry *a);
extern u32 MBi_defaultLoadSegList[];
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
    Unk0200fbc4D *e;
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
        if (mbc->mEntries[i].mUnk_5a4.mUnk_14 == rangeTable) {
            OS_RestoreInterrupts(intr);
            return 0;
        }
        if (mbc->mEntries[i].mUnk_5ca == 0) {
            idx = i;
            break;
        }
        i++;
    } while (i < 16);
    if (i == 16) {
        OS_RestoreInterrupts(intr);
        return 0;
    }
    mbc->mEntries[idx].mUnk_5a4.mUnk_14 = rangeTable;
    e = &mbc->mEntries[idx];
    MBi_MakeDownloadFileInfo(e, source);
    MI_CpuCopy8(rangeTable + 28, e->mUnk_0c4, 32);
    if (MBi_MakeBlockInfoTable(&mbc->mEntries[idx].mUnk_5a4, e) == 0) {
        OS_RestoreInterrupts(intr);
        return 0;
    }
    MBi_MakeGameInfo((struct GameInfoEntry *) (mbc->mEntries[idx].mUnk_0e4),
                     (struct MBGameRegistry *) rangeTable, &mbc->mUnk_1300);
    mbc->mEntries[idx].mUnk_599 = idx;
    MB_AddGameInfo((struct GameInfoEntry *) (mbc->mEntries[idx].mUnk_0e4));
    mbc->mEntries[idx].mUnk_597 = gNextSeqNoFixed++;
    mbc->mEntries[idx].mUnk_5c6 = 1;
    mbc->mEntries[idx].mUnk_5a4.mUnk_18 = source;
    mbc->mEntries[idx].mUnk_5cc = &source->mCacheList;
    mbc->mEntries[idx].mUnk_5d0 = source->mCardMapping;
    if (mbc->mEntries[idx].mUnk_5cc->mUnk_30[3].mState != 0) {
        if (MBi_IsTaskAvailable() == 0) {
            MBi_InitTaskInfo(&mbc->mTaskInfo);
            MBi_InitTaskThread((struct Unk02011324D *) mbc->mTaskThreadBuffer, 2048);
        }
    }
    mbc->mEntries[idx].mUnk_5ca = 1;
    mbc->mEntryCount++;
    OS_RestoreInterrupts(intr);
    return 1;
}

void MBi_MakeDownloadFileInfo(Unk0200fbc4D *record, SegmentBuffer *source) {
    u32 *t;
    u32 limit;
    MbSegmentInfo *s;
    s32 i;
    u8 *src;

    limit = 0x022c0000;
    record->mUnk_000 = source->mMainEntryAddress;
    src = source->mAuthCode;
    record->mUnk_004 = source->mSubEntryAddress;
    t = MBi_defaultLoadSegList;
    s = record->mUnk_00c;
    for (i = 0; i < 3; i++) {
        MBi_SetSegmentInfo(source, t, s, &limit);
        s++;
        t++;
    }
    MI_CpuCopy8(src, record->mUnk_03c, 136);
}
