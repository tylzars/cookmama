#include "code_0207468c.h"
#include "code_020082e8.h"
#include "code_02008ea4.h"
#include "code_020091a8.h"
#include "code_02009990.h"
#include "code_020730bc.h"
#include "code_020740f4.h"
#include "code_02074470.h"
#include "main/code_0202ec14.h"

// non-matching: size: 4 bytes larger (0x8c vs 0x88); 7 words differ (first +0x3c)
void func_0207468c(struct Unk02100c04 *a0, u8 *a1, struct Unk02100ba8B *a2, s32 a3) {
    struct Unk0207468c *v1;

    a0->mUnk_8c = 0;
    a0->mUnk_84 = 0;
    a0->mUnk_88 = 0;
    if (func_02009a64((FSFileID *) (&a0->mUnk_7c), (const char *) a1) == 0) {
        return;
    }
    func_02009c90((struct Unk02009c90 *) (&a0->mUnk_34));
    v1 = &a0->mUnk_7c;
    if (func_02009990(&a0->mUnk_34, v1->mUnk_00, v1->mUnk_04) == 0) {
        return;
    }
    a0->mUnk_30 = 1;
    if (func_02074470(a0, (NNSSndHeap *) a2, a3) != 0) {
        sCurrent = a0;
    }
}
