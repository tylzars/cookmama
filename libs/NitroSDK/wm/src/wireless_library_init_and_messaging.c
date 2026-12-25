#include "wireless_library_init_and_messaging.h"
#include "console_type_detection.h"
#include "thread_scheduler_2.h"

void WmClearFifoRecvFlag(void) {
    if ((SYSTEM_WORK_PTR->mWmCallbackControl & 1) != 0) {
        SYSTEM_WORK_PTR->mWmCallbackControl &= ~1;
    }
}
