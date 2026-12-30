#pragma once

#include "types.h"

// Values of MICAutoParam.mType: the form of the samples.
enum {
    MICROPHONE_SAMPLE_UNSIGNED_8BIT = 0,
    MICROPHONE_SAMPLE_UNSIGNED_12BIT = 1,
    MICROPHONE_SAMPLE_SIGNED_8BIT = 2,
    MICROPHONE_SAMPLE_SIGNED_12BIT = 3,
    MICROPHONE_SAMPLE_UNSIGNED_12BIT_UNFILTERED = 4,
    MICROPHONE_SAMPLE_SIGNED_12BIT_UNFILTERED = 5,
};

// Status byte of a reply about the microphone.
enum {
    MICROPHONE_REPLY_STATUS_SUCCESS = 0,
    MICROPHONE_REPLY_STATUS_INVALID_COMMAND = 1,
    MICROPHONE_REPLY_STATUS_ILLEGAL_PARAMETER = 2,
    MICROPHONE_REPLY_STATUS_ILLEGAL_STATUS = 3,
    MICROPHONE_REPLY_STATUS_BUSY = 4,
};

typedef struct MICAutoParam {
    /* 00 */ u32 mType;
    /* 04 */ void *mBuffer;
    /* 08 */ u32 mSize;
    /* 0c */ u32 mRate;
    /* 10 */ u32 mLoopEnable;
    /* 14 */ void (*mFullCallback)(u32, u32);
    /* 18 */ u32 mFullArg;
} MICAutoParam;

u32 MIC_StopAutoSampling(void);
u32 MIC_StopAutoSamplingAsync(void (*callback)(u32, u32), u32 arg);
u32 MIC_StartAutoSampling(MICAutoParam *param);
u32 MIC_StartAutoSamplingAsync(MICAutoParam *param, void (*callback)(u32, u32), u32 arg);
void MIC_Init(void);
