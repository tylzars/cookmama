#pragma once

#include "types.h"
#include "power_management_commands.h"

struct MicParamView {
    /* 00 */ s32 mType;
    /* 04 */ struct MemoryBlock *mBuffer;
    /* 08 */ s32 mSize;
    /* 0c */ s32 mRate;
    /* 10 */ s32 mLoopEnable;
    /* 14 */ s32 mFullCallback;
    /* 18 */ s32 mUnk_18;
};

extern s8 gMicSample;
extern struct MemoryBlock *gMicSampleBuffer;
extern s32 gMicWaitFrames;
extern PMSleepCallbackInfo gMicSleepCallbackInfo;
extern struct MicParamView gMicAutoParam;

void InitMic(void);
void ResetMicWaitFrames(void *arg);
void StartMicSampling(void);
void StopMicSampling(void);
void UpdateMicSample(void);
s32 GetMicSample(void);
void StartMicTask(void);
