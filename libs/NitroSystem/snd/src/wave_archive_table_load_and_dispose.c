#include "thread_scheduler.h"
#include "sound_player_channel_and_data_commands.h"
#include "file_path_and_open_close_commands.h"
#include "archive_register_load_and_async_end.h"
#include "card_rom_read_by_dma_or_cpu.h"
#include "sound_archive_info_and_file_access.h"
#include "current_sound_archive.h"
#include "wave_loading_and_sound_heap_creation.h"
#include "wave_archive_table_load_and_dispose.h"
#include "sound_stream_and_sequence_player_setup.h"
#include "sound_heap_allocation_and_save_state.h"

SNDWaveArc sWaveArcHeader;

// Loads the wave archive header and tables; the waves load one by one.
SNDWaveArc *LoadWaveArcTable(u32 fileId, NNSSndHeap *heap, BOOL bSetAddr) {
    SNDWaveArc *tableArc;
    u32 len;
    u32 offsetBytes;
    s32 bytesRead;

    tableArc = NNS_SndArcGetFileAddress(fileId);
    if (tableArc == 0) {
        if (NNS_SndArcReadFile(fileId, &sWaveArcHeader, 0x3c, 0) != 0x3c) {
            return 0;
        }
        offsetBytes = sWaveArcHeader.mWaveCount * 4;
        len = offsetBytes * 2 + 0x3c;
        if (heap == 0) {
            return 0;
        }
        tableArc = NNS_SndHeapAlloc(heap, len + 0x20, WaveArcTableDisposeCallback,
                                    bSetAddr ? NNS_SndArcGetCurrent() : 0, fileId);
        if (tableArc == 0) {
            return 0;
        }
        bytesRead = NNS_SndArcReadFile(fileId, tableArc, offsetBytes + 0x3c, 0);
        if (bytesRead != offsetBytes + 0x3c) {
            return 0;
        }
        MI_CpuCopy8(tableArc->mWaveOffset, tableArc->mWaveOffset + tableArc->mWaveCount, offsetBytes);
        MI_CpuFill8(tableArc->mWaveOffset, 0, offsetBytes);
        DC_StoreRange(tableArc, len);
        if (bSetAddr != 0) {
            NNS_SndArcSetFileAddress(fileId, tableArc);
        }
    }
    return tableArc;
}

// Clears the file address when mem is still the loaded copy.
void DisposeCallback(void *mem, NNSSndArc *arc, u32 fileId) {
    NNSSndArc *previousArc;
    u32 enabled;

    if (arc == 0) {
        return;
    }
    enabled = OS_DisableInterrupts();
    previousArc = NNS_SndArcSetCurrent(arc);
    if (mem == NNS_SndArcGetFileAddress(fileId)) {
        NNS_SndArcSetFileAddress(fileId, 0);
    }
    NNS_SndArcSetCurrent(previousArc);
    OS_RestoreInterrupts(enabled);
}

void SeqDisposeCallback(void *mem, u32 size, void *data1, u32 data2) {
    u8 *seq = mem;

    DisposeCallback(seq, data1, data2);
    SND_InvalidateSeqData(seq, seq + size);
}
