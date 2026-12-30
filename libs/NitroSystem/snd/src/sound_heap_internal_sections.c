#include "sound_heap_internal_sections.h"

void NNS_FndInitList(NNSFndList *list, u16 offset);
void InitHeapSection(NNSFndList *list);
void NNS_FndAppendListObject(NNSFndList *list, void *object);
void *NNS_FndAllocFromFrmHeapEx(NNSFndHeapHandle heap, u32 size, int alignment);
s32 SND_GetCurrentCommandTag(void);
BOOL SND_FlushCommand(u32 flags);
void SND_WaitForCommandProc(u32 tag);

BOOL InitHeap(NNSSndHeap *heap, void *handle) {
    NNS_FndInitList(&heap->mSectionList, 12);
    heap->mHandle = handle;
    return NewSection(heap) != 0;
}

BOOL NewSection(NNSSndHeap *heap) {
    NNSSndHeapSection *newSection;

    newSection = NNS_FndAllocFromFrmHeapEx(heap->mHandle, 0x14, 4);
    if (newSection == NULL) {
        return FALSE;
    }
    InitHeapSection(&newSection->mBlockList);
    NNS_FndAppendListObject(&heap->mSectionList, newSection);
    return TRUE;
}

void EraseSync(void) {
    u32 pendingTag;

    pendingTag = SND_GetCurrentCommandTag();
    SND_FlushCommand(1);
    SND_WaitForCommandProc(pendingTag);
}
