#include "code_02075e58.h"

// Returns NNSSndFader.mOrigin moved toward NNSSndFader.mTarget by NNSSndFader.mCounter of NNSSndFader.mFrame steps;
// NNSSndFader.mTarget once the counter has reached the step count.
s32 NNSi_SndFaderGet(NNSSndFader *fade) {
    s32 start;

    if (fade->mCounter >= fade->mFrame) {
        return fade->mTarget;
    }
    start = fade->mOrigin;
    return start + fade->mCounter * (fade->mTarget - start) / fade->mFrame;
}
