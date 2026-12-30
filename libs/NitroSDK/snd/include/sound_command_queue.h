#pragma once

#include "registers.h"
#include "sound_command_requests.h"

BOOL IsCommandAvailable(void);
SNDCommand *AllocCommand(void);
void RequestCommandProc(void);
void InitPXI(void);
void PxiFifoCallback(u32 tag, u32 data);
s32 SND_CountWaitingCommand(void);

extern SNDCommand *sFreeList;
extern SNDCommand *sReserveList;

s32 SND_CountReservedCommand(void);
s32 SND_CountFreeCommand(void);

#define SND_FIFO_TAG 7
#define SND_PXI_PROC 1
#define SND_COMMAND_POOL_SIZE 256
#define SND_COMMAND_RING_SIZE 9
#define SND_COMMAND_MAX_IN_FLIGHT 8

BOOL SND_IsFinishedCommandTag(u32 tag);
s32 SND_GetCurrentCommandTag(void);
void SND_WaitForCommandProc(u32 tag);
BOOL SND_FlushCommand(u32 flags);
void SND_PushCommand(SNDCommand *command);

SNDCommand *SND_AllocCommand(u32 flags);

typedef void (*SNDAlarmHandler)(void *);

typedef struct SoundSharedPlayer {
    /* 00 */ s16 mVariable[16];
    /* 20 */ u32 mTickCounter;
} SoundSharedPlayer;

// The work area shared with the other processor: mFinishCommandTag, mPlayerStatus, mChannelStatus, mCaptureStatus,
// mPlayer with a tick counter and variables each, and mGlobalVariable.
typedef struct SNDSharedWork {
    /* 000 */ u32 mFinishCommandTag;
    /* 004 */ u32 mPlayerStatus;
    /* 008 */ u16 mChannelStatus;
    /* 00a */ u16 mCaptureStatus;
    /* 00c */ u8 mPadding[0x14];
    /* 020 */ SoundSharedPlayer mPlayer[16];
    /* 260 */ s16 mGlobalVariable[16];
} SNDSharedWork;

typedef struct AlarmCallbackInfo {
    /* 00 */ SNDAlarmHandler mFunc;
    /* 04 */ void *mArg;
    /* 08 */ u8 mId;
} AlarmCallbackInfo;

const SNDCommand *SND_RecvCommandReply(u32 flags);
void SND_CommandInit(void);
void SNDi_CallAlarmHandler(int alarmNo);
u32 SNDi_IncAlarmId(u32 alarmNo);
void SND_AlarmInit(void);
void SNDi_InitSharedWork(SNDSharedWork *work);
