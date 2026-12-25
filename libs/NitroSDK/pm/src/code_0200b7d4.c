#include "code_0200b7d4.h"
#include "code_0200b284.h"
#include "code_0200b810.h"
#include "power_request_lock_and_callback.h"

u32 PM_SetBackLight(u32 target, u32 powerSwitch) {
    s32 v1;
    s32 b0;

    v1 = PM_SetBackLightAsync(target, powerSwitch, (PMCallback) PMi_DummyCallback, &b0);
    if (v1 != 0) {
        return v1;
    }
    PMi_WaitBusy();
    return b0;
}
