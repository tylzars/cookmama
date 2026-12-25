#include "code_020739e0.h"
#include "code_02006db8.h"
#include "code_020730bc.h"
#include "main/code_0202ec14.h"

void func_02073a10(NNSSndSeqPlayer **a0, int a1) {
    struct Unk021140a4 *v1;

    v1 = *((struct Unk021140a4 **) a0);
    if (!v1) {
        return;
    }
    SND_SetPlayerChannelPriority(v1->mUnk_3c, a1);
}

void func_020739e0(struct Unk020739e0B **a0, s32 a1) {
    struct Unk020739e0B *v1;

    v1 = *a0;
    if (!v1) {
        return;
    }
    SND_SetPlayerTempoRatio(v1->mUnk_3c, a1);
}
