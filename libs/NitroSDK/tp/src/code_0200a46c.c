#include "code_0200a46c.h"
#include "touch_panel_calibration_and_sampling.h"

struct Unk020c4bb4 gTouchPanelState;

void func_0200a48c(struct Unk0200a600 *a0) {
    s32 v1;
    s32 v2;
    s32 v3;
    struct Unk0200a600 *v4;

    a0->mUnk_06 = 3;
    v2 = gTouchPanelState.mUnk_0c;
    if (gTouchPanelState.mUnk_0e == 1 || gTouchPanelState.mUnk_14 == 1) {
        *a0 = gTouchPanelState.mUnk_10[v2];
        return;
    }
    for (v1 = 0; v1 < gTouchPanelState.mUnk_0e && v1 < gTouchPanelState.mUnk_14 - 1; v1++) {
        v3 = v2 - v1;
        if (v3 < 0) {
            v3 += gTouchPanelState.mUnk_14;
        }
        v4 = &gTouchPanelState.mUnk_10[v3];
        if (v4->mUnk_04 == 0) {
            *a0 = *v4;
            return;
        }
        if ((a0->mUnk_06 & 1) != 0 && (v4->mUnk_06 & 1) == 0) {
            a0->mUnk_00 = v4->mUnk_00;
            if (v1 != 0) {
                a0->mUnk_06 &= ~1;
            }
        }
        if ((a0->mUnk_06 & 2) != 0 && (v4->mUnk_06 & 2) == 0) {
            a0->mUnk_02 = v4->mUnk_02;
            if (v1 != 0) {
                a0->mUnk_06 &= ~2;
            }
        }
        if (a0->mUnk_06 == 0) {
            a0->mUnk_04 = 1;
            return;
        }
    }
    a0->mUnk_04 = 1;
}

void func_0200a46c(void *a0) {
    func_0200a48c(a0);
    TP_GetCalibratedPoint(a0, a0);
}
