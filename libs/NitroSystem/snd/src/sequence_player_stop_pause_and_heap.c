#include "sound_player_channel_and_data_commands.h"
#include "sound_system_init_and_update.h"
#include "sequence_player_stop_pause_and_heap.h"
#include "sequence_number_and_player_setup.h"
#include "sound_heap_clear.h"
#include "sound_fader_init_and_set.h"
#include "heap_header_and_linked_list.h"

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

void NNSi_SndPlayerPause(struct NNSSndSeqPlayer *seq, s32 pauseFlag) {
    if (!seq) {
        return;
    }
    if (pauseFlag == seq->mPauseFlag) {
        return;
    }
    SND_PauseSeq(seq->mPlayerNo, pauseFlag);
    seq->mPauseFlag = pauseFlag;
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
