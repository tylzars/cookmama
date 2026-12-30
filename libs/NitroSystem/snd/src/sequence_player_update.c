#include "sequence_prepare_and_start_commands.h"
#include "sound_shared_work_status.h"
#include "sequence_player_update.h"
#include "sound_player_channel_and_data_commands.h"
#include "sound_command_queue.h"
#include "sound_system_init_and_update.h"
#include "sequence_number_and_player_setup.h"
#include "sound_archive_stream_player.h"
#include "sound_fader_value.h"
#include "heap_header_and_linked_list.h"

// Updates every busy sequence player: marks the started ones, shuts down the finished ones, steps the fader and
// sets the player volume from the volume factors.
void NNSi_SndPlayerMain(void) {
    u32 status;
    NNSSndSeqPlayer *seq;
    NNSSndSeqPlayer *next;
    s32 extDecibel;
    s32 initDecibel;
    s32 playerDecibel;
    s32 volume;

    status = SND_GetPlayerStatus();
    for (seq = NNS_FndGetNextListObject(&sPrioList, 0); seq != 0; seq = next) {
        next = NNS_FndGetNextListObject(&sPrioList, seq);
        if (seq->mStartFlag == 0 && SND_IsFinishedCommandTag(seq->mCommandTag) != 0) {
            seq->mStartFlag = 1;
        }
        if (seq->mStartFlag != 0 && (status & (1 << seq->mPlayerNo)) == 0) {
            ShutdownPlayer(seq);
            continue;
        }
        NNSi_SndFaderUpdate(&seq->mFader);
        extDecibel = gVolumeDecibelTable[seq->mExtVolume];
        initDecibel = gVolumeDecibelTable[seq->mInitVolume];
        playerDecibel = gVolumeDecibelTable[seq->mPlayer->mVolume];
        volume = gVolumeDecibelTable[NNSi_SndFaderGet(&seq->mFader) >> 8];
        volume += playerDecibel + (initDecibel + extDecibel);
        if (volume < -723) {
            volume = -723;
        } else if (volume > 0) {
            volume = 0;
        }
        if (volume != seq->mVolume) {
            SND_SetPlayerVolume(seq->mPlayerNo, volume);
            seq->mVolume = volume;
        }
        if (seq->mStatus == SEQ_PLAYER_FADING_OUT && NNSi_SndFaderIsFinished(&seq->mFader) != 0) {
            ForceStopSeq(seq);
        }
        if (seq->mPrepareFlag != 0) {
            SND_StartPreparedSeq(seq->mPlayerNo);
            seq->mPrepareFlag = 0;
        }
    }
}
