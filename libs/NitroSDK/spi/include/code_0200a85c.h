#pragma once

#include "types.h"
#include "console_type_detection.h"
#include "touch_panel_calibration_and_sampling.h"

#define SYSTEM_WORK ((OSSystemWork *) HW_MAIN_MEM_SYSTEM)

BOOL TP_GetUserInfo(TPCalibrateParam *calibrate);
