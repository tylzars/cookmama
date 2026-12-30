#pragma once

#include "types.h"
#include "sound_capture_effect.h"

struct NNSSndHeap;

void NNS_SndArcInit(NNSSndArc *arc, u8 *filePath, struct NNSSndHeap *heap, s32 symbolLoadFlag);
