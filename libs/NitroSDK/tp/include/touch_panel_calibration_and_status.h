#pragma once

#include "registers.h"

// Status byte of a reply about the touch panel.
enum {
    TOUCH_REPLY_STATUS_SUCCESS = 0,
    TOUCH_REPLY_STATUS_INVALID_PARAMETER = 2,
    TOUCH_REPLY_STATUS_ILLEGAL_STATUS = 3,
    TOUCH_REPLY_STATUS_EXCLUSIVE = 4,
};

// TouchPanelState.mState while automatic sampling runs, and the mErrorFlags and mBusyFlags bit of its start request.
#define TOUCH_STATE_AUTO_SAMPLING 2
#define TOUCH_FLAG_AUTO_ON (1 << TP_REQUEST_COMMAND_AUTO_ON)

// Bits of TPData.mValidity: which coordinates are not to be trusted.
#define TOUCH_VALIDITY_INVALID_X 1
#define TOUCH_VALIDITY_INVALID_Y 2
#define TOUCH_VALIDITY_INVALID 3

// The last pixel of the touch screen.
#define TOUCH_SCREEN_MAX_X 255
#define TOUCH_SCREEN_MAX_Y 191

typedef struct TPData {
    /* 00 */ u16 mX;
    /* 02 */ u16 mY;
    /* 04 */ u16 mTouch;
    /* 06 */ u16 mValidity;
} TPData;

typedef struct TPiCalibrateParam {
    /* 00 */ s32 mX0;
    /* 04 */ s32 mXDotSize;
    /* 08 */ s32 mXDotSizeInv;
    /* 0c */ s32 mY0;
    /* 10 */ s32 mYDotSize;
    /* 14 */ s32 mYDotSizeInv;
} TPiCalibrateParam;

typedef enum TPRequestCommand {
    TP_REQUEST_COMMAND_SAMPLING = 0,
    TP_REQUEST_COMMAND_AUTO_ON = 1,
    TP_REQUEST_COMMAND_AUTO_OFF = 2,
    TP_REQUEST_COMMAND_SET_STABILITY = 3,
    TP_REQUEST_COMMAND_AUTO_SAMPLING = 0x10
} TPRequestCommand;

// result is a TPRequestResult and index the ring position, both passed as bytes.
typedef void (*TPRecvCallback)(TPRequestCommand command, u8 result, u8 index);

// The touch panel channel: mCallback, mRawSample, the automatic sample ring (mAutoSampleBuffer with its count and
// index) and mFrequence, mCalibration with mCalibrated, mState, and the error and busy flags.
typedef struct TouchPanelState {
    // Called when a request finishes or a sample arrives; 0 for none.
    /* 00 */ TPRecvCallback mCallback;
    // The unconverted sample of the last single-sample request.
    /* 04 */ TPData mRawSample;
    // Ring position of the newest automatic sample; wraps at mAutoSampleBufferCount.
    /* 0c */ u16 mAutoSampleIndex;
    // The frequency argument of the last automatic sampling start.
    /* 0e */ u16 mFrequence;
    // The ring the automatic sampling writes into (the caller's array of TPData); 0 until a start request.
    /* 10 */ TPData *mAutoSampleBuffer;
    // Number of entries in mAutoSampleBuffer.
    /* 14 */ u16 mAutoSampleBufferCount;
    /* 16 */ u8 mUnk_16[2];
    // The stored calibration; used only while mCalibrated is set.
    /* 18 */ TPiCalibrateParam mCalibration;
    /* 30 */ u16 mCalibrated;
    // Panel state (TPState): ready, or automatic sampling running.
    /* 32 */ vu16 mState;
    // One bit per request (1 single sample, 2 start, 4 stop): set when the command word is refused or the reply is an
    // error, cleared when the request is sent.
    /* 34 */ vu16 mErrorFlags;
    // One bit per request, set when the request is sent and cleared by its reply.
    /* 36 */ vu16 mBusyFlags;
} TouchPanelState;

typedef struct TPCalibrateParam {
    /* 00 */ s16 mX0;
    /* 02 */ s16 mY0;
    /* 04 */ s16 mXDotSize;
    /* 06 */ s16 mYDotSize;
} TPCalibrateParam;

u32 TP_CheckError(u32 commandFlgs);
void TP_WaitBusy(u32 commandFlgs);
void TP_GetCalibratedPoint(TPData *disp, const TPData *raw);
u32 TP_CalcCalibrateParam(TPCalibrateParam *calibrate, u16 rawX1, u16 rawY1, u16 dx1, u16 dy1, u16 rawX2, u16 rawY2,
                          u16 dx2, u16 dy2);
