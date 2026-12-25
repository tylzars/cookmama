#include "code_0200ba00.h"
#include "code_0200b284.h"
#include "code_0200ba3c.h"
#include "power_request_lock_and_callback.h"

u32 PMi_ReadRegister(u16 registerAddr, u16 *buffer) {
    s32 v1;
    s32 b0;

    v1 = PMi_ReadRegisterAsync(registerAddr, buffer, (PMCallback) PMi_DummyCallback, &b0);
    if (v1 != 0) {
        return v1;
    }
    PMi_WaitBusy();
    return b0;
}
