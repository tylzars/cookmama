#pragma once

#include "types.h"
#include "console_type_detection.h"
#include "touch_panel_calibration_and_sampling.h"

#define TOUCH_VALIDITY_INVALID 3
#define TOUCH_FLAG_AUTO_ON (1 << TP_REQUEST_COMMAND_AUTO_ON)
#define TOUCH_FLAG_AUTO_OFF (1 << TP_REQUEST_COMMAND_AUTO_OFF)
#define TOUCH_SCREEN_MAX_X 0xff
#define TOUCH_SCREEN_MAX_Y 0xbf
#define MICROPHONE_BUFFER_ALIGNMENT_MASK 0x1f
#define MICROPHONE_MIN_SAMPLING_RATE 0x400
#define POWER_SWITCH_OFF 0
#define POWER_SWITCH_ON 1

#define SYSTEM_WORK ((OSSystemWork *) HW_MAIN_MEM_SYSTEM)

BOOL TP_GetUserInfo(TPCalibrateParam *calibrate);
