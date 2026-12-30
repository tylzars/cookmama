#include "animation_sequence_lookup.h"

NNSG2dAnimSequenceData *NNS_G2dGetAnimSequenceByIdx(AnimBank *bank, u32 idx) {
    if (bank->mNumSequences > idx) {
        return bank->mPSequenceArrayHead + idx;
    }
    return 0;
}
