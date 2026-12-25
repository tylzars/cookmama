#include "code_020096f4.h"
#include "code_020084c8.h"
#include "code_02008ea4.h"

s32 func_02009720(struct Unk02009720 *a0, void *a1, s32 a2, s32 a3) {
    MI_CpuCopy8((void *) (a0->mUnk_28 + a2), a1, a3);
    return 0;
}

s32 func_020096f4(struct Unk020096f4 *a0, void *a1, s32 a2, s32 a3) {
    MI_CpuCopy8(a1, (void *) (a0->mUnk_28 + a2), a3);
    return 0;
}
