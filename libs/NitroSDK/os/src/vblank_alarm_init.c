#include "interrupt_handlers_and_enable_mask.h"
#include "vblank_alarm_init.h"
#include "shared_interrupt_callback.h"

u16 OSi_UseVAlarm;
u32 OSi_VFrameCount;
u32 OSi_PreviousVCount;
u32 OSi_VAlarmQueue[2];

void OS_InitVAlarm(void) {
    if (OSi_UseVAlarm != 0) {
        return;
    }
    OSi_UseVAlarm = 1;
    OSi_VAlarmQueue[0] = 0;
    OSi_VAlarmQueue[1] = 0;
    OS_DisableIrqMask(4);
    OSi_VFrameCount = 0;
    OSi_PreviousVCount = 0;
}
