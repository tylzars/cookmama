#pragma once

#include "types.h"
#include "code_020730bc.h"
#include "code_020751ac.h"
#include "code_02075720.h"

// Pointer to the T that starts offset bytes after base.
#define PTR_AT(T, base, offset) ((T *) ((offset) + (u8 *) (base)))

NNSSndSeqArcSeqInfo *NNSi_SndSeqArcGetSeqInfo(NNSSndSeqArc *archive, s32 entry);
u32 NNSi_SndFaderIsFinished(NNSSndFader *fade);
void NNSi_SndFaderUpdate(NNSSndFader *fade);
