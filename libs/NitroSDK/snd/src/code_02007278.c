#include "code_02007278.h"
#include "code_02004b18.h"

struct Unk020c2f6c *sReserveList;

s32 SND_CountFreeCommand(void) {
    s32 v1;
    s32 v2;
    struct Unk020c4a28 *v3;

    v1 = OS_DisableInterrupts();
    v2 = 0;
    v3 = sFreeList.mUnk_00;
    while (v3) {
        v3 = v3->mUnk_00;
        v2++;
    }
    OS_RestoreInterrupts(v1);
    return v2;
}

s32 SND_CountReservedCommand(void) {
    s32 v1;
    s32 v2;
    struct Unk020c2f6c *v3;

    v1 = OS_DisableInterrupts();
    v2 = 0;
    v3 = sReserveList;
    while (v3) {
        v3 = v3->mUnk_00;
        v2++;
    }
    OS_RestoreInterrupts(v1);
    return v2;
}
