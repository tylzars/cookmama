#pragma once

#include "types.h"
#include "touch_panel_calibration_and_sampling.h"

void TP_RequestAutoSamplingStartAsync(u32 vcount, u16 frequence, TPData *samplingBufs, u32 bufSize);
