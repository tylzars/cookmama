#include "code_0200a46c.h"
#include "touch_panel_calibration_and_sampling.h"

struct Unk020c4bb4 gTouchPanelState;

void GetLatestRawTouchSample(struct Unk0200a600 *sample) {
    s32 i;
    s32 latest;
    s32 pos;
    struct Unk0200a600 *entry;

    sample->mUnk_06 = 3;
    latest = gTouchPanelState.mUnk_0c;
    if (gTouchPanelState.mUnk_0e == 1 || gTouchPanelState.mUnk_14 == 1) {
        *sample = gTouchPanelState.mUnk_10[latest];
        return;
    }
    for (i = 0; i < gTouchPanelState.mUnk_0e && i < gTouchPanelState.mUnk_14 - 1; i++) {
        pos = latest - i;
        if (pos < 0) {
            pos += gTouchPanelState.mUnk_14;
        }
        entry = &gTouchPanelState.mUnk_10[pos];
        if (entry->mUnk_04 == 0) {
            *sample = *entry;
            return;
        }
        if ((sample->mUnk_06 & 1) != 0 && (entry->mUnk_06 & 1) == 0) {
            sample->mUnk_00 = entry->mUnk_00;
            if (i != 0) {
                sample->mUnk_06 &= ~1;
            }
        }
        if ((sample->mUnk_06 & 2) != 0 && (entry->mUnk_06 & 2) == 0) {
            sample->mUnk_02 = entry->mUnk_02;
            if (i != 0) {
                sample->mUnk_06 &= ~2;
            }
        }
        if (sample->mUnk_06 == 0) {
            sample->mUnk_04 = 1;
            return;
        }
    }
    sample->mUnk_04 = 1;
}

void GetLatestTouchSample(void *sample) {
    GetLatestRawTouchSample(sample);
    TP_GetCalibratedPoint(sample, sample);
}
