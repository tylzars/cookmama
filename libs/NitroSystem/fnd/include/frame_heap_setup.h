#pragma once

#include "types.h"
#include "heap_frame_allocator.h"

#define HEAP_SIGNATURE_FRAME_HEAP 0x46524d48

NNSiFndHeapHead *InitFrameHeap(void *startAddress, void *endAddress, u16 optFlag);
