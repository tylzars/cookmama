#pragma once

#include "types.h"
#include "sound_system_init_and_update.h"

void InitHeapSection(NNSFndList *list);
u32 GetSoundHeapAllocatableSize(NNSSndHeap *heap);
