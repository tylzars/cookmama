#pragma once

#include "types.h"

typedef struct MICWork {
    /* 00 */ vu32 mLock;
    /* 04 */ void (*mCallback)(u32, u32);
    /* 08 */ u32 mCallbackArg;
    /* 0c */ u32 mCommonResult;
    /* 10 */ void (*mFull)(u32, u32);
    /* 14 */ u32 mFullArg;
    /* 18 */ u16 *mDstBuf;
} MICWork;

void MicGetResultCallback(u32 result, u32 arg);
BOOL MicStopAutoSampling(void);
BOOL MicStartAutoSampling(void *buf, u32 size, u32 span, u8 flags);

extern MICWork micWork;
