#include "code_02005040.h"
#include "code_02004850.h"

OSThread *func_020050c4(OSThreadQueue *a0) {
    OSThread *v1;
    OSThread *v2;

    v1 = a0->mHead;
    if (v1) {
        v2 = v1->mLinkNext;
        a0->mHead = v2;
        if (v2) {
            v2->mLinkPrev = 0;
        } else {
            a0->mTail = 0;
            v1->mQueue = 0;
        }
    }
    return v1;
}

OSThread *func_02005070(OSThreadQueue *a0, OSThread *a1) {
    OSThread *v1;
    OSThread *v2;
    OSThread *v3;
    OSThread *v4;

    v1 = a0->mHead;
    v2 = v1;
    while (v2) {
        v3 = v2->mLinkNext;
        if (v2 == a1) {
            v4 = v2->mLinkPrev;
            if (v1 == v2) {
                a0->mHead = v3;
            } else {
                v4->mLinkNext = v3;
            }
            if (a0->mTail == v2) {
                a0->mTail = v4;
            } else {
                v3->mLinkPrev = v4;
            }
            break;
        }
        v2 = v3;
    }
    return v2;
}

OSMutex *func_02005040(OSMutexQueue *a0) {
    OSMutex *v1;
    OSMutex *v2;

    v1 = a0->mHead;
    if (v1) {
        v2 = v1->mNext;
        a0->mHead = v2;
        if (v2) {
            v2->mPrev = 0;
        } else {
            a0->mTail = 0;
        }
    }
    return v1;
}
