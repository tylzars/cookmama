#pragma once

#include "types.h"
#include "code_02076874.h"

NNSFndHeapHandle NNS_FndCreateFrmHeapEx(void *startAddress, u32 size, u16 optFlag);
void FreeTail(NNSiFndHeapHead *heap);
void FreeHead(NNSiFndHeapHead *heap);
