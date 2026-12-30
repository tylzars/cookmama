#include "sound_fader_init_and_set.h"

s32 NNSi_SndFaderGet(NNSSndFader *fade);

void NNSi_SndFaderInit(NNSSndFader *fader) {
    NNSSndFader *unusedFader = fader;
    u32 copiedValue;
    u32 zeroValue;
    zeroValue = 0u;
    fader->mTarget = zeroValue;
    copiedValue = fader->mTarget;
    fader->mOrigin = copiedValue;
    fader->mFrame = zeroValue;
    copiedValue = fader->mFrame;
    fader->mCounter = copiedValue;
}

// Starts a fade from the current value to a new one over steps.
void NNSi_SndFaderSet(NNSSndFader *fade, s32 target, s32 steps) {
    fade->mOrigin = NNSi_SndFaderGet(fade);
    fade->mTarget = target;
    fade->mFrame = steps;
    fade->mCounter = 0;
}
