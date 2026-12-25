#include "code_020050f8.h"
#include "code_02004850.h"
#include "code_02004b18.h"

void func_020050f8(OSThreadQueue *a0, OSThread *a1) {
    OSThread *v1;
    OSThread *v2;
    OSThread *v3;

    for (v1 = a0->mHead; v1 && v1->mPriority <= a1->mPriority; v1 = v1->mLinkNext) {
        if (v1 == a1) {
            return;
        }
    }
    if (!v1) {
        v2 = a0->mTail;
        if (!v2) {
            a0->mHead = a1;
        } else {
            v2->mLinkNext = a1;
        }
        a1->mLinkPrev = v2;
        a1->mLinkNext = 0;
        a0->mTail = a1;
        return;
    }
    v3 = v1->mLinkPrev;
    if (!v3) {
        a0->mHead = a1;
    } else {
        v3->mLinkNext = a1;
    }
    a1->mLinkPrev = v3;
    a1->mLinkNext = v1;
    v1->mLinkPrev = a1;
}
