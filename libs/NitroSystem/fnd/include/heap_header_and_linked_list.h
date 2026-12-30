#pragma once

#include "types.h"
#include "sound_fader.h"
#include "sound_heap_internal_sections.h"

#define ARCHIVE_HEADER_SIGNATURE 0x4352414e
#define ARCHIVE_HEADER_BYTE_ORDER 0xfffe
#define ARCHIVE_HEADER_VERSION 0x100
#define BIG_NUMBER_STRUCT_ALLOCATED 1
#define BIG_NUMBER_WORDS_FIXED 2
#define BIG_NUMBER_FREED 0x8000
#define BIG_NUMBER_POOL_ALLOCATED 1
#define BIG_NUMBER_POOL_ABORT 0x4000
#define ARCHIVE_SIGNATURE 0x4352414e
#define ARCHIVE_BYTE_ORDER 0xfffe
#define ARCHIVE_VERSION 0x100
#define ARCHIVE_BLOCK_FAT 0x46415442
#define ARCHIVE_BLOCK_FNT 0x464e5442
#define ARCHIVE_BLOCK_IMAGE 0x46494d47
#define ARCHIVE_BLOCK_HEADER_SIZE 8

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
