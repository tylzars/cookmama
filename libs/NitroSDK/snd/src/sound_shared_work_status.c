#include "sound_shared_work_status.h"
#include "sound_command_queue.h"
#include "data_cache_flush.h"

void DC_InvalidateRange(void *startAddr, u32 nBytes);
SNDSharedWork *SNDi_SharedWork;

u32 SND_GetPlayerStatus(void) {
    DC_InvalidateRange(&SNDi_SharedWork->mPlayerStatus, 4);
    return SNDi_SharedWork->mPlayerStatus;
}

u32 SNDi_GetFinishedCommandTag(void) {
    DC_InvalidateRange(SNDi_SharedWork, 4);
    return SNDi_SharedWork->mFinishCommandTag;
}

// Clears the status words, the tick counters and sets every variable to -1, then writes the area back to memory.
void SNDi_InitSharedWork(SNDSharedWork *work) {
    s32 playerNo;
    s32 variableNo;

    work->mPlayerStatus = 0;
    work->mChannelStatus = 0;
    work->mCaptureStatus = 0;
    work->mFinishCommandTag = 0;
    for (playerNo = 0; playerNo < 16; playerNo++) {
        work->mPlayer[playerNo].mTickCounter = 0;
        for (variableNo = 0; variableNo < 16; variableNo++) {
            work->mPlayer[playerNo].mVariable[variableNo] = -1;
        }
    }
    for (variableNo = 0; variableNo < 16; variableNo++) {
        work->mGlobalVariable[variableNo] = -1;
    }
    DC_FlushRange(work, 0x280);
}
