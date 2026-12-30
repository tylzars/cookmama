#include "thread_scheduler.h"
#include "touch_panel_init_and_auto_sampling.h"
#include "touch_panel_calibration_and_sampling.h"
#include "archive_lookup_by_name.h"

u32 TP_CalcCalibrateParam(TPCalibrateParam *calibrate, u16 rawX1, u16 rawY1, u16 dx1, u16 dy1, u16 rawX2, u16 rawY2,
                          u16 dx2, u16 dy2) {
    s32 ryWidth;
    u32 dyWidth;
    s32 value;
    OSIntrMode enabled;

    if (rawX1 >= 0x1000 || rawY1 >= 0x1000 || rawX2 >= 0x1000 || rawY2 >= 0x1000) {
        return 1;
    }
    if (dx1 >= 0x100 || dx2 >= 0x100 || dy1 >= 0xc0 || dy2 >= 0xc0) {
        return 1;
    }
    if (dx1 == dx2 || dy1 == dy2 || rawX1 == rawX2 || rawY1 == rawY2) {
        return 1;
    }
    enabled = OS_DisableInterrupts();
    reg_CP_DIVCNT = 0;
    reg_CP_DIV_NUMER_L = (rawX1 - rawX2) << 8;
    reg_CP_DIV_DENOM = (u32) (dx1 - dx2);
    ryWidth = rawY1 - rawY2;
    dyWidth = dy1 - dy2;
    while (reg_CP_DIVCNT & REG_CP_DIVCNT_BUSY_MASK) {
    }
    value = reg_CP_DIV_RESULT_L;
    reg_CP_DIVCNT = 0;
    reg_CP_DIV_NUMER_L = ryWidth << 8;
    reg_CP_DIV_DENOM = dyWidth;
    if (value >= 0x8000 || value < -0x8000) {
        OS_RestoreInterrupts(enabled);
        return 1;
    }
    calibrate->mXDotSize = value;
    value = (s16) ((((rawX1 + rawX2) << 8) - calibrate->mXDotSize * (dx1 + dx2)) >> 7);
    if (value >= 0x8000 || value < -0x8000) {
        OS_RestoreInterrupts(enabled);
        return 1;
    }
    calibrate->mX0 = value;
    while (reg_CP_DIVCNT & REG_CP_DIVCNT_BUSY_MASK) {
    }
    value = reg_CP_DIV_RESULT_L;
    OS_RestoreInterrupts(enabled);
    if (value >= 0x8000 || value < -0x8000) {
        return 1;
    }
    calibrate->mYDotSize = value;
    value = (s16) ((((rawY1 + rawY2) << 8) - calibrate->mYDotSize * (dy1 + dy2)) >> 7);
    if (value >= 0x8000 || value < -0x8000) {
        return 1;
    }
    calibrate->mY0 = value;
    return 0;
}

void TP_GetCalibratedPoint(TPData *disp, const TPData *raw) {
    TPiCalibrateParam *calibration;

    if (gTouchPanelState.mCalibrated == 0) {
        *disp = *raw;
        return;
    }
    calibration = &gTouchPanelState.mCalibration;
    disp->mTouch = raw->mTouch;
    disp->mValidity = raw->mValidity;
    if (raw->mTouch == 0) {
        disp->mX = 0;
        disp->mY = 0;
        return;
    }
    disp->mX = ((s64) (raw->mX << 2) - calibration->mX0) * calibration->mXDotSizeInv >> 22;
    if ((s16) disp->mX < 0) {
        disp->mX = 0;
    } else if ((s16) disp->mX > TOUCH_SCREEN_MAX_X) {
        disp->mX = TOUCH_SCREEN_MAX_X;
    }
    disp->mY = ((s64) (raw->mY << 2) - calibration->mY0) * calibration->mYDotSizeInv >> 22;
    if ((s16) disp->mY < 0) {
        disp->mY = 0;
    } else if ((s16) disp->mY > TOUCH_SCREEN_MAX_Y) {
        disp->mY = TOUCH_SCREEN_MAX_Y;
    }
}

void TP_WaitBusy(u32 commandFlgs) {
    do {
    } while (gTouchPanelState.mBusyFlags & commandFlgs);
}

u32 TP_CheckError(u32 commandFlgs) {
    return gTouchPanelState.mErrorFlags & commandFlgs;
}
