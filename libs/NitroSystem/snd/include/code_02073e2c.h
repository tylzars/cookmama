#pragma once

#include "types.h"
#include "code_020740bc.h"
#include "wireless_library_init_and_messaging.h"

extern OSMessageQueue data_021149f4;
extern CaptureParam sCapParam;

void NNSi_SndCaptureEndSleep(void);
void NNSi_SndCaptureBeginSleep(void);
void NNSi_SndCaptureStop(void);
void NNSi_SndCaptureMain(void);
