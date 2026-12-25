#include "code_0200b284.h"
#include "console_type_detection.h"
#include "thread_scheduler_2.h"

extern u32 PMi_LCDCount;
u32 PMi_SetLEDAsync(u32 status, PMCallback callback, void *arg);
u32 PMi_SetLED(u32 status);

BOOL PMi_SetLCDPower(u32 sw, u32 led, u32 skip, u32 isSync) {
    switch (sw) {
        case 1:
            if (skip == 0) {
                if (SYSTEM_WORK_PTR->mVblankCount - PMi_LCDCount <= 7) {
                    return FALSE;
                }
            }
            if (led != 0) {
                if (isSync != 0) {
                    PMi_SetLED(led);
                } else {
                    PMi_SetLEDAsync(led, 0, 0);
                }
            }
            reg_GX_POWCNT |= 1;
            break;
        case 0:
            reg_GX_POWCNT &= ~1;
            PMi_LCDCount = SYSTEM_WORK_PTR->mVblankCount;
            if (led != 0) {
                if (isSync != 0) {
                    PMi_SetLED(led);
                } else {
                    PMi_SetLEDAsync(led, 0, 0);
                }
            }
            break;
    }
    return TRUE;
}

// Returns bit 0 of reg_GX_POWCNT: 1 while the screens are powered.
BOOL PM_GetLCDPower(void) {
    return (reg_GX_POWCNT & 1) != 0 ? TRUE : FALSE;
}

// Puts info first in *listp.
void PMi_PrependList(PMSleepCallbackInfo **listp, PMSleepCallbackInfo *info) {
    if (listp != 0) {
        info->mNext = *listp;
        *listp = info;
    }
}

// Puts info last in *listp.
void PMi_AppendList(PMSleepCallbackInfo **listp, PMSleepCallbackInfo *info) {
    PMSleepCallbackInfo *last;
    PMSleepCallbackInfo *next;

    if (listp == 0) {
        return;
    }
    last = *listp;
    if (last == 0) {
        info->mNext = 0;
        *listp = info;
        return;
    }
    next = last->mNext;
    while (next != 0) {
        last = next;
        next = next->mNext;
    }
    info->mNext = next;
    last->mNext = info;
}

// Unlinks info from *listp.
void PMi_DeleteList(PMSleepCallbackInfo **listp, PMSleepCallbackInfo *info) {
    PMSleepCallbackInfo *current;
    PMSleepCallbackInfo *previous;

    if (listp == 0) {
        return;
    }
    current = *listp;
    previous = current;
    while (current != 0) {
        if (current == info) {
            if (current == previous) {
                *listp = current->mNext;
            } else {
                previous->mNext = current->mNext;
            }
            return;
        }
        previous = current;
        current = current->mNext;
    }
}

// Calls PMSleepCallbackInfo.mCallback with mArg for each entry of the list.
void PMi_ExecuteList(PMSleepCallbackInfo *list) {
    for (; list != 0; list = list->mNext) {
        list->mCallback(list->mArg);
    }
}
