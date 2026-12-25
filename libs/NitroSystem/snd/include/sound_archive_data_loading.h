#pragma once

#include "types.h"
#include "code_020730bc.h"
#include "code_02073e2c.h"
#include "code_02074a7c.h"

void SeqDisposeCallback(void *mem, u32 size, void *data1, u32 data2);
void DisposeCallback(void *mem, NNSSndArc *arc, u32 fileId);
SNDWaveArc *LoadWaveArcTable(u32 fileId, NNSSndHeap *heap, BOOL bSetAddr);
