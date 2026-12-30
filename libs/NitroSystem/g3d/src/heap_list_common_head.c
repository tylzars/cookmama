#include "heap_list_common_head.h"
#include "sound_heap_internal_sections.h"

u32 NNS_FndGetSizeForMBlockExpHeap(NNSFndList *block) {
    return PTR_AT(NNSiFndHeapHead, block, -12)->mSignature;
}
