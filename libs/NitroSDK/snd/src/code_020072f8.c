#include "code_020072f8.h"
#include "code_02005850.h"

u32 OS_DisableInterrupts(void);
extern SNDCommand *sReserveListEnd;
u32 OS_RestoreInterrupts(u32 a);
extern SNDCommand *sReserveList;
const SNDCommand *SND_RecvCommandReply(u32 flags);
void OS_SpinWait(u32 a);
extern s32 sWaitingCommandListQueueWrite;
s32 PXI_SendWordByFifo(s32 fifotag, u32 data, BOOL err);
extern SNDCommand *sWaitingCommandListQueueRead[9];
void RequestCommandProc(void);
extern SNDCommand sCommandArray[256];
extern s32 sWaitingCommandListCount;
extern u32 sCurrentTag;
extern u32 sFinishedTag;

void SND_PushCommand(SNDCommand *command) {
    u32 enabled = OS_DisableInterrupts();

    if (sReserveListEnd == NULL) {
        sReserveListEnd = command;
        sReserveList = command;
    } else {
        sReserveListEnd->mNext = command;
        sReserveListEnd = command;
    }
    command->mNext = NULL;
    OS_RestoreInterrupts(enabled);
}

BOOL SND_FlushCommand(u32 flags) {
    u32 enabled = OS_DisableInterrupts();
    if (sReserveList == NULL) {
        OS_RestoreInterrupts(enabled);
        return TRUE;
    }
    if (sWaitingCommandListCount >= 8) {
        if (!(flags & 1)) {
            OS_RestoreInterrupts(enabled);
            return FALSE;
        }
        do {
            SND_RecvCommandReply(1);
        } while (sWaitingCommandListCount >= 8);
    }
    DC_FlushRange(sCommandArray, 0x1800);
    if (PXI_SendWordByFifo(7, (u32) sReserveList, 0) < 0) {
        if (!(flags & 1)) {
            OS_RestoreInterrupts(enabled);
            return FALSE;
        }
        while (PXI_SendWordByFifo(7, (u32) sReserveList, 0) < 0) {
            OS_RestoreInterrupts(enabled);
            OS_SpinWait(100);
            enabled = OS_DisableInterrupts();
        }
    }
    if (flags & 2) {
        RequestCommandProc();
    }
    sWaitingCommandListQueueRead[sWaitingCommandListQueueWrite] = sReserveList;
    sWaitingCommandListQueueWrite++;
    if (sWaitingCommandListQueueWrite > 8) {
        sWaitingCommandListQueueWrite = 0;
    }
    sReserveList = NULL;
    sReserveListEnd = NULL;
    sWaitingCommandListCount++;
    sCurrentTag++;
    OS_RestoreInterrupts(enabled);
    return TRUE;
}

// Returns once the other processor has finished the commands up to tag.
void SND_WaitForCommandProc(u32 tag) {
    if (SND_IsFinishedCommandTag(tag) != 0) {
        return;
    }
    while (SND_RecvCommandReply(0) != NULL) {
    }
    if (SND_IsFinishedCommandTag(tag) != 0) {
        return;
    }
    RequestCommandProc();
    if (SND_IsFinishedCommandTag(tag) != 0) {
        return;
    }
    do {
        SND_RecvCommandReply(1);
    } while (SND_IsFinishedCommandTag(tag) == 0);
}

s32 SND_GetCurrentCommandTag(void) {
    u32 tag;
    u32 enabled = OS_DisableInterrupts();

    if (sReserveList == NULL) {
        tag = sFinishedTag;
    } else {
        tag = sCurrentTag;
    }
    OS_RestoreInterrupts(enabled);
    return tag;
}

BOOL SND_IsFinishedCommandTag(u32 tag) {
    BOOL isFinished;
    u32 enabled = OS_DisableInterrupts();
    u32 finishedTag = sFinishedTag;

    if (tag > finishedTag) {
        if ((tag - finishedTag) < 0x80000000) {
            isFinished = FALSE;
        } else {
            isFinished = TRUE;
        }
    } else {
        isFinished = (finishedTag - tag) < 0x80000000;
    }
    OS_RestoreInterrupts(enabled);
    return isFinished;
}
