#include "code_02007a3c.h"
#include "code_020076c0.h"

void DC_InvalidateRange(void *startAddr, u32 nBytes);
extern SNDSharedWork *SNDi_SharedWork;

u32 SND_GetPlayerStatus(void) {
    DC_InvalidateRange(&SNDi_SharedWork->mPlayerStatus, 4);
    return SNDi_SharedWork->mPlayerStatus;
}

u32 SNDi_GetFinishedCommandTag(void) {
    DC_InvalidateRange(SNDi_SharedWork, 4);
    return SNDi_SharedWork->mFinishCommandTag;
}
