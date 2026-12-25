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

u16 data_020c6130;
MBiParam *p_mbi_param;
struct Unk020c613cB *mbc;

void *data_020c6134;

s32 MBi_StartCommon(void) {
    s32 v1;

    p_mbi_param->mMPStarted = 0;
    p_mbi_param->mConnectedAids = 0;
    p_mbi_param->mResetting = 0;
    p_mbi_param->mGname[8] = 0;
    MBi_SetMaxScanTime(0xa);
    if (mbc->mUnk_1320 == 0) {
        do {
            v1 = WM_Initialize(data_020c6134, p_mbi_param->mCommandCallback, data_020c6130);
        } while (v1 == 4);
        if (v1 != 2) {
            return 8;
        }
        WM_SetIndCallback((void (*)(void *)) p_mbi_param->mCommandCallback);
        p_mbi_param->mMbIsStarted = 1;
        return 0;
    }
    WM_SetIndCallback((void (*)(void *)) p_mbi_param->mCommandCallback);
    p_mbi_param->mMbIsStarted = 1;
    MBi_OnInitializeDone();
    return 0;
}

s32 MBi_StartParentCore(u16 channel) {
    s32 v1;
    void (*v3)(s32, s32, s32);
    s32 v10;
    s32 i;

    v1 = OS_DisableInterrupts();
    p_mbi_param->mChannel = channel;
    data_020c6134 = (void *) (((u32) mbc + 0x7d1f) & ~0x1f);
    v3 = mbc->mUnk_14e4;
    MIi_CpuClear16(0, mbc->mUnk_1340, 0x69c0);
    MB_CommSetParentStateCallback(v3);
    mbc->mUnk_1318 = p_mbi_param->mSendDataSize - 6;
    MBi_SetChildMPMaxSize(p_mbi_param->mReceiveDataSize);
    MBi_SetParentPieceBuffer(&mbc->mUnk_1538);
    for (i = 0; i < 0xf; i++) {
        mbc->mUnk_14e8[i] = 0;
        mbc->mUnk_1526[i] = -1;
    }
    mbc->mUnk_1524 = 0;
    MIi_CpuClear16(0, mbc->mUnk_1788, 0x5d40);
    MI_CpuFill8(mbc->mUnk_1754, 0, 0x1e);
    p_mbi_param->mMode = 1;
    p_mbi_param->mCallback = (void (*)(s32, void *)) MBi_CommParentCallback;
    p_mbi_param->mCommandCallback = MBi_ParentCallback;
    p_mbi_param->mParentMaxSize = p_mbi_param->mSendDataSize;
    p_mbi_param->mSendBufferSize = (p_mbi_param->mParentMaxSize + 0x23) & ~0x1f;
    p_mbi_param->mChildMaxSize = p_mbi_param->mReceiveDataSize;
    p_mbi_param->mReceiveBufferSize = ((p_mbi_param->mChildMaxSize + 0xe) * 0xf + 0x29 & ~0x1f) << 1;
    MB_InitSendGameInfoStatus();
    v10 = MBi_StartCommon();
    OS_RestoreInterrupts(v1);
    mbc->mUnk_74c8 = PXI_IsCallbackReady(0xf, 1);
    return v10;
}
