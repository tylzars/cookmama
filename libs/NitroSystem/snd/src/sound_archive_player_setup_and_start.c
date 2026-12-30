#include "sequence_player_stop_pause_and_heap.h"
#include "sequence_player_start.h"
#include "sequence_player_release.h"
#include "sequence_player_allocation.h"
#include "sequence_number_and_player_setup.h"
#include "player_channel_priority_and_tempo.h"
#include "sound_player_volume.h"
#include "sound_stream_and_sequence_player_setup.h"
#include "sound_archive_info_and_file_access.h"
#include "sound_archive_item_loading.h"
#include "sound_archive_player_setup_and_start.h"
#include "shared_interrupt_callback.h"
#include "sound_capture_effect.h"
#include "sound_fader_update_and_sequence_info.h"

// Sets each player's sequence count and channels and creates its heaps.
BOOL NNS_SndArcPlayerSetup(NNSSndHeap *heap) {
    s32 playerIndex;
    NNSSndArcPlayerInfo *playerEntry;
    s32 seqIndex;

    NNS_SndArcGetCurrent();
    for (playerIndex = 0; playerIndex < 32; playerIndex++) {
        playerEntry = NNS_SndArcGetPlayerInfo(playerIndex);
        if (playerEntry == NULL) {
            continue;
        }
        NNS_SndPlayerSetPlayableSeqCount(playerIndex, playerEntry->mSeqMax);
        NNS_SndPlayerSetAllocatableChannel(playerIndex, playerEntry->mAllocChBitFlag);
        if (playerEntry->mHeapSize == 0 || heap == NULL) {
            continue;
        }
        for (seqIndex = 0; seqIndex < playerEntry->mSeqMax; seqIndex++) {
            if (NNS_SndPlayerCreateHeap(playerIndex, heap, playerEntry->mHeapSize) == 0) {
                return FALSE;
            }
        }
    }
    return TRUE;
}

BOOL NNS_SndArcPlayerStartSeq(NNSSndSeqPlayer **handle, s32 seqNo) {
    NNSSndArcSeqInfo *info;

    info = NNS_SndArcGetSeqInfo(seqNo);
    if (info == NULL) {
        return FALSE;
    }
    return StartSeq(handle, info->mParam.mPlayerNo, info->mParam.mBankNo, info->mParam.mPlayerPrio, info, seqNo);
}

BOOL NNS_SndArcPlayerStartSeqArc(NNSSndSeqPlayer **handle, u32 seqArcNo, u32 index) {
    NNSSndSeqArc *seqArcData;
    NNSSndSeqArcSeqInfo *seqEntry;
    NNSSndArcSeqArcInfo *info;

    info = NNS_SndArcGetSeqArcInfo(seqArcNo);
    if (info == NULL) {
        return FALSE;
    }
    seqArcData = NNS_SndArcGetFileAddress(info->mFileId);
    if (seqArcData == NULL) {
        return FALSE;
    }
    seqEntry = NNSi_SndSeqArcGetSeqInfo(seqArcData, index);
    if (seqEntry == NULL) {
        return FALSE;
    }
    return StartSeqArc(handle, seqEntry->mParam.mPlayerNo, seqEntry->mParam.mBankNo, seqEntry->mParam.mPlayerPrio,
                       seqEntry, seqArcData, seqArcNo, index);
}

BOOL StartSeq(NNSSndSeqPlayer **handle, s32 playerNo, s32 bankNo, s32 playerPrio, NNSSndArcSeqInfo *info, s32 seqNo) {
    NNSSndSeqPlayer *seqPlayer;
    NNSSndSeqData *seq;
    SNDBankData *bank;
    NNSSndHeap *heap;

    seqPlayer = NNSi_SndPlayerAllocSeqPlayer(handle, playerNo, playerPrio);
    if (seqPlayer == NULL) {
        return FALSE;
    }
    heap = NNSi_SndPlayerAllocHeap(playerNo, seqPlayer);
    if (NNSi_SndArcLoadBank(bankNo, 6, heap, FALSE, &bank) != 0) {
        NNSi_SndPlayerFreeSeqPlayer(seqPlayer);
        return FALSE;
    }
    if (NNSi_SndArcLoadSeq(seqNo, 1, heap, FALSE, &seq) != 0) {
        NNSi_SndPlayerFreeSeqPlayer(seqPlayer);
        return FALSE;
    }
    NNSi_SndPlayerStartSeq(seqPlayer, OFFSET_PTR(u8, seq, seq->mBaseOffset), 0, bank);
    NNS_SndPlayerSetInitialVolume(handle, info->mParam.mVolume);
    NNS_SndPlayerSetChannelPriority(handle, info->mParam.mChannelPrio);
    NNS_SndPlayerSetSeqNo(handle, seqNo);
    return TRUE;
}

BOOL StartSeqArc(NNSSndSeqPlayer **handle, s32 playerNo, s32 bankNo, s32 playerPrio, NNSSndSeqArcSeqInfo *sound,
                 NNSSndSeqArc *seqArc, u32 seqArcNo, u32 index) {
    void *seqPlayer;
    SNDBankData *bank;
    NNSSndHeap *heap;

    seqPlayer = NNSi_SndPlayerAllocSeqPlayer(handle, playerNo, playerPrio);
    if (seqPlayer == NULL) {
        return FALSE;
    }
    heap = NNSi_SndPlayerAllocHeap(playerNo, seqPlayer);
    if (NNSi_SndArcLoadBank(bankNo, 6, heap, FALSE, &bank) != 0) {
        NNSi_SndPlayerFreeSeqPlayer(seqPlayer);
        return FALSE;
    }
    NNSi_SndPlayerStartSeq(seqPlayer, OFFSET_PTR(u8, seqArc, seqArc->mBaseOffset), sound->mOffset, bank);
    NNS_SndPlayerSetInitialVolume(handle, sound->mParam.mVolume);
    NNS_SndPlayerSetChannelPriority(handle, sound->mParam.mChannelPrio);
    NNS_SndPlayerSetSeqArcNo(handle, seqArcNo, index);
    return TRUE;
}
