#pragma once

#include "types.h"
#include "code_020740bc.h"

struct NNSSndHeap;

void NNS_SndArcInit(NNSSndArc *arc, u8 *filePath, struct NNSSndHeap *heap, s32 symbolLoadFlag);
