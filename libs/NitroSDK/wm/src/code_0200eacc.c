#include "code_0200eacc.h"
#include "code_02004b18.h"
#include "code_0200622c.h"
#include "code_02008ea4.h"
#include "code_0200dbe4.h"
#include "code_0200e04c.h"
#include "code_0200e16c.h"
#include "code_0200e794.h"

s32 WM_SetIndCallback(void (*a0)(void *)) {
    s32 v1;
    s32 v2;

    v1 = OS_DisableInterrupts();
    v2 = WMi_CheckInitialized();
    if (v2 != 0) {
        OS_RestoreInterrupts(v1);
        return v2;
    }
    ((struct Unk0200e16c *) ((void *) WMi_GetSystemWork()))->mIndicationCallback = a0;
    OS_RestoreInterrupts(v1);
    return 0;
}

s32 WM_SetPortCallback(s32 port, void (*callback)(), s32 arg) {
    s32 v1;
    s32 v2;
    struct Unk0200e16c *v3;
    struct Unk0200eaccZ b0;
    struct Unk0200eaccY b20;

    if (callback != 0) {
        MI_CpuFill8(&b0, 0, 0x44);
        b0.mUnk_00 = 0x82;
        b0.mUnk_02 = 0;
        b0.mUnk_04 = 0x19;
        b0.mUnk_06 = port;
        b0.mUnk_08 = 0;
        b0.mUnk_0c = 0;
        b0.mUnk_10 = 0;
        b20.mUnk_06 = 0xffff;
        b20.mUnk_08 = arg;
        b0.mUnk_12 = 0;
        OS_GetMacAddress(&b20);
    }
    v1 = OS_DisableInterrupts();
    v2 = WMi_CheckInitialized();
    if (v2 != 0) {
        OS_RestoreInterrupts(v1);
        return v2;
    }
    v3 = ((void *) WMi_GetSystemWork());
    v3->mPortCallbacks[port] = callback;
    v3->mPortCallbackArgs[port] = arg;
    if (callback != 0) {
        b20.mUnk_0e = WM_GetConnectedAIDs();
        b20.mUnk_0c = WM_GetAID();
        callback(&b0);
    }
    OS_RestoreInterrupts(v1);
    return 0;
}
