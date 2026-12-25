#include "code_0200e794.h"
#include "code_0200ca98.h"
#include "code_0200e04c.h"
#include "code_0200e16c.h"

// non-matching: size: 28 bytes larger (0xc4 vs 0xa8); 15 words differ (first +0x60)
s32 func_0200e794(void) {
    struct Unk0200e16c *v1;
    struct Unk0200f330 *v2;
    s32 v3;

    v1 = ((void *) func_0200e16c());
    if (WMi_CheckInitialized() != 0) {
        return 0;
    }
    DC_InvalidateRange(v1->mUnk_04, 2);
    v2 = v1->mUnk_04;
    v3 = v2->mUnk_00;
    switch (v3) {
        case 9:
            DC_InvalidateRange(&v2->mUnk_182, 2);
            v2 = v1->mUnk_04;
            if (v2->mUnk_182 == 0) {
                return 0;
            }
            DC_InvalidateRange(&v2->mUnk_bc, 2);
            return v1->mUnk_04->mUnk_bc;
        case 0xa:
        case 0xb:
            DC_InvalidateRange(&v2->mUnk_bc, 2);
            return v1->mUnk_04->mUnk_bc;
        default:
            return 0;
    }
}
