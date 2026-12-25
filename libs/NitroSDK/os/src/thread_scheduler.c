#include "thread_scheduler.h"

extern OSThreadInfo OSi_ThreadInfo;

OSThread *OS_SelectThread(void) {
    OSThread *a;

    a = OSi_ThreadInfo.mUnk_08;
    while (a != 0 && a->mState != 1) {
        a = a->mNext;
    }
    return a;
}
