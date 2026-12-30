#pragma once

#include "types.h"
#include "heap_frame_allocator.h"

NNSFndHeapHandle NNS_FndCreateFrmHeapEx(void *startAddress, u32 size, u16 optFlag);
void FreeTail(NNSiFndHeapHead *heap);
void FreeHead(NNSiFndHeapHead *heap);
