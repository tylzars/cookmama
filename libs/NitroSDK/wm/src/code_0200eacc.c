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
    ((struct Unk0200e16c *) ((void *) func_0200e16c()))->mUnk_c8 = (s32(*)())((void (*)()) a0);
    OS_RestoreInterrupts(v1);
    return 0;
}

// non-matching: size, frame: 8 bytes larger (0xe8 vs 0xe0); 12 words differ (first +0xa4)
s32 func_0200eacc(s32 a0, s32 (*a1)(), s32 a2) {
    s32 v1;
    s32 v2;
    struct Unk0200eaccZ b0;
    struct Unk0200eaccY b20;

    if (a1 != 0) {
        MI_CpuFill8(&b0, 0, 0x44);
        b0.mUnk_00 = 0x82;
        b0.mUnk_02 = 0;
        b0.mUnk_04 = 0x19;
        b0.mUnk_06 = a0;
        b0.mUnk_08 = 0;
        b0.mUnk_0c = 0;
        b0.mUnk_10 = 0;
        b20.mUnk_06 = 0xffff;
        b20.mUnk_08 = a2;
        b0.mUnk_12 = 0;
        OS_GetMacAddress(&b20);
    }
    v1 = OS_DisableInterrupts();
    v2 = WMi_CheckInitialized();
    if (v2 != 0) {
        OS_RestoreInterrupts(v1);
        return v2;
    }
    ((struct Unk0200e16c *) ((void *) func_0200e16c()))->mUnk_cc[a0] = a1;
    ((struct Unk0200e16c *) ((void *) func_0200e16c()))->mUnk_10c[a0] = a2;
    if (a1 != 0) {
        b20.mUnk_0e = func_0200dbe4();
        b20.mUnk_0c = func_0200dc18();
        a1(&b0);
    }
    OS_RestoreInterrupts(v1);
    return 0;
}
