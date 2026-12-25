#include "code_020747c8.h"
#include "code_020730bc.h"
#include "code_02075ee4.h"
#include "code_02076874.h"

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
