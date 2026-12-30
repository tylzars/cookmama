#include "wireless_callback_registration.h"
#include "thread_scheduler.h"
#include "reset_owner_info_and_mac_address.h"
#include "archive_register_load_and_async_end.h"
#include "wireless_library_init_and_messaging.h"
#include "wireless_link_level.h"
#include "wireless_scan_end.h"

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
        MI_CpuFill8(&message, 0, sizeof(struct WMPortRecvCallback));
        message.mCommand = WIRELESS_REQUEST_ID_PORT_DATA;
        message.mResultCode = 0;
        message.mState = WIRELESS_STATE_PORT_CALLBACK_SET;
        message.mPort = port;
        message.mRecvBuf = 0;
        message.mData = 0;
        message.mLength = 0;
        messageTail.mSeqNo = WIRELESS_SEQ_NO_NONE;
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
