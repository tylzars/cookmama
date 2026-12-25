#pragma once

#include "types.h"
#include "touch_panel_calibration_and_sampling.h"

typedef struct TouchCalibration {
    /* 00 */ s32 mX0;
    /* 04 */ s32 mXDotSize;
    /* 08 */ s32 mXDotSizeInverse;
    /* 0c */ s32 mY0;
    /* 10 */ s32 mYDotSize;
    /* 14 */ s32 mYDotSizeInverse;
} TouchCalibration;

typedef struct TouchPanelSamplingState {
    /* 00 */ void (*mCallback)(u32, u32, u32);
    /* 04 */ u16 mX;
    /* 06 */ u16 mY;
    /* 08 */ u16 mTouch;
    /* 0a */ u16 mValidity;
    /* 0c */ u16 mSampleIndex;
    /* 0e */ u16 mFrequence;
    /* 10 */ TPData *mSamplingBuffer;
    /* 14 */ u16 mBufferSize;
    /* 16 */ u8 mUnk_16[2];
    /* 18 */ TouchCalibration mCalibration;
    /* 30 */ u16 mCalibrationSet;
    /* 32 */ vu16 mUnk_32;
    /* 34 */ vu16 mErrorFlags;
    /* 36 */ vu16 mBusyFlags;
} TouchPanelSamplingState;

void TP_RequestAutoSamplingStartAsync(u32 vcount, u16 frequence, TPData *samplingBufs, u32 bufSize);
