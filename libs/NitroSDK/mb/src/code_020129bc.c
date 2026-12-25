#include "code_020129bc.h"
#include "code_02004b18.h"
#include "code_0200e04c.h"
#include "code_0200efa4.h"
#include "code_020145a8.h"
#include "code_0201478c.h"
#include "multiboot_communication.h"

s32 func_02012a50(void) {
    s32 v1;

    v1 = WM_Reset((WirelessMessageCallback) p_mbi_param->mUnk_508);
    MBi_CheckWmErrcode(1, v1);
    if (v1 == 2) {
        v1 = 0;
    }
    return v1;
}

void func_02012a44(void) {
    func_02012a50();
}

u32 func_020129bc(void) {
    s32 v1;
    s32 v2;
    struct Unk020c6138 *v3;

    v1 = 1;
    v2 = OS_DisableInterrupts();
    v3 = p_mbi_param;
    if (v3->mUnk_526 == 0) {
        v3->mUnk_5e4 = 0;
        p_mbi_param->mUnk_526 = v1;
        if (MBi_IsTaskAvailable() != 0) {
            func_020145a8(func_02012a44);
            v1 = 0;
        } else {
            v1 = func_02012a50();
        }
    }
    OS_RestoreInterrupts(v2);
    return v1;
}
