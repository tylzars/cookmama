#include "code_0200eacc.h"
#include "code_02004850.h"
#include "code_0200622c.h"
#include "code_02008ea4.h"
#include "wireless_library_init_and_messaging.h"
#include "code_0200e794.h"

s32 WM_SetIndCallback(void (*callback)(void *)) {
    s32 enabled;
    s32 result;

    enabled = OS_DisableInterrupts();
    result = WMi_CheckInitialized();
    if (result != 0) {
        OS_RestoreInterrupts(enabled);
        return result;
    }
    WMi_GetSystemWork()->mIndicationCallback = callback;
    OS_RestoreInterrupts(enabled);
    return 0;
}

s32 WM_SetPortCallback(s32 port, void (*callback)(), void *arg) {
    s32 enabled;
    s32 result;
    WMArm9Buf *work;
    struct PortMessageHead message;
    struct PortMessageTail messageTail;

    if (callback != NULL) {
        MI_CpuFill8(&message, 0, 0x44);
        message.mCommand = 0x82;
        message.mResultCode = 0;
        message.mState = 0x19;
        message.mPort = port;
        message.mRecvBuf = 0;
        message.mData = 0;
        message.mLength = 0;
        messageTail.mSeqNo = 0xffff;
        messageTail.mArg = arg;
        message.mAid = 0;
        OS_GetMacAddress(&messageTail);
    }
    enabled = OS_DisableInterrupts();
    result = WMi_CheckInitialized();
    if (result != 0) {
        OS_RestoreInterrupts(enabled);
        return result;
    }
    work = WMi_GetSystemWork();
    work->mPortCallbacks[port] = callback;
    work->mPortCallbackArgs[port] = arg;
    if (callback != NULL) {
        messageTail.mConnectedAids = WM_GetConnectedAIDs();
        messageTail.mOwnIndex = WM_GetAID();
        callback(&message);
    }
    OS_RestoreInterrupts(enabled);
    return 0;
}
