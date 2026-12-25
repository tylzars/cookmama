#pragma once

#include "registers.h"
#include "console_type_detection.h"

static inline u32 ReadVblankCount(void) {
    return SYSTEM_WORK_PTR->mVblankCount;
}

void PM_GoSleepMode(u32 trigger, u32 logic, u32 keyPattern);
