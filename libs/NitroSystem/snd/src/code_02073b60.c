#include "code_02073b60.h"
#include "code_020730bc.h"
#include "code_02073548.h"
#include "main/code_0202ec14.h"
#include "main/code_0202f74c.h"
#include "main/code_0202f6d0.h"
#include "main/code_0202f000.h"

void NNS_SndPlayerStopSeq(struct NNSSndSeqPlayer **handle, s32 fadeSteps) {
    NNSi_SndPlayerStopSeq(*handle, fadeSteps);
}
