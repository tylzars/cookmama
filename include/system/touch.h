#pragma once

#include "types.h"
#include "touch_panel_calibration_and_sampling.h"
#include "wireless/wireless_session.h"
#include "cooking/recipes_and_cooking_progress.h"
#include "menu/step_select.h"
#include "menu/result.h"
#include "steps/pour_pot.h"
#include "steps/separate_sprouts.h"

struct TouchState;
struct TouchPoint;

extern u8 gTouchSampling;
extern u8 gTouchMoveBits;
extern struct TouchState gTouch;
extern TPData gTouchSampleBuffer[];

void UpdateTouchMoveBits(void);
struct TouchPoint *GetPressedTouch(void);
struct TouchState *GetTouch(void);
void UpdateTouch(void);
u8 *StartTouchSampling(void);
u8 *InitTouchPanel(void);
