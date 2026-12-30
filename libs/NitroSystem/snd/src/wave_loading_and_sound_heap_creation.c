#include "sound_player_channel_and_data_commands.h"
#include "wave_data_and_bank_access.h"
#include "card_rom_read_by_dma_or_cpu.h"
#include "sound_archive_info_and_file_access.h"
#include "sound_heap_clear.h"
#include "wave_loading_and_sound_heap_creation.h"
#include "archive_lookup_by_name.h"
#include "sound_stream_and_sequence_player_setup.h"
#include "sound_capture_effect.h"
#include "sound_heap_internal_sections.h"
#include "frame_heap_destroy.h"
#include "frame_heap_create_and_free_ends.h"
#include "wave_archive_table_load_and_dispose.h"
#include "sound_heap_allocation_and_save_state.h"

void WaveArcTableDisposeCallback(void *mem, u32 size, void *data1, u32 data2) {
    DisposeCallback(mem, data1, data2);
    SND_DestroyWaveArc(mem);
}

void SingleWaveDisposeCallback(void *mem, u32 size, void *data1, u32 data2) {
    u8 *wave = mem;

    if (wave == SND_GetWaveDataAddress(data1, data2)) {
        SND_SetWaveDataAddress(data1, data2, NULL);
    }
    SND_InvalidateWaveData(wave, wave + size);
}

BOOL LoadSingleWave(SNDWaveArc *waveArc, s32 waveNo, u32 fileId, NNSSndHeap *heap) {
    u32 *entry;
    u32 waveTotal;
    u32 end;
    u32 len;
    u32 startOffset;
    void *buffer;

    if (SND_GetWaveDataAddress(waveArc, waveNo) != NULL) {
        return TRUE;
    }
    waveTotal = SND_GetWaveDataCount(waveArc);
    entry = (u32 *) waveArc + (waveArc->mWaveCount + waveNo);
    startOffset = entry[15];
    end = waveNo < waveTotal - 1 ? entry[16] : waveArc->mFileSize;
    len = end - startOffset;
    if (heap == NULL) {
        return FALSE;
    }
    buffer = NNS_SndHeapAlloc(heap, len + 32, SingleWaveDisposeCallback, waveArc, waveNo);
    if (buffer == NULL) {
        return FALSE;
    }
    if (NNS_SndArcReadFile(fileId, buffer, len, startOffset) != len) {
        return FALSE;
    }
    DC_StoreRange(buffer, len);
    SND_SetWaveDataAddress(waveArc, waveNo, buffer);
    return TRUE;
}

BOOL LoadSingleWaves(SNDWaveArc *waveArc, SNDBankData *bank, s32 waveArcNo, u32 fileId, NNSSndHeap *heap) {
    SNDInstPos pos;
    SNDInstPos firstPos;
    SNDInstData inst;

    SND_GetFirstInstDataPos(&firstPos);
    pos = firstPos;
    if (bank == NULL) {
        return FALSE;
    }
    while (SND_GetNextInstData(bank, &inst, &pos) != 0) {
        if (inst.mType == 1 && waveArcNo == inst.mSimple.mWave.mSecond) {
            if (LoadSingleWave(waveArc, inst.mSimple.mWave.mFirst, fileId, heap) == 0) {
                return FALSE;
            }
        }
    }
    return TRUE;
}

NNSSndHeap *NNS_SndHeapCreate(void *startAddress, u32 size) {
    NNSSndHeap *heap;
    void *handle;
    u32 end;
    u32 remaining;

    end = (u32) startAddress + size;
    heap = (NNSSndHeap *) (((u32) startAddress + 3) & ~3);
    if ((u32) heap > end) {
        return NULL;
    }
    remaining = end - (u32) heap;
    if (remaining < 16) {
        return NULL;
    }
    handle = NNS_FndCreateFrmHeapEx(heap + 1, remaining - 16, 0);
    if (handle == NULL) {
        return NULL;
    }
    if (InitHeap(heap, handle) != 0) {
        return heap;
    }
    NNS_FndDestroyFrmHeap(handle);
    return NULL;
}

void NNS_SndHeapDestroy(NNSSndHeap *heap) {
    NNS_SndHeapClear(heap);
    NNS_FndDestroyFrmHeap(heap->mHandle);
}
