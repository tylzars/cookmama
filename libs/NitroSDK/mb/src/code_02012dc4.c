#include "code_02012dc4.h"
#include "code_02012e68.h"
#include "multiboot_communication.h"
#include "code_0200e04c.h"

u32 OS_DisableInterrupts(void);
u32 OS_RestoreInterrupts(u32 a);
extern struct MBiParam *p_mbi_param;

// Sets the send size and child limit before the parent starts; returns 0 when the start-up already ran or they do not
// fit.
u32 MB_SetParentCommParam(u32 sendDataSize, u32 maxChildren) {
    u32 savedInterrupts;
    savedInterrupts = OS_DisableInterrupts();
    if (p_mbi_param->mMbIsStarted != 0) {
        OS_RestoreInterrupts(savedInterrupts);
        return 0;
    }
    if (MBi_IsCommSizeValid(sendDataSize, MULTIBOOT_PARENT_RECEIVE_DATA_SIZE, maxChildren) == 0) {
        OS_RestoreInterrupts(savedInterrupts);
        return 0;
    }
    p_mbi_param->mMaxChildren = maxChildren;
    p_mbi_param->mSendDataSize = sendDataSize;
    p_mbi_param->mReceiveDataSize = MULTIBOOT_PARENT_RECEIVE_DATA_SIZE;
    OS_RestoreInterrupts(savedInterrupts);
    return 1;
}
