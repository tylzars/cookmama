#include "sound_archive_file_loaders.h"
#include "archive_register_load_and_async_end.h"
#include "file_lookup_open_and_read_request.h"
#include "sound_system_init_and_update.h"
#include "sound_stream_and_sequence_player_setup.h"
#include "sound_archive_info_and_file_access.h"
#include "wave_loading_and_sound_heap_creation.h"
#include "bank_and_wave_dispose_callbacks.h"
#include "sound_archive_item_loading.h"
#include "system/sound_playback.h"
#include "system/game_init_scene_change_and_save_data.h"
#include "system/changed_save_write_and_language.h"
#include "system/task_list_save_and_start_up.h"
#include "wave_archive_table_load_and_dispose.h"

NNSSndSeqData *LoadSeq(u32 fileId, NNSSndHeap *heap, BOOL bSetAddr) {
    NNSSndSeqData *buffer;
    NNSSndArc *arc;

    buffer = NNS_SndArcGetFileAddress(fileId);
    if (!buffer) {
        arc = bSetAddr == 0 ? NULL : NNS_SndArcGetCurrent();
        buffer = NNSi_SndArcLoadFile(fileId, SeqDisposeCallback, arc, fileId, heap);
        if (bSetAddr != 0 && buffer) {
            NNS_SndArcSetFileAddress(fileId, buffer);
        }
    }
    return buffer;
}

NNSSndSeqArc *LoadSeqArc(u32 fileId, NNSSndHeap *heap, BOOL bSetAddr) {
    NNSSndSeqArc *buffer;
    NNSSndArc *arc;

    buffer = NNS_SndArcGetFileAddress(fileId);
    if (!buffer) {
        arc = bSetAddr == 0 ? NULL : NNS_SndArcGetCurrent();
        buffer = NNSi_SndArcLoadFile(fileId, SeqDisposeCallback, arc, fileId, heap);
        if (bSetAddr != 0 && buffer) {
            NNS_SndArcSetFileAddress(fileId, buffer);
        }
    }
    return buffer;
}

SNDBankData *LoadBank(u32 fileId, NNSSndHeap *heap, BOOL bSetAddr) {
    SNDBankData *buffer;
    NNSSndArc *arc;

    buffer = NNS_SndArcGetFileAddress(fileId);
    if (!buffer) {
        arc = bSetAddr == 0 ? NULL : NNS_SndArcGetCurrent();
        buffer = NNSi_SndArcLoadFile(fileId, BankDisposeCallback, arc, fileId, heap);
        if (bSetAddr != 0 && buffer) {
            NNS_SndArcSetFileAddress(fileId, buffer);
        }
    }
    return buffer;
}

SNDWaveArc *LoadWaveArc(u32 fileId, NNSSndHeap *heap, BOOL bSetAddr) {
    SNDWaveArc *waveArc;
    NNSSndArc *arc;

    waveArc = NNS_SndArcGetFileAddress(fileId);
    if (!waveArc) {
        arc = bSetAddr == 0 ? NULL : NNS_SndArcGetCurrent();
        waveArc = NNSi_SndArcLoadFile(fileId, WaveArcDisposeCallback, arc, fileId, heap);
        if (bSetAddr != 0 && waveArc) {
            NNS_SndArcSetFileAddress(fileId, waveArc);
        }
    }
    return waveArc;
}
