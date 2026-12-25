#include "code_02012a8c.h"
#include "code_0201297c.h"
#include "thread_scheduler_2.h"

extern struct MB_CommPWork *mbc;
s32 func_02012ab0(u16 channel);

s32 MB_StartParentFromIdle(u16 channel) {
    mbc->mIsStartedEx = 1;
    return func_02012ab0(channel);
}
