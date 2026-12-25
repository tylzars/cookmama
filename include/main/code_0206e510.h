#pragma once

#include "types.h"
#include "power_management_commands.h"

struct Unk02113978 {
    /* 00 */ s32 mUnk_00;
    /* 04 */ struct Unk0202e6ac *mUnk_04;
    /* 08 */ s32 mUnk_08;
    /* 0c */ s32 mUnk_0c;
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 mUnk_14;
    /* 18 */ s32 mUnk_18;
};

extern s8 gMicSample;
extern struct Unk0202e6ac *gMicSampleBuffer;
extern s32 gMicWaitFrames;
extern PMSleepCallbackInfo gMicSleepCallbackInfo;
extern struct Unk02113978 gMicAutoParam;

void InitMic(void);
void ResetMicWaitFrames(void);
void StartMicSampling(void);
void StopMicSampling(void);
void UpdateMicSample(void);
s32 GetMicSample(void);
void StartMicTask(void);
