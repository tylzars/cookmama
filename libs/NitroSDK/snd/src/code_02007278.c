#include "code_02007278.h"
#include "code_02004b18.h"

SNDCommand *sReserveList;

s32 SND_CountFreeCommand(void) {
    s32 v1;
    s32 v2;
    SNDCommand *v3;

    v1 = OS_DisableInterrupts();
    v2 = 0;
    v3 = sFreeList;
    while (v3) {
        v3 = v3->mNext;
        v2++;
    }
    OS_RestoreInterrupts(v1);
    return v2;
}

s32 SND_CountReservedCommand(void) {
    s32 v1;
    s32 v2;
    SNDCommand *v3;

    v1 = OS_DisableInterrupts();
    v2 = 0;
    v3 = sReserveList;
    while (v3) {
        v3 = v3->mNext;
        v2++;
    }
    OS_RestoreInterrupts(v1);
    return v2;
}
