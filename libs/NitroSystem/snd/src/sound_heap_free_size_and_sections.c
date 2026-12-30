#include "sound_heap_free_size_and_sections.h"
#include "sound_system_init_and_update.h"
#include "heap_header_and_linked_list.h"
#include "heap_frame_allocator.h"

u32 GetSoundHeapAllocatableSize(NNSSndHeap *heap) {
    u32 size;

    size = NNS_FndGetAllocatableSizeForFrmHeapEx(heap->mHandle, 0x20);
    if (size < 0x20) {
        return 0;
    }
    return (size - 0x20) & ~0x1f;
}

void InitHeapSection(NNSFndList *list) {
    NNS_FndInitList(list, 0);
}
