#pragma once

#include "types.h"
#include "sound_system_init_and_update.h"
#include "sound_stream_and_sequence_player_setup.h"
#include "sound_heap_internal_sections.h"

// The header before each block NNS_SndHeapAlloc returns: its link, size, dispose callback and data.
typedef struct NNSSndHeapBlock {
    /* 00 */ NNSFndLink mLink;
    /* 08 */ u32 mSize;
    /* 0c */ NNSSndHeapDisposeCallback mCallback;
    /* 10 */ void *mData1;
    /* 14 */ u32 mData2;
    /* 18 */ u8 mPadding[8];
} NNSSndHeapBlock;

s32 NNS_SndHeapSaveState(NNSSndHeap *heap);
void *NNS_SndHeapAlloc(NNSSndHeap *heap, u32 size, NNSSndHeapDisposeCallback callback, void *data1, u32 data2);
