#include "code_0200e64c.h"
#include "console_type_detection.h"
#include "thread_scheduler_2.h"

void OS_GetMacAddress(void *macAddress);

u16 WM_GetDispersionBeaconPeriod(void) {
    u8 address[6];
    s32 index;
    u16 sum;

    OS_GetMacAddress(address);
    for (index = 0, sum = 0; index < 6; index++) {
        sum += address[index];
    }
    sum += SYSTEM_WORK_PTR->mVblankCount;
    sum *= 7;
    return sum % 20 + 200;
}

u16 WM_GetDispersionScanPeriod(void) {
    u8 address[6];
    s32 index;
    u16 sum;

    OS_GetMacAddress(address);
    for (index = 0, sum = 0; index < 6; index++) {
        sum += address[index];
    }
    sum += SYSTEM_WORK_PTR->mVblankCount;
    sum *= 13;
    return sum % 10 + 30;
}
