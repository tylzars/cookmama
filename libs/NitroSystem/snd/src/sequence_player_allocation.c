#include "sound_system_init_and_update.h"
#include "sequence_player_allocation.h"
#include "sequence_number_and_player_setup.h"
#include "sound_handle_release.h"
#include "heap_header_and_linked_list.h"

// Attaches a sequence player of player index to handle after letting go of the one it held. A full player or a
// full set of sequence players gives up its lowest priority sequence when priority is not lower than it. Returns 0
// when none could be taken.
NNSSndSeqPlayer *NNSi_SndPlayerAllocSeqPlayer(NNSSndSeqPlayer **handle, int index, int priority) {
    NNSSndSeqPlayer *seq = *handle;
    NNSSndPlayer *playerSlot = &sPlayer[index];

    if (seq != NULL) {
        NNS_SndHandleReleaseSeq(handle);
    }
    if (playerSlot->mPlayerList.mCount >= playerSlot->mPlayableSeqCount) {
        seq = NNS_FndGetNextListObject(&playerSlot->mPlayerList, NULL);
        if (seq == NULL) {
            return NULL;
        }
        if (priority < seq->mPrio) {
            return NULL;
        }
        ForceStopSeq(seq);
    }
    seq = AllocSeqPlayer(priority);
    if (seq == NULL) {
        return NULL;
    }
    InsertPlayerList(playerSlot, seq);
    seq->mHandle = handle;
    *handle = seq;
    return seq;
}
