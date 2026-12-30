#pragma once

#include "types.h"
#include "expanded_heap_create_allocate_and_free.h"

// NNSiFndHeapHead.mSignature values, the ASCII tags "EXPH" and "FRMH" of the two heap types.
#define HEAP_SIGNATURE_EXP_HEAP 0x45585048

NNSiFndHeapHead *InitExpHeap(void *startAddress, void *endAddress, u16 optFlag);
