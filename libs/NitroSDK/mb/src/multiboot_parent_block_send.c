#include "multiboot_parent_block_send.h"
#include "halfword_copy_clear_and_dma_transfers.h"
#include "multiboot_communication.h"

s32 MBi_CommParentSendDLFileInfo(void);
s32 MBi_CommParentSendMsg(u32 messageKind, u16 childMask);
s32 MBi_CommParentSendBlock(void);
u32 gNextSendBlockSetMask;

s32 MBi_CommParentSendData(void) {
    u16 childMasks[5];
    u16 childNo;
    MB_CommPWork *work;
    s32 result;

    MIi_CpuClear16(0, childMasks, 10);
    work = mbc;
    for (childNo = 1; childNo <= 15; childNo++) {
        switch (work->mPCommState[childNo - 1]) {
            case 2:
                childMasks[0] |= 1 << childNo;
                break;
            case 5:
                childMasks[1] |= 1 << childNo;
                break;
            case 4:
                childMasks[2] |= 1 << childNo;
                break;
            case 8:
                childMasks[3] |= 1 << childNo;
                break;
            case 11:
                childMasks[4] |= 1 << childNo;
                break;
        }
    }
    if (childMasks[3] != 0) {
        result = MBi_CommParentSendMsg(5, childMasks[3]);
    } else if (childMasks[0] != 0) {
        result = MBi_CommParentSendMsg(1, childMasks[0]);
    } else if (childMasks[4] != 0) {
        result = MBi_CommParentSendMsg(6, childMasks[4]);
    } else if (childMasks[2] != 0) {
        result = MBi_CommParentSendMsg(2, childMasks[2]);
    } else if (childMasks[1] != 0) {
        result = MBi_CommParentSendDLFileInfo();
    } else {
        result = MBi_CommParentSendBlock();
    }
    if (result != 21) {
        return result;
    }
    return MBi_CommParentSendMsg(0, 0xffff);
}

void MBi_calc_sendblock(u32 entryIndex) {
    u16 rangeStart;
    u16 current;
    MB_CommPWork *entry;

    if (!(gNextSendBlockSetMask & (1 << entryIndex))) {
        return;
    }
    entry = (MB_CommPWork *) ((u8 *) mbc + entryIndex * 0x5d4);
    if (entry->mFileInfo[0].mEntryUsed == 0) {
        return;
    }
    if (entry->mFileInfo[0].mPollbmp == 0) {
        return;
    }
    current = entry->mFileInfo[0].mCurrentb;
    rangeStart = entry->mFileInfo[0].mNextb;
    if (rangeStart <= current) {
        if (current <= rangeStart + 2) {
            entry->mFileInfo[0].mCurrentb = current + 1;
            return;
        }
    }
    entry->mFileInfo[0].mCurrentb = rangeStart;
}

u32 MBi_calc_nextsendblock(u32 first, u32 second) {
    if (second <= first) {
        second = first;
    }
    return second;
}
