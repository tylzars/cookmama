#include "code_020050f8.h"
#include "code_02004850.h"
#include "code_02004b18.h"

void OSi_InsertLinkToQueue(OSThreadQueue *queue, OSThread *thread) {
    OSThread *v1;
    OSThread *v2;
    OSThread *v3;

    for (v1 = queue->mHead; v1 && v1->mPriority <= thread->mPriority; v1 = v1->mLinkNext) {
        if (v1 == thread) {
            return;
        }
    }
    if (!v1) {
        v2 = queue->mTail;
        if (!v2) {
            queue->mHead = thread;
        } else {
            v2->mLinkNext = thread;
        }
        thread->mLinkPrev = v2;
        thread->mLinkNext = 0;
        queue->mTail = thread;
        return;
    }
    v3 = v1->mLinkPrev;
    if (!v3) {
        queue->mHead = thread;
    } else {
        v3->mLinkNext = thread;
    }
    thread->mLinkPrev = v3;
    thread->mLinkNext = v1;
    v1->mLinkPrev = thread;
}
