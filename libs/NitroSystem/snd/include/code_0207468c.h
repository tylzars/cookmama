#pragma once

#include "types.h"

struct NNSSndHeap;
struct Unk02100c04;

void NNS_SndArcInit(struct Unk02100c04 *arc, u8 *filePath, struct NNSSndHeap *heap, s32 symbolLoadFlag);
