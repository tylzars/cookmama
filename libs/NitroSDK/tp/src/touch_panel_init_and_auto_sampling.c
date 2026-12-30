#include "thread_scheduler.h"
#include "touch_panel_init_and_auto_sampling.h"
#include "terminate_by_endless_halt.h"
#include "arm_fifo_init.h"
#include "arm_fifo_messaging.h"
#include "archive_lookup_by_name.h"

u16 gTouchPanelInitialized;

void TPi_TpCallback(u32 tag, u32 data, BOOL err) {
    u32 command;
    u32 result;
    u16 halfData;
    SPITpData touchData;
    SPITpData bufferedData;
    TPData *sample;

    halfData = data;
    command = (u32) ((halfData & 0x7f00) << 8) >> 16;
    if (err != 0) {
        gTouchPanelState.mErrorFlags |= 1 << command;
        if (gTouchPanelState.mCallback != 0) {
            gTouchPanelState.mCallback(command, 4, 0);
        }
        return;
    }
    if (command == 0x10) {
        gTouchPanelState.mAutoSampleIndex++;
        if (gTouchPanelState.mAutoSampleIndex >= gTouchPanelState.mAutoSampleBufferCount) {
            gTouchPanelState.mAutoSampleIndex = 0;
        }
        touchData.halfs[0] = SYSTEM_WORK_PTR->mTouchPanel[0];
        sample = &gTouchPanelState.mAutoSampleBuffer[gTouchPanelState.mAutoSampleIndex];
        touchData.halfs[1] = SYSTEM_WORK_PTR->mTouchPanel[1];
        sample->mX = touchData.e.mX;
        sample->mY = touchData.e.mY;
        sample->mTouch = (u8) touchData.e.mTouch;
        sample->mValidity = (u8) touchData.e.mValidity;
        if (gTouchPanelState.mCallback != 0) {
            gTouchPanelState.mCallback(command, 0, (u8) gTouchPanelState.mAutoSampleIndex);
        }
        return;
    }
    if ((data & 0x1000000) == 0) {
        return;
    }
    switch (halfData & 0xff) {
        case TOUCH_REPLY_STATUS_SUCCESS:
            switch (command) {
                case TP_REQUEST_COMMAND_SAMPLING:
                    bufferedData.halfs[0] = SYSTEM_WORK_PTR->mTouchPanel[0];
                    bufferedData.halfs[1] = SYSTEM_WORK_PTR->mTouchPanel[1];
                    gTouchPanelState.mState = 0;
                    gTouchPanelState.mRawSample.mX = bufferedData.e.mX;
                    gTouchPanelState.mRawSample.mY = bufferedData.e.mY;
                    gTouchPanelState.mRawSample.mTouch = (u8) bufferedData.e.mTouch;
                    gTouchPanelState.mRawSample.mValidity = (u8) bufferedData.e.mValidity;
                    break;
                case TP_REQUEST_COMMAND_AUTO_ON:
                    gTouchPanelState.mState = TOUCH_STATE_AUTO_SAMPLING;
                    break;
                case TP_REQUEST_COMMAND_AUTO_OFF:
                    gTouchPanelState.mState = 0;
                    break;
            }
            gTouchPanelState.mBusyFlags &= ~(1 << command);
            if (gTouchPanelState.mCallback != 0) {
                gTouchPanelState.mCallback(command, 0, 0);
            }
            break;
        case TOUCH_REPLY_STATUS_EXCLUSIVE:
            result = 3;
            goto reportError;
        case TOUCH_REPLY_STATUS_INVALID_PARAMETER:
            result = 1;
            goto reportError;
        case TOUCH_REPLY_STATUS_ILLEGAL_STATUS:
            result = 2;
        reportError:
            gTouchPanelState.mErrorFlags |= 1 << command;
            gTouchPanelState.mBusyFlags &= ~(1 << command);
            if (gTouchPanelState.mCallback != 0) {
                gTouchPanelState.mCallback(command, (u8) result, 0);
            }
            break;
        default:
            OS_Terminate();
            break;
    }
}

void TP_Init(void) {
    if (gTouchPanelInitialized != 0) {
        return;
    }
    gTouchPanelInitialized = 1;
    PXI_Init();
    gTouchPanelState.mState = 0;
    gTouchPanelState.mBusyFlags = 0;
    gTouchPanelState.mAutoSampleIndex = 0;
    gTouchPanelState.mCallback = 0;
    gTouchPanelState.mAutoSampleBuffer = 0;
    gTouchPanelState.mCalibrated = 0;
    gTouchPanelState.mErrorFlags = 0;
    while (PXI_IsCallbackReady(6, 1) == 0) {
    }
    PXI_SetFifoRecvCallback(6, TPi_TpCallback);
}

// Computes the calibration from the values stored in the shared block; zeroes it when there are none or they are
// refused.
BOOL TP_GetUserInfo(TPCalibrateParam *calibrate) {
    NvramUserInfo *info = &SYSTEM_WORK->mNvramUserInfo;
    u16 rawX1;
    u16 rawY1;
    u16 rawX2;
    u16 rawY2;
    u16 dx1;
    u16 dy1;
    u16 dx2;
    u16 dy2;

    rawX1 = info->mRawX1;
    rawY1 = info->mRawY1;
    dx1 = info->mDx1;
    dy1 = info->mDy1;
    rawX2 = info->mRawX2;
    rawY2 = info->mRawY2;
    dx2 = info->mDx2;
    dy2 = info->mDy2;
    if ((rawX1 == 0 && rawX2 == 0 && rawY1 == 0 && rawY2 == 0) ||
        TP_CalcCalibrateParam(calibrate, rawX1, rawY1, dx1, dy1, rawX2, rawY2, dx2, dy2) != 0) {
        calibrate->mX0 = 0;
        calibrate->mY0 = 0;
        calibrate->mXDotSize = 0;
        calibrate->mYDotSize = 0;
        return TRUE;
    }
    return TRUE;
}

void TP_SetCalibrateParam(const TPCalibrateParam *param) {
    OSIntrMode enabled;
    u32 xDotSize;
    u32 yDotSize;

    if (param == 0) {
        gTouchPanelState.mCalibrated = 0;
        return;
    }
    enabled = OS_DisableInterrupts();
    xDotSize = param->mXDotSize;
    if (xDotSize != 0) {
        reg_CP_DIVCNT = 0;
        reg_CP_DIV_NUMER_L = 0x10000000;
        reg_CP_DIV_DENOM = xDotSize;
        gTouchPanelState.mCalibration.mX0 = param->mX0;
        gTouchPanelState.mCalibration.mXDotSize = param->mXDotSize;
        while (reg_CP_DIVCNT & REG_CP_DIVCNT_BUSY_MASK) {
        }
        gTouchPanelState.mCalibration.mXDotSizeInv = reg_CP_DIV_RESULT_L;
    } else {
        gTouchPanelState.mCalibration.mX0 = 0;
        gTouchPanelState.mCalibration.mXDotSize = 0;
        gTouchPanelState.mCalibration.mXDotSizeInv = 0;
    }
    yDotSize = param->mYDotSize;
    if (yDotSize != 0) {
        reg_CP_DIVCNT = 0;
        reg_CP_DIV_NUMER_L = 0x10000000;
        reg_CP_DIV_DENOM = yDotSize;
        gTouchPanelState.mCalibration.mY0 = param->mY0;
        gTouchPanelState.mCalibration.mYDotSize = param->mYDotSize;
        while (reg_CP_DIVCNT & REG_CP_DIVCNT_BUSY_MASK) {
        }
        gTouchPanelState.mCalibration.mYDotSizeInv = reg_CP_DIV_RESULT_L;
    } else {
        gTouchPanelState.mCalibration.mY0 = 0;
        gTouchPanelState.mCalibration.mYDotSize = 0;
        gTouchPanelState.mCalibration.mYDotSizeInv = 0;
    }
    OS_RestoreInterrupts(enabled);
    gTouchPanelState.mCalibrated = 1;
}

void TP_RequestAutoSamplingStartAsync(u32 vcount, u16 frequence, TPData *samplingBufs, u32 bufSize) {
    OSIntrMode enabled;
    u32 isSent;
    u32 index;

    gTouchPanelState.mAutoSampleBuffer = samplingBufs;
    gTouchPanelState.mAutoSampleIndex = 0;
    gTouchPanelState.mFrequence = frequence;
    gTouchPanelState.mAutoSampleBufferCount = bufSize;
    for (index = 0; index < bufSize; index++) {
        gTouchPanelState.mAutoSampleBuffer[index].mTouch = 0;
    }
    enabled = OS_DisableInterrupts();
    if (PXI_SendWordByFifo(6, (frequence & 0xff) | 0x02000100, 0) < 0) {
        isSent = 0;
    } else {
        if (PXI_SendWordByFifo(6, vcount | 0x01010000, 0) < 0) {
            isSent = 0;
        } else {
            isSent = 1;
        }
    }
    if ((u8) isSent == 0) {
        OS_RestoreInterrupts(enabled);
        gTouchPanelState.mErrorFlags |= TOUCH_FLAG_AUTO_ON;
        if (gTouchPanelState.mCallback != 0) {
            gTouchPanelState.mCallback(1, 4, 0);
        }
    } else {
        gTouchPanelState.mBusyFlags |= TOUCH_FLAG_AUTO_ON;
        gTouchPanelState.mErrorFlags &= ~TOUCH_FLAG_AUTO_ON;
        OS_RestoreInterrupts(enabled);
    }
}

TouchPanelState gTouchPanelState;

void GetLatestRawTouchSample(TPData *sample) {
    s32 i;
    s32 latest;
    s32 pos;
    TPData *entry;

    sample->mValidity = TOUCH_VALIDITY_INVALID;
    latest = gTouchPanelState.mAutoSampleIndex;
    if (gTouchPanelState.mFrequence == 1 || gTouchPanelState.mAutoSampleBufferCount == 1) {
        *sample = gTouchPanelState.mAutoSampleBuffer[latest];
        return;
    }
    for (i = 0; i < gTouchPanelState.mFrequence && i < gTouchPanelState.mAutoSampleBufferCount - 1; i++) {
        pos = latest - i;
        if (pos < 0) {
            pos += gTouchPanelState.mAutoSampleBufferCount;
        }
        entry = &gTouchPanelState.mAutoSampleBuffer[pos];
        if (entry->mTouch == 0) {
            *sample = *entry;
            return;
        }
        if ((sample->mValidity & TOUCH_VALIDITY_INVALID_X) != 0 && (entry->mValidity & TOUCH_VALIDITY_INVALID_X) == 0) {
            sample->mX = entry->mX;
            if (i != 0) {
                sample->mValidity &= ~TOUCH_VALIDITY_INVALID_X;
            }
        }
        if ((sample->mValidity & TOUCH_VALIDITY_INVALID_Y) != 0 && (entry->mValidity & TOUCH_VALIDITY_INVALID_Y) == 0) {
            sample->mY = entry->mY;
            if (i != 0) {
                sample->mValidity &= ~TOUCH_VALIDITY_INVALID_Y;
            }
        }
        if (sample->mValidity == 0) {
            sample->mTouch = 1;
            return;
        }
    }
    sample->mTouch = 1;
}

void GetLatestTouchSample(void *sample) {
    GetLatestRawTouchSample(sample);
    TP_GetCalibratedPoint(sample, sample);
}
