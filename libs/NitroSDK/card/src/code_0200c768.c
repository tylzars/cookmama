#include "code_0200c768.h"
#include "code_02004850.h"
#include "code_02004b18.h"

s32 data_020c4c9c;

void CARD_Enable(s32 enable) {
    data_020c4c9c = enable;
}

s32 CARDi_WaitAsync(void) {
    struct Unk0200c768Y *v1;
    s32 v2;
    struct Unk0200c768Z *v3;

    v1 = (struct Unk0200c768Y *) (&gAccessState);
    v2 = OS_DisableInterrupts();
    if ((v1->mUnk_114 & 4) != 0) {
        v3 = &v1->mUnk_10c;
        do {
            OS_SleepThread((OSThreadQueue *) v3);
        } while ((v1->mUnk_114 & 4) != 0);
    }
    OS_RestoreInterrupts(v2);
    return *v1->mUnk_00 == 0;
}
