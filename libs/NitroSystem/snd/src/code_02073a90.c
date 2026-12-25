#include "code_02073a90.h"
#include "code_020730bc.h"
#include "code_02073548.h"

void NNS_SndPlayerPause(struct NNSSndSeqPlayer **handle, s32 pauseFlag) {
    NNSi_SndPlayerPause(*handle, pauseFlag);
}

void NNS_SndHandleInit(struct NNSSndSeqPlayer **handle) {
    *handle = NULL;
}
