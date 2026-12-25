#include "code_020076c0.h"
#include "code_02005850.h"

extern AlarmCallbackInfo sCallbackTable[8];
extern SNDCommand *sFreeList;
extern u32 sFinishedTag;
SNDCommand *SND_AllocCommand(u32 a0);
extern SNDSharedWork sSharedWork;
extern SNDCommand *sReserveList;
extern s32 sWaitingCommandListQueueWrite;
void InitPXI(void);
void SND_PushCommand(SNDCommand *command);
BOOL SND_FlushCommand(u32 flags);
extern SNDCommand *sFreeListEnd;
extern SNDCommand sCommandArray[256];
extern s32 sWaitingCommandListQueue;
extern SNDCommand *sReserveListEnd;
extern s32 sWaitingCommandListCount;
extern u32 sCurrentTag;
extern SNDSharedWork *SNDi_SharedWork;
void OS_SpinWait(u32 a);
u32 OS_RestoreInterrupts(u32 a);
u32 SNDi_GetFinishedCommandTag(void);
u32 OS_DisableInterrupts(void);
extern SNDCommand *sWaitingCommandListQueueRead[9];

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

// Clears the handler, argument and id of each of the 8 alarm table entries.
void SND_AlarmInit(void) {
    s32 alarmNo;

    for (alarmNo = 0; alarmNo < 8; alarmNo++) {
        sCallbackTable[alarmNo].mFunc = 0;
        sCallbackTable[alarmNo].mArg = 0;
        sCallbackTable[alarmNo].mId = 0;
    }
}

// Raises the id byte of alarm table entry alarmNo and returns it.
u32 SNDi_IncAlarmId(u32 alarmNo) {
    AlarmCallbackInfo *info;
    u32 id;

    info = &sCallbackTable[alarmNo];
    id = info->mId + 1;
    info->mId = id;
    return id;
}

// Calls the handler of the alarm in the low byte of alarmNo when the id byte in the next byte is still the entry's id.
void SNDi_CallAlarmHandler(int alarmNo) {
    AlarmCallbackInfo *info;

    info = &sCallbackTable[alarmNo & 0xff];
    if (((alarmNo >> 8) & 0xff) != info->mId) {
        return;
    }
    if (info->mFunc == 0) {
        return;
    }
    info->mFunc(info->mArg);
}

void SND_CommandInit(void) {
    SNDCommand *command;
    s32 i;

    InitPXI();
    sFreeList = sCommandArray;
    for (i = 0; i < 255; i++) {
        sCommandArray[i].mNext = &sCommandArray[i + 1];
    }
    sCommandArray[255].mNext = NULL;
    sFreeListEnd = &sCommandArray[255];
    sReserveList = NULL;
    sReserveListEnd = NULL;
    sWaitingCommandListCount = 0;
    sWaitingCommandListQueue = 0;
    sWaitingCommandListQueueWrite = 0;
    sCurrentTag = 1;
    sFinishedTag = 0;
    SNDi_SharedWork = &sSharedWork;
    SNDi_InitSharedWork(&sSharedWork);
    command = SND_AllocCommand(1);
    if (command == NULL) {
        return;
    }
    command->mId = 29;
    command->mArg[0] = (u32) SNDi_SharedWork;
    SND_PushCommand(command);
    SND_FlushCommand(1);
}

const SNDCommand *SND_RecvCommandReply(u32 flags) {
    u32 enabled = OS_DisableInterrupts();
    SNDCommand *head;
    SNDCommand *tail;
    s32 i;
    if (flags & 1) {
        while (sFinishedTag == SNDi_GetFinishedCommandTag()) {
            OS_RestoreInterrupts(enabled);
            OS_SpinWait(100);
            enabled = OS_DisableInterrupts();
        }
    } else {
        if (sFinishedTag == SNDi_GetFinishedCommandTag()) {
            OS_RestoreInterrupts(enabled);
            return NULL;
        }
    }
    i = sWaitingCommandListQueue;
    head = sWaitingCommandListQueueRead[i];
    sWaitingCommandListQueue = i + 1;
    if (i + 1 > 8) {
        sWaitingCommandListQueue = 0;
    }
    tail = head;
    if (head->mNext != NULL) {
        do {
            tail = tail->mNext;
        } while (tail->mNext != NULL);
    }
    if (sFreeListEnd != NULL) {
        sFreeListEnd->mNext = head;
    } else {
        sFreeList = head;
    }
    sFreeListEnd = tail;
    sWaitingCommandListCount--;
    sFinishedTag++;
    OS_RestoreInterrupts(enabled);
    return head;
}
