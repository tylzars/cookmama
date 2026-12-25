#include "code_0200e794.h"
#include "code_0200ca98.h"
#include "code_0200e04c.h"
#include "code_0200e16c.h"

s32 WM_GetLinkLevel(void) {
    struct Unk0200e16c *v1;
    struct Unk0200f330 *v2;
    s32 v3;

    v1 = ((void *) WMi_GetSystemWork());
    if (WMi_CheckInitialized() != 0) {
        return 0;
    }
    DC_InvalidateRange(v1->mStatusArea, 2);
    v2 = v1->mStatusArea;
    v3 = v2->mState;
    switch (v3) {
        case 9:
            DC_InvalidateRange(&v2->mConnectedChildren, 2);
            v2 = v1->mStatusArea;
            if (v2->mConnectedChildren == 0) {
                return 0;
            }
        case 0xa:
        case 0xb:
            DC_InvalidateRange(&v2->mLinkLevel, 2);
            return v1->mStatusArea->mLinkLevel;
        default:
            return 0;
    }
}
