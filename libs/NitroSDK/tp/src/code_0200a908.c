#include "code_0200a908.h"
#include "code_0200622c.h"
#include "console_type_detection.h"
#include "code_02004850.h"
#include "touch_panel_calibration_and_sampling.h"

extern TouchPanelState gTouchPanelState;
void OS_Terminate(void);
void PXI_Init(void);
void PXI_SetFifoRecvCallback(s32 fifotag, PXIFifoCallback callback);
BOOL PXI_IsCallbackReady(s32 fifotag, s32 proc);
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
        case 0:
            switch (command) {
                case 0:
                    bufferedData.halfs[0] = SYSTEM_WORK_PTR->mTouchPanel[0];
                    bufferedData.halfs[1] = SYSTEM_WORK_PTR->mTouchPanel[1];
                    gTouchPanelState.mState = 0;
                    gTouchPanelState.mRawSample.mX = bufferedData.e.mX;
                    gTouchPanelState.mRawSample.mY = bufferedData.e.mY;
                    gTouchPanelState.mRawSample.mTouch = (u8) bufferedData.e.mTouch;
                    gTouchPanelState.mRawSample.mValidity = (u8) bufferedData.e.mValidity;
                    break;
                case 1:
                    gTouchPanelState.mState = 2;
                    break;
                case 2:
                    gTouchPanelState.mState = 0;
                    break;
            }
            gTouchPanelState.mBusyFlags &= ~(1 << command);
            if (gTouchPanelState.mCallback != 0) {
                gTouchPanelState.mCallback(command, 0, 0);
            }
            break;
        case 4:
            result = 3;
            goto L1;
        case 2:
            result = 1;
            goto L1;
        case 3:
            result = 2;
        L1:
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
