#include "thread_scheduler.h"
#include "terminate_by_endless_halt.h"
#include "file_path_and_open_close_commands.h"
#include "child_id_validity_check.h"
#include "multiboot_file_register_and_segment_copy.h"
#include "integer_divide_and_remainder.h"
#include "multiboot_parent_callback_and_block_info.h"

void MBi_SetSegmentInfo(SegmentBuffer *source, u32 *kindWord, MbSegmentInfo *range, u32 *nextAddress) {
    u32 *pair;
    s32 outOfBounds;
    s32 useNextAddress;
    u32 end;
    u32 address;
    u32 size;

    switch (*kindWord) {
        case MULTIBOOT_SEGMENT_MAIN_RAM:
            pair = source->mMainRamRange;
            if (pair[0] >= 0x02000000 && pair[0] < 0x022c0000 && pair[0] + pair[1] <= 0x022c0000) {
                range->mSize = pair[1];
                range->mLoadAddr = pair[0];
                range->mRecvAddr = range->mLoadAddr;
                range->mTarget = 0;
                return;
            }
            OS_Terminate();
            return;
        case MULTIBOOT_SEGMENT_SUB_RAM:
            pair = source->mSubRamRange;
            address = pair[0];
            size = pair[1];
            outOfBounds = 0;
            useNextAddress = 0;
            end = address + size;
            if (address >= 0x02000000 && address < 0x023fe800) {
                if (end > 0x02300000) {
                    if (end < 0x023fe800 && size <= 0x40000) {
                        useNextAddress = 1;
                    } else {
                        outOfBounds = 1;
                    }
                }
            } else if (address >= 0x037f8000 && address < 0x0380f000) {
                if (end <= 0x0380f000) {
                    useNextAddress = 1;
                } else {
                    outOfBounds = 1;
                }
            } else {
                outOfBounds = 1;
            }
            if (outOfBounds == 1) {
                OS_Terminate();
            }
            range->mSize = pair[1];
            range->mLoadAddr = pair[0];
            if (useNextAddress == 0) {
                range->mRecvAddr = range->mLoadAddr;
            } else {
                range->mRecvAddr = *nextAddress;
                *nextAddress = *nextAddress + range->mSize;
            }
            range->mTarget = 1;
            return;
        case MULTIBOOT_SEGMENT_HEADER_AREA:
            range->mSize = 352;
            range->mLoadAddr = MULTIBOOT_HEADER_AREA_ADDRESS;
            range->mRecvAddr = range->mLoadAddr;
            range->mTarget = 0;
            return;
    }
}

BOOL MBi_MakeBlockInfoTable(DownloadBlockTable *chunkTable, DownloadFileEntry *record) {
    u16 *chunkStarts;
    u8 rangeIndex;
    u32 byteCount;
    u8 segmentIndex;
    MbSegmentInfo *range;
    u16 nextChunk;
    chunkStarts = chunkTable->mChunkStarts;
    byteCount = 0;
    if (record == NULL) {
        return FALSE;
    }
    rangeIndex = 0;
    do {
        chunkTable->mRangeOffsets[rangeIndex] = byteCount;
        byteCount += record->mSeg[rangeIndex].mSize;
        rangeIndex++;
    } while (rangeIndex < 3);
    chunkStarts[0] = 0;
    segmentIndex = 0;
    do {
        range = &record->mSeg[segmentIndex];
        nextChunk = chunkStarts[segmentIndex] +
                    (u16) _u32_div_f((byteCount = range->mSize) + GetChildUser_inline(mbc) - 1, mbc->mBlockSizeMax);
        if (IsAbleToLoad(segmentIndex, range->mLoadAddr, byteCount) == 0) {
            return FALSE;
        }
        if (segmentIndex < 2) {
            chunkStarts[segmentIndex + 1] = nextChunk;
        } else {
            chunkTable->mChunkTotal = nextChunk;
        }
        segmentIndex = segmentIndex + 1;
        segmentIndex = (u8) segmentIndex;
    } while (segmentIndex < 3);
    return TRUE;
}

BOOL MBi_get_blockinfo(MultibootBlockInfo *result, DownloadBlockTable *chunkTable, u32 chunk,
                       DownloadFileEntry *record) {
    s8 rangeIndex;
    u32 offset;
    u32 chunkInRange;
    MbSegmentInfo *range;

    if (chunk >= chunkTable->mChunkTotal) {
        return FALSE;
    }
    rangeIndex = 2;
    do {
        if (chunk >= chunkTable->mChunkStarts[rangeIndex]) {
            break;
        }
        rangeIndex = rangeIndex - 1;
    } while (rangeIndex >= 0);
    if (rangeIndex < 0) {
        return FALSE;
    }
    chunkInRange = chunk - chunkTable->mChunkStarts[rangeIndex];
    offset = chunkInRange * mbc->mBlockSizeMax;
    range = &record->mSeg[rangeIndex];
    result->mSize = range->mSize - offset;
    if (result->mSize > mbc->mBlockSizeMax) {
        result->mSize = mbc->mBlockSizeMax;
    }
    result->mOffset = offset + chunkTable->mRangeOffsets[rangeIndex];
    result->mChildAddress = offset + range->mRecvAddr;
    result->mSegmentNo = rangeIndex;
    return TRUE;
}

BOOL MBi_IsAbleToRecv(s32 rangeIndex, u32 address, u32 size) {
    switch (MBi_defaultLoadSegList[rangeIndex]) {
        case MULTIBOOT_SEGMENT_HEADER_AREA:
            if (address >= 0x027ffe00 && address + size <= 0x027fff60) {
                return TRUE;
            }
            break;
        case MULTIBOOT_SEGMENT_MAIN_RAM:
            if (address >= 0x02000000 && address + size <= 0x022c0000) {
                return TRUE;
            }
            break;
        case MULTIBOOT_SEGMENT_SUB_RAM:
            if (address >= 0x022c0000 && address + size <= 0x02300000) {
                return TRUE;
            }
            if (address >= 0x02000000 && address + size <= 0x02300000) {
                return TRUE;
            }
            break;
        default:
            return FALSE;
    }
    return FALSE;
}

s32 IsAbleToLoad(s32 rangeIndex, u32 address, u32 size) {
    u32 end;

    switch (MBi_defaultLoadSegList[rangeIndex]) {
        case MULTIBOOT_SEGMENT_MAIN_RAM:
        case MULTIBOOT_SEGMENT_HEADER_AREA:
            return MBi_IsAbleToRecv(rangeIndex, address, size);
        case MULTIBOOT_SEGMENT_SUB_RAM:
            if (address >= 0x02000000 && address < 0x023fe800) {
                end = address + size;
                if (address < 0x02300000) {
                    if (end > 0x02300000) {
                        return 0;
                    }
                }
                if (end <= 0x02300000) {
                    return 1;
                }
                if (end < 0x023fe800) {
                    if (size <= 262144) {
                        return 1;
                    }
                }
                return 0;
            }
            if (address >= 0x037f8000 && address < 0x0380f000) {
                end = address + size;
                if (end <= 0x0380f000) {
                    return 1;
                }
                return 0;
            }
            break;
        default:
            return 0;
    }
    return 0;
}

void MB_CommSetParentStateCallback(void (*parentStateCallback)(s32, s32, s32)) {
    u32 enabled;

    enabled = OS_DisableInterrupts();
    mbc->mParentCallback = parentStateCallback;
    OS_RestoreInterrupts(enabled);
}

u8 *MB_CommGetChildUser(s32 child) {
    u32 savedInterrupts;

    savedInterrupts = OS_DisableInterrupts();
    if (mbc != NULL) {
        if (IsChildAidValid(child) != 0) {
            MI_CpuCopy8(&mbc->mChildUser[child - 1], mbc->mChildUserBuf, 22);
            OS_RestoreInterrupts(savedInterrupts);
            return mbc->mChildUserBuf;
        }
    }
    OS_RestoreInterrupts(savedInterrupts);
    return NULL;
}
