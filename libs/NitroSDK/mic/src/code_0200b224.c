#include "code_0200b224.h"
#include "code_0200b284.h"

s32 PMi_PreSleepCallbackList;
s32 PMi_PostSleepCallbackList;

void PM_PrependPreSleepCallback(PMSleepCallbackInfo *info) {
    PMi_PrependList((PMSleepCallbackInfo **) (&PMi_PreSleepCallbackList), info);
}

void PM_AppendPostSleepCallback(PMSleepCallbackInfo *info) {
    PMi_AppendList((PMSleepCallbackInfo **) (&PMi_PostSleepCallbackList), info);
}

void PM_DeletePreSleepCallback(PMSleepCallbackInfo *info) {
    PMi_DeleteList((PMSleepCallbackInfo **) (&PMi_PreSleepCallbackList), info);
}

void PM_DeletePostSleepCallback(PMSleepCallbackInfo *info) {
    PMi_DeleteList((PMSleepCallbackInfo **) (&PMi_PostSleepCallbackList), info);
}
