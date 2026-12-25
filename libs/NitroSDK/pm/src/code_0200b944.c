#include "code_0200b944.h"
#include "code_0200b284.h"
#include "code_0200b980.h"
#include "power_request_lock_and_callback.h"

u32 PMi_WriteRegister(u16 registerAddr, u16 data) {
    s32 v1;
    s32 b0;

    v1 = PMi_WriteRegisterAsync(registerAddr, data, (PMCallback) PMi_DummyCallback, &b0);
    if (v1 != 0) {
        return v1;
    }
    PMi_WaitBusy();
    return b0;
}
