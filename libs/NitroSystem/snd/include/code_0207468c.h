#pragma once

#include "types.h"
#include "code_02073e2c.h"

struct NNSSndHeap;

void NNS_SndArcInit(NNSSndArc *arc, u8 *filePath, struct NNSSndHeap *heap, s32 symbolLoadFlag);
