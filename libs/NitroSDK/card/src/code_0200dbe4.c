#include "code_0200dbe4.h"
#include "code_02004b18.h"

struct Unk020c556cB *wm9buf;

s32 WM_GetAID(void) {
    s32 v1;
    struct Unk020c556cB *v2;
    s32 v3;

    v1 = OS_DisableInterrupts();
    v2 = wm9buf;
    v3 = v2 ? v2->mUnk_150 : 0;
    OS_RestoreInterrupts(v1);
    return v3;
}

s32 WM_GetConnectedAIDs(void) {
    s32 v1;
    struct Unk020c556cB *v2;
    s32 v3;

    v1 = OS_DisableInterrupts();
    v2 = wm9buf;
    v3 = v2 ? v2->mUnk_14c : 0;
    OS_RestoreInterrupts(v1);
    return (u16) v3;
}
