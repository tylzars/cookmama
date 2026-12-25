#include "code_0200b224.h"
#include "code_0200b284.h"

s32 PMi_PreSleepCallbackList;
s32 PMi_PostSleepCallbackList;

void func_0200b26c(PMSleepCallbackInfo *a0) {
    PMi_PrependList((PMSleepCallbackInfo **) (&PMi_PreSleepCallbackList), a0);
}

void func_0200b254(PMSleepCallbackInfo *a0) {
    PMi_AppendList((PMSleepCallbackInfo **) (&PMi_PostSleepCallbackList), a0);
}

void func_0200b23c(PMSleepCallbackInfo *a0) {
    PMi_DeleteList((PMSleepCallbackInfo **) (&PMi_PreSleepCallbackList), a0);
}

void func_0200b224(PMSleepCallbackInfo *a0) {
    PMi_DeleteList((PMSleepCallbackInfo **) (&PMi_PostSleepCallbackList), a0);
}
