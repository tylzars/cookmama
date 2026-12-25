#pragma once

#include "types.h"
#include "code_020730bc.h"
#include "code_02074a7c.h"
#include "code_020751ac.h"

SNDWaveArc *LoadWaveArc(u32 fileId, NNSSndHeap *heap, BOOL bSetAddr);
SNDBankData *LoadBank(u32 fileId, NNSSndHeap *heap, BOOL bSetAddr);
NNSSndSeqArc *LoadSeqArc(u32 fileId, NNSSndHeap *heap, BOOL bSetAddr);
NNSSndSeqData *LoadSeq(u32 fileId, NNSSndHeap *heap, BOOL bSetAddr);
