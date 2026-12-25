#include "code_0200a46c.h"
#include "touch_panel_calibration_and_sampling.h"

// non-matching: size: 20 bytes larger (0x188 vs 0x174); 58 words differ (first +0x18)
void func_0200a48c(struct Unk0200a48c *a0) {
    s32 v1;
    struct Unk0200a600 *v2;
    s32 v3;
    s32 v4;
    u16 *v5;
    s32 v6;
    s32 v7;
    s32 v8;
    s32 v9;
    struct Unk0200a600 *v10;
    struct Unk0200a600 *v11;
    s32 v12;
    s32 v13;

    a0->mUnk_06 = 3;
    v1 = gTouchPanelState.mUnk_0c;
    if (gTouchPanelState.mUnk_0e == 1 || gTouchPanelState.mUnk_14 == 1) {
        v2 = gTouchPanelState.mUnk_10;
        v3 = v2[v1].mUnk_02;
        a0->mUnk_00 = v2[v1].mUnk_00;
        a0->mUnk_02 = v3;
        v4 = v2[v1].mUnk_06;
        a0->mUnk_04 = v2[v1].mUnk_04;
        a0->mUnk_06 = v4;
        return;
    }
    v5 = &a0->mUnk_06;
    v6 = 0;
    while (TRUE) {
        v7 = gTouchPanelState.mUnk_0e;
        if (v6 < v7) {
            v8 = gTouchPanelState.mUnk_14;
            if (v6 < v8 - 1) {
                v9 = v1 - v6;
                v10 = gTouchPanelState.mUnk_10;
                if (v9 < 0) {
                    v9 += v8;
                }
                v11 = &v10[v9];
                if (v11->mUnk_04 == 0) {
                    break;
                }
                if ((a0->mUnk_06 & 1) != 0 && (v11->mUnk_06 & 1) == 0) {
                    a0->mUnk_00 = v11->mUnk_00;
                    if (v6 != 0) {
                        *v5 = *v5 & ~1;
                    }
                }
                if ((a0->mUnk_06 & 2) != 0 && (v11->mUnk_06 & 2) == 0) {
                    a0->mUnk_02 = v11->mUnk_02;
                    if (v6 != 0) {
                        *v5 = *v5 & ~2;
                    }
                }
                if (a0->mUnk_06 == 0) {
                    a0->mUnk_04 = 1;
                    return;
                }
                v6++;
                continue;
            }
            a0->mUnk_04 = 1;
            return;
        }
        a0->mUnk_04 = 1;
        return;
    }
    v12 = v11->mUnk_02;
    a0->mUnk_00 = v11->mUnk_00;
    a0->mUnk_02 = v12;
    v13 = v11->mUnk_06;
    a0->mUnk_04 = v11->mUnk_04;
    a0->mUnk_06 = v13;
}

void func_0200a46c(void *a0) {
    func_0200a48c(a0);
    TP_GetCalibratedPoint(a0, a0);
}
