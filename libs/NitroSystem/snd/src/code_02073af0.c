#include "code_02073af0.h"
#include "code_020730bc.h"

void NNSi_SndPlayerStopSeq(NNSSndSeqPlayer *seq, int fadeSteps);
extern NNSSndSeqPlayer sSeqPlayer[16];

void StopSeqPlayersBySeqNoAndArc(s32 a0, s32 a1, s32 a2) {
    s32 v2;
    struct NNSSndSeqPlayer *v1;

    v1 = sSeqPlayer;
    for (v2 = 0; v2 < 0x10; v2++) {
        if (v1->mStatus != 0 && v1->mSeqType == 2 && v1->mSeqNo == a0 && v1->mSeqArcIndex == a1) {
            NNSi_SndPlayerStopSeq(v1, a2);
        }
        v1++;
    }
}
