#include "code_020139d4.h"
#include "code_020129bc.h"

// non-matching: size: 48 bytes smaller (0xa8 vs 0xd8); 22 words differ (first +0x28)
void func_020139d4(struct Unk020139d4 *a0) {
    s32 v1;

    if (a0->mUnk_02 != 0) {
        return;
    }
    v1 = a0->mUnk_04;
    if (v1 > 0x15) {
        if (v1 > 0x1a) {
            return;
        }
        if (v1 < 0x19) {
            return;
        }
        if (v1 == 0x19) {
        }
    } else {
        if (v1 < 0x15) {
            if (v1 > 9) {
                return;
            }
            if (v1 < 7) {
                return;
            }
            if (v1 == 7) {
                return;
            }
            return;
        }
        p_mbi_param->mUnk_51c(9, a0);
    }
}
