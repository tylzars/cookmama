#include "code_02073a90.h"
#include "code_020730bc.h"
#include "code_02073548.h"

void NNS_SndPlayerPause(struct NNSSndSeqPlayer **a0, s32 a1) {
    NNSi_SndPlayerPause(*a0, a1);
}

void NNS_SndHandleInit(struct NNSSndSeqPlayer **handle) {
    *handle = 0;
}
