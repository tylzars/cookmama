#include "bank_and_wave_dispose_callbacks.h"
#include "sound_player_channel_and_data_commands.h"
#include "wave_data_and_bank_access.h"
#include "sound_capture_effect.h"
#include "wave_loading_and_sound_heap_creation.h"
#include "wave_archive_table_load_and_dispose.h"

void BankDisposeCallback(void *mem, u32 size, void *data1, u32 data2) {
    DisposeCallback(mem, data1, data2);
    SND_InvalidateBankData(mem, (u8 *) mem + size);
    SND_DestroyBank(mem);
}

void WaveArcDisposeCallback(void *mem, u32 size, void *data1, u32 data2) {
    DisposeCallback(mem, data1, data2);
    SND_InvalidateWaveData(mem, (u8 *) mem + size);
    SND_DestroyWaveArc(mem);
}
