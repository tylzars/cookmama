#include "code_02073548.h"

void SetPlayerPriority(NNSSndSeqPlayer *seq, int priority);
void ForceStopSeq(NNSSndSeqPlayer *seq);
void NNSi_SndFaderSet(NNSSndFader *fade, s32 target, s32 steps);
void SND_PauseSeq(u32 a, u32 b);
void NNS_FndRemoveListObject(NNSFndList *list, void *object);
extern NNSSndPlayer sPlayer[32];
void NNS_SndHeapClear(NNSSndHeap *a0);
void *NNS_FndGetNextListObject(NNSFndList *list, void *object);

// Stops a playing sequence player at once for a fade of 0; otherwise starts the fade out and lowers its priority.
void NNSi_SndPlayerStopSeq(NNSSndSeqPlayer *seq, int fadeSteps) {
    if (seq == NULL) {
        return;
    }
    if (seq->mStatus == SEQ_PLAYER_FREE) {
        return;
    }
    if (fadeSteps == 0) {
        ForceStopSeq(seq);
        return;
    }
    NNSi_SndFaderSet(&seq->mFader, 0, fadeSteps);
    SetPlayerPriority(seq, 0);
    seq->mStatus = SEQ_PLAYER_FADING_OUT;
}

void NNSi_SndPlayerPause(struct NNSSndSeqPlayer *a0, s32 a1) {
    if (!a0) {
        return;
    }
    if (a1 == a0->mPauseFlag) {
        return;
    }
    SND_PauseSeq(a0->mPlayerNo, a1);
    a0->mPauseFlag = a1;
}

// Takes a free player heap of index for seq, empties it and returns its heap.
NNSSndHeap *NNSi_SndPlayerAllocHeap(int index, NNSSndSeqPlayer *seq) {
    NNSSndPlayer *playerSlot = &sPlayer[index];
    NNSSndPlayerHeap *heap;

    heap = NNS_FndGetNextListObject(&playerSlot->mHeapList, NULL);
    if (heap == NULL) {
        return NULL;
    }
    NNS_FndRemoveListObject(&playerSlot->mHeapList, heap);
    heap->mPlayer = seq;
    seq->mHeap = heap;
    NNS_SndHeapClear(heap->mHandle);
    return heap->mHandle;
}
