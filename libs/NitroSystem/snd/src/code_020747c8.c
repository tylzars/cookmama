#include "code_020747c8.h"
#include "code_020730bc.h"
#include "code_02075ee4.h"
#include "code_02076874.h"

u32 func_020747d8(NNSSndHeap *a0) {
    u32 v1;

    v1 = NNS_FndGetAllocatableSizeForFrmHeapEx(a0->mHandle, 0x20);
    if (v1 < 0x20) {
        return 0;
    }
    return (v1 - 0x20) & ~0x1f;
}

void InitHeapSection(NNSFndList *list) {
    NNS_FndInitList(list, 0);
}
