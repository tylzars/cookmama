#include "code_0200e04c.h"

extern u16 wmInitialized;
void DC_InvalidateRange(void *startAddr, u32 nBytes);
extern WMArm9Buf *wm9buf;

s32 WMi_CheckInitialized(void) {
    if (wmInitialized != 0) {
        return 0;
    }
    return 3;
}

// Returns 3 when the library is not set up or the state is 0 or 1, otherwise 0.
s32 WMi_CheckIdle(void) {
    s32 result;

    result = WMi_CheckInitialized();
    if (result != 0) {
        return result;
    }
    DC_InvalidateRange(wm9buf->mStatusArea, 2);
    if (wm9buf->mStatusArea->mState <= 1) {
        return 3;
    }
    return 0;
}

s32 WMi_CheckStateEx(s32 paramNum, ...) {
    va_list args;
    s32 result;
    s32 state;
    s32 success;
    result = WMi_CheckInitialized();
    if (result != 0) {
        return result;
    }
    DC_InvalidateRange(wm9buf->mStatusArea, 2);
    state = wm9buf->mStatusArea->mState;
    va_start(args, paramNum);
    result = 3;
    if (paramNum != 0) {
        success = 0;
        do {
            if (va_arg(args, s32) == state) {
                result = success;
            }
        } while (--paramNum != 0);
    }
    return result;
}
