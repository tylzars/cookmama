#pragma once

#include "types.h"
#include "sound_system_init_and_update.h"
#include "sound_capture_effect.h"
#include "wave_loading_and_sound_heap_creation.h"

void SeqDisposeCallback(void *mem, u32 size, void *data1, u32 data2);
void DisposeCallback(void *mem, NNSSndArc *arc, u32 fileId);
SNDWaveArc *LoadWaveArcTable(u32 fileId, NNSSndHeap *heap, BOOL bSetAddr);
