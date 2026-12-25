#include "code_02005040.h"
#include "code_02004850.h"

OSThread *OSi_RemoveLinkFromQueue(OSThreadQueue *queue) {
    OSThread *v1;
    OSThread *v2;

    v1 = queue->mHead;
    if (v1) {
        v2 = v1->mLinkNext;
        queue->mHead = v2;
        if (v2) {
            v2->mLinkPrev = 0;
        } else {
            queue->mTail = 0;
            v1->mQueue = 0;
        }
    }
    return v1;
}

OSThread *OSi_RemoveSpecifiedLinkFromQueue(OSThreadQueue *queue, OSThread *thread) {
    OSThread *v1;
    OSThread *v2;
    OSThread *v3;
    OSThread *v4;

    v1 = queue->mHead;
    v2 = v1;
    while (v2) {
        v3 = v2->mLinkNext;
        if (v2 == thread) {
            v4 = v2->mLinkPrev;
            if (v1 == v2) {
                queue->mHead = v3;
            } else {
                v4->mLinkNext = v3;
            }
            if (queue->mTail == v2) {
                queue->mTail = v4;
            } else {
                v3->mLinkPrev = v4;
            }
            break;
        }
        v2 = v3;
    }
    return v2;
}

OSMutex *OSi_RemoveMutexLinkFromQueue(OSMutexQueue *queue) {
    OSMutex *v1;
    OSMutex *v2;

    v1 = queue->mHead;
    if (v1) {
        v2 = v1->mNext;
        queue->mHead = v2;
        if (v2) {
            v2->mPrev = 0;
        } else {
            queue->mTail = 0;
        }
    }
    return v1;
}
