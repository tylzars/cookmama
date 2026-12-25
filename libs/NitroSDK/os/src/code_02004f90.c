#include "code_02004f90.h"

extern OSThreadInfo OSi_ThreadInfo;

void OSi_InsertThreadToList(OSThread *thread) {
    OSThread *b;
    OSThread *c = 0;
    OSThread *d = OSi_ThreadInfo.mUnk_08;
    OSThread *e;
    b = d;
    while (b != 0 && b->mPriority < thread->mPriority) {
        e = b->mNext;
        c = b;
        b = e;
    }

    if (c == 0) {
        thread->mNext = d;
        OSi_ThreadInfo.mUnk_08 = thread;
    } else {
        thread->mNext = c->mNext;
        c->mNext = thread;
    }
}

void OSi_RemoveThreadFromList(OSThread *thread) {
    OSThread *b = 0;
    OSThread *c = OSi_ThreadInfo.mUnk_08;

    while (c != 0 && c != thread) {
        b = c;
        c = c->mNext;
    }
    if (b == 0) {
        OSi_ThreadInfo.mUnk_08 = thread->mNext;
    } else {
        b->mNext = thread->mNext;
    }
}
