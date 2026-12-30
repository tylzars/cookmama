#pragma once

#include "types.h"
#include "sound_fader_update_and_sequence_info.h"
#include "sound_heap_internal_sections.h"

// Mask of the option flags in NNSiFndHeapHead.mAttribute; bit 0 makes the heap clear the memory it hands out.
#define HEAP_OPTION_FLAG_MASK 0xff

void *NNS_FndGetPrevListObject(NNSFndList *list, void *object);
void *NNS_FndGetNextListObject(NNSFndList *list, void *object);
void NNS_FndRemoveListObject(NNSFndList *list, void *object);
void NNS_FndInsertListObject(NNSFndList *list, void *target, void *object);
void NNS_FndPrependListObject(NNSFndList *list, void *object);
void NNS_FndAppendListObject(NNSFndList *list, void *object);
void SetFirstObject(NNSFndList *list, void *object);
void NNS_FndInitList(NNSFndList *list, u16 offset);
void NNSi_FndFinalizeHeap(NNSiFndHeapHead *heap);
void NNSi_FndInitHeapHead(NNSiFndHeapHead *heap, u32 signature, void *heapStart, void *heapEnd, u16 optFlag);
NNSFndList *FindListContainHeap(NNSiFndHeapHead *heap);
NNSiFndHeapHead *FindContainHeap(NNSFndList *list, const void *memBlock);
