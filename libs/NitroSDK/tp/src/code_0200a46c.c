#include "code_0200a46c.h"
#include "touch_panel_calibration_and_sampling.h"

struct Unk020c4bb4 gTouchPanelState;

void GetLatestRawTouchSample(struct Unk0200a600 *sample) {
    s32 i;
    s32 latest;
    s32 pos;
    struct Unk0200a600 *entry;

    sample->mValidity = 3;
    latest = gTouchPanelState.mAutoSampleIndex;
    if (gTouchPanelState.mFrequence == 1 || gTouchPanelState.mAutoSampleBufferCount == 1) {
        *sample = gTouchPanelState.mAutoSampleBuffer[latest];
        return;
    }
    for (i = 0; i < gTouchPanelState.mFrequence && i < gTouchPanelState.mAutoSampleBufferCount - 1; i++) {
        pos = latest - i;
        if (pos < 0) {
            pos += gTouchPanelState.mAutoSampleBufferCount;
        }
        entry = &gTouchPanelState.mAutoSampleBuffer[pos];
        if (entry->mTouch == 0) {
            *sample = *entry;
            return;
        }
        if ((sample->mValidity & 1) != 0 && (entry->mValidity & 1) == 0) {
            sample->mX = entry->mX;
            if (i != 0) {
                sample->mValidity &= ~1;
            }
        }
        if ((sample->mValidity & 2) != 0 && (entry->mValidity & 2) == 0) {
            sample->mY = entry->mY;
            if (i != 0) {
                sample->mValidity &= ~2;
            }
        }
        if (sample->mValidity == 0) {
            sample->mTouch = 1;
            return;
        }
    }
    sample->mTouch = 1;
}

void GetLatestTouchSample(void *sample) {
    GetLatestRawTouchSample(sample);
    TP_GetCalibratedPoint(sample, sample);
}
