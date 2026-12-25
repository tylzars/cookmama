#pragma once

#include "types.h"
#include "code_0200b284.h"

extern s32 PMi_PostSleepCallbackList;
extern s32 PMi_PreSleepCallbackList;

void PM_DeletePostSleepCallback(PMSleepCallbackInfo *info);
void PM_DeletePreSleepCallback(PMSleepCallbackInfo *info);
void PM_AppendPostSleepCallback(PMSleepCallbackInfo *info);
void PM_PrependPreSleepCallback(PMSleepCallbackInfo *info);
