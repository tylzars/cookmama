#include "multiboot_download_file_info_send.h"
#include "multiboot_parent_events_and_receive.h"
#include "multiboot_communication.h"
#include "multiboot_request_data_pieces.h"

u8 prev_fid = 0xff;
void MI_CpuCopy8(const void *srcp, void *dstp, u32 size);
u8 *MBi_MakeParentSendBuffer(MBCommParentBlockHeader *message, u8 *output);
s32 MBi_BlockHeaderEnd(s32 size, u16 childMask, void *data);
void MI_CpuFill8(void *dstp, u32 data, u32 size);

s32 MBi_CommParentSendDLFileInfo(void) {
    u8 requestCounts[16];
    MBCommParentBlockHeader message;
    u16 aid;
    u8 searchCount;
    u8 fid;
    s8 candidateFile;
    u16 childMask;
    void *sendBlock;

    childMask = 0;
    candidateFile = -1;
    MI_CpuFill8(requestCounts, 0, 16);
    for (aid = 1; aid <= 15; aid++) {
        if (mbc->mPCommState[aid - 1] == 5) {
            requestCounts[mbc->mChildEntryIndex[aid - 1]]++;
        }
    }
    fid = prev_fid;
    for (searchCount = 0; searchCount < 16; searchCount++) {
        fid = (fid + 1) % 16;
        if (mbc->mFileInfo[fid].mEntryUsed != 0) {
            if (requestCounts[fid] != 0) {
                candidateFile = fid;
                break;
            }
        }
    }
    if (candidateFile == -1) {
        return 21;
    }
    prev_fid = candidateFile;
    for (aid = 1; aid <= 15; aid++) {
        if (mbc->mPCommState[aid - 1] == 5) {
            if (candidateFile == mbc->mChildEntryIndex[aid - 1]) {
                childMask = childMask | (1 << aid);
            }
        }
    }
    message.mType = 3;
    message.mFid = candidateFile;
    sendBlock = MBi_MakeParentSendBuffer(&message, (u8 *) mbc);
    if (sendBlock != NULL) {
        MI_CpuCopy8(&mbc->mFileInfo[candidateFile], sendBlock, 228);
    }
    return MBi_BlockHeaderEnd(234, childMask, mbc);
}
