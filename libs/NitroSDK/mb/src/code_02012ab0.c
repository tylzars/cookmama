#include "code_02012ab0.h"
#include "code_02004b18.h"
#include "code_020066a0.h"
#include "code_02007f70.h"
#include "code_02008ea4.h"
#include "code_0200e04c.h"
#include "code_0200eacc.h"
#include "code_0200efa4.h"
#include "code_020100d4.h"
#include "code_02012298.h"
#include "code_02012770.h"
#include "code_020129bc.h"
#include "code_02013aac.h"
#include "multiboot_cache_and_task_info.h"
#include "multiboot_parent_callback_and_block_info.h"
#include "multiboot_request_data_pieces.h"

void *data_020c6134;

s32 func_02012cc4(void) {
    s32 v1;

    p_mbi_param->mUnk_528 = 0;
    p_mbi_param->mUnk_52a = 0;
    p_mbi_param->mUnk_526 = 0;
    p_mbi_param->mUnk_548 = 0;
    MBi_SetMaxScanTime(0xa);
    if (mbc->mUnk_1320 == 0) {
        do {
            v1 = WM_Initialize(data_020c6134, (WirelessMessageCallback) p_mbi_param->mUnk_508, data_020c6130);
        } while (v1 == 4);
        if (v1 != 2) {
            return 8;
        }
        WM_SetIndCallback((void (*)(void *)) p_mbi_param->mUnk_508);
        p_mbi_param->mUnk_50d = 1;
        return 0;
    }
    WM_SetIndCallback((void (*)(void *))((void (*)()) p_mbi_param->mUnk_508));
    p_mbi_param->mUnk_50d = 1;
    MBi_OnInitializeDone();
    return 0;
}

s32 func_02012ab0(u16 a0) {
    s32 v1;
    s32 (*v3)();
    s32 v10;
    s32 i;

    v1 = OS_DisableInterrupts();
    p_mbi_param->mUnk_32 = a0;
    data_020c6134 = (void *) (((u32) mbc + 0x7d1f) & ~0x1f);
    v3 = mbc->mUnk_14e4;
    MIi_CpuClear16(0, mbc->mUnk_1340, 0x69c0);
    MB_CommSetParentStateCallback((void (*)()) v3);
    mbc->mUnk_1318 = p_mbi_param->mUnk_500 - 6;
    MBi_SetChildMPMaxSize(p_mbi_param->mUnk_502);
    MBi_SetParentPieceBuffer((MbRequestPieceBuf *) mbc->mUnk_1538);
    for (i = 0; i < 0xf; i++) {
        mbc->mUnk_14e8[i] = 0;
        mbc->mUnk_1526[i] = -1;
    }
    mbc->mUnk_1524 = 0;
    MIi_CpuClear16(0, mbc->mUnk_1788, 0x5d40);
    MI_CpuFill8(mbc->mUnk_1754, 0, 0x1e);
    p_mbi_param->mUnk_524 = 1;
    p_mbi_param->mUnk_51c = (s32(*)()) MBi_CommParentCallback;
    p_mbi_param->mUnk_508 = (s32(*)()) MBi_ParentCallback;
    p_mbi_param->mUnk_34 = p_mbi_param->mUnk_500;
    p_mbi_param->mUnk_518 = (p_mbi_param->mUnk_34 + 0x23) & ~0x1f;
    p_mbi_param->mUnk_36 = p_mbi_param->mUnk_502;
    p_mbi_param->mUnk_51a = ((p_mbi_param->mUnk_36 + 0xe) * 0xf + 0x29 & ~0x1f) << 1;
    func_02012298();
    v10 = func_02012cc4();
    OS_RestoreInterrupts(v1);
    mbc->mUnk_74c8 = PXI_IsCallbackReady(0xf, 1);
    return v10;
}
