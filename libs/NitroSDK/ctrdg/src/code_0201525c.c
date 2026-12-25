#include "code_0201525c.h"
#include "cartridge_init_and_removal_handling.h"
#include "code_02007f64.h"
#include "code_02007f70.h"
#include "code_02014cf0.h"

s32 (*data_020c6180)(s32);

s32 data_020c617c;

void CTRDG_Init(void) {
    if (data_020c617c != 0) {
        return;
    }
    data_020c617c = 1;
    CTRDGi_InitCommon();
    PXI_Init();
    while (!PXI_IsCallbackReady(13, 1)) {
    }
    PXI_SetFifoRecvCallback(13, CTRDGi_CallbackForInitModuleInfo);
    InitModuleInfo();
    PXI_SetFifoRecvCallback(13, 0);
    PXI_SetFifoRecvCallback(13, CTRDGi_PulledOutCallback);
    data_020c6180 = 0;
}
