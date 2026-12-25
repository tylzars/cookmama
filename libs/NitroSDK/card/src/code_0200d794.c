#include "code_0200d794.h"
#include "code_02004850.h"
#include "code_020084c8.h"
#include "code_0200c768.h"
#include "code_0200ca98.h"

// non-matching: size: 4 bytes smaller (0x94 vs 0x98); 8 words differ (first +0x1c)
s32 func_0200d794(struct Unk0200d794Z *a0) {
    struct Unk0200d794Y *v1;
    s32 v2;
    s32 v3;
    u32 v4;
    u32 v5;

    v1 = (struct Unk0200d794Y *) (&gAccessState);
    v2 = v1->mUnk_1c & ~0x1ff;
    if (v2 == a0->mUnk_08) {
        v3 = v1->mUnk_1c - v2;
        v4 = v1->mUnk_24;
        v5 = 0x200 - v3;
        if (v5 > v4) {
            v5 = v4;
        }
        MI_CpuCopy8((u8 *) a0 + (v3 + 0x20), (void *) v1->mUnk_20, v5);
        v1->mUnk_1c = v1->mUnk_1c + v5;
        v1->mUnk_20 = v1->mUnk_20 + v5;
        v1->mUnk_24 = v1->mUnk_24 - v5;
    }
    return v1->mUnk_24 != 0;
}
