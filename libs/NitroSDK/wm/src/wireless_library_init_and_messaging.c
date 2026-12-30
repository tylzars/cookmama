#include "wireless_library_init_and_messaging.h"
#include "wireless_next_group_id.h"
#include "clock_init_and_status_write.h"
#include "reset_owner_info_and_mac_address.h"
#include "halfword_copy_clear_and_dma_transfers.h"
#include "arm_fifo_init.h"
#include "arm_fifo_messaging.h"
#include "card_init_rom_read_and_backup_commands.h"
#include "card_rom_read_by_dma_or_cpu.h"
#include "wireless_callback_registration.h"
#include "thread_sync_and_console_info_6.h"
#include "terminate_by_endless_halt.h"
#include "file_path_and_open_close_commands.h"
#include "archive_register_load_and_async_end.h"
#include "console_type_detection.h"
#include "thread_scheduler.h"
#include "wireless_scan_end.h"

// Sets up the system buffer for the DMA channel dmaNo and clears WMArm9Buf.mScanOnlyFlag.
s32 WM_Init(void *wmSysBuf, u16 dmaNo) {
    s32 result;

    result = WmInitCore(wmSysBuf, dmaNo, 0xf00);
    if (result == 0) {
        wm9buf->mScanOnlyFlag = FALSE;
    }
    return result;
}

OSMessageQueue bufMsgQ;

u16 wmInitialized;
u8 bufMsg[40];
struct CommandBuffer fifoBuf[10] __attribute__((aligned(32)));

s32 WmInitCore(WMArm9Buf *wmSysBuf, u16 dmaNo, u32 bufSize) {
    s32 index;
    struct CommandBuffer *fifoBuffer;
    s32 port;
    WMArm9Buf *messageWork;
    WMArm9Buf *requestWork;
    WMArm9Buf *statusWork;
    WMArm9Buf *systemBuffer;
    systemBuffer = wmSysBuf;

    if (wmInitialized != 0) {
        return 3;
    }
    wmInitialized = TRUE;
    if (!systemBuffer) {
        wmInitialized = FALSE;
        return 6;
    }
    if (dmaNo > 3) {
        wmInitialized = FALSE;
        return 6;
    }
    if (((s32) systemBuffer & 0x1f) != 0) {
        wmInitialized = FALSE;
        return 6;
    }
    PXI_Init();
    if (PXI_IsCallbackReady(0xa, 1) == 0) {
        wmInitialized = FALSE;
        return 4;
    }
    DC_InvalidateRange(systemBuffer, bufSize);
    MI_DmaFill32(dmaNo, systemBuffer, 0, bufSize);
    wm9buf = systemBuffer;
    systemBuffer->mWM7 = &systemBuffer->mArm7Buffer;
    statusWork = wm9buf;
    statusWork->mStatusArea = &statusWork->mWM7->mStatus;
    requestWork = wm9buf;
    requestWork->mRequestArea = &requestWork->mStatusArea->mRequestStart;
    messageWork = wm9buf;
    messageWork->mMessageArea = (WirelessMessage *) (&messageWork->mRequestArea->mMessageStart);
    WmClearFifoRecvFlag();
    port = 0;
    wm9buf->mDmaNo = dmaNo;
    wm9buf->mConnectedAidBitmap = port;
    wm9buf->mOwnAid = port;
    do {
        WM_SetPortCallback((u16) port, NULL, NULL);
        port++;
    } while (port < 0x10);
    OS_InitMessageQueue(&bufMsgQ, (OSMessage *) bufMsg, 0xa);
    fifoBuffer = fifoBuf;
    index = 0;
    do {
        fifoBuffer->mCommand = WIRELESS_FREE_FLAG;
        DC_StoreRange(fifoBuffer, 2);
        OS_SendMessage(&bufMsgQ, (OSMessage) fifoBuffer, 1);
        index++;
        fifoBuffer++;
    } while (index < 0xa);
    PXI_SetFifoRecvCallback(0xa, WmReceiveFifo);
    return 0;
}

s32 WM_Finish(void) {
    s32 result;

    if (WMi_CheckInitialized() != 0) {
        return 3;
    }
    result = WMi_CheckStateEx(1, 0);
    if (result != 0) {
        return result;
    }
    WmClearFifoRecvFlag();
    PXI_SetFifoRecvCallback(10, NULL);
    wm9buf = NULL;
    wmInitialized = FALSE;
    return 0;
}

void WMi_SetCallbackTable(u32 id, WirelessMessageCallback callback) {
    wm9buf->mCommandCallbacks[id] = callback;
}

CommandMessage *WmGetCommandBuffer4Arm7(void) {
    CommandMessage *buffer;

    if (OS_ReceiveMessage(&bufMsgQ, (OSMessage *) &buffer, 0) == 0) {
        return NULL;
    }
    DC_InvalidateRange(buffer, 2);
    if (buffer->mCommand & WIRELESS_FREE_FLAG) {
        return buffer;
    }
    OS_JamMessage(&bufMsgQ, buffer, 1);
    return NULL;
}

s32 WMi_SendCommand(u32 id, u16 paramNum, ...) {
    u32 *args;
    s32 argIndex;
    CommandMessage *buffer;
    s32 result;

    buffer = WmGetCommandBuffer4Arm7();
    if (buffer == NULL) {
        return 8;
    }
    buffer->mCommand = id;
    args = (u32 *) (((u32) &paramNum & ~3) + 4);
    for (argIndex = 0; argIndex < paramNum; argIndex++) {
        args++;
        buffer->mArgs[argIndex] = args[-1];
    }
    DC_StoreRange(buffer, 0x100);
    result = PXI_SendWordByFifo(10, (u32) buffer, 0);
    OS_SendMessage(&bufMsgQ, buffer, 1);
    if (result < 0) {
        return 8;
    }
    return 2;
}

s32 WMi_SendCommandDirect(void *data, u32 length) {
    void *buffer;
    s32 result;

    buffer = WmGetCommandBuffer4Arm7();
    if (buffer == NULL) {
        return 8;
    }
    MI_CpuCopy8(data, buffer, length);
    DC_StoreRange(buffer, length);
    result = PXI_SendWordByFifo(10, (u32) buffer, 0);
    OS_SendMessage(&bufMsgQ, buffer, 1);
    if (result < 0) {
        return 8;
    }
    return 2;
}

WMArm9Buf *WMi_GetSystemWork(void) {
    return wm9buf;
}

s32 WMi_CheckInitialized(void) {
    if (wmInitialized != 0) {
        return 0;
    }
    return 3;
}

// Returns 3 when the library is not set up or the state is 0 or 1, otherwise 0.
s32 WMi_CheckIdle(void) {
    s32 result;

    result = WMi_CheckInitialized();
    if (result != 0) {
        return result;
    }
    DC_InvalidateRange(wm9buf->mStatusArea, 2);
    if (wm9buf->mStatusArea->mState <= 1) {
        return 3;
    }
    return 0;
}

s32 WMi_CheckStateEx(s32 paramNum, ...) {
    va_list args;
    s32 result;
    s32 state;
    s32 success;
    result = WMi_CheckInitialized();
    if (result != 0) {
        return result;
    }
    DC_InvalidateRange(wm9buf->mStatusArea, 2);
    state = wm9buf->mStatusArea->mState;
    va_start(args, paramNum);
    result = 3;
    if (paramNum != 0) {
        success = 0;
        do {
            if (va_arg(args, s32) == state) {
                result = success;
            }
        } while (--paramNum != 0);
    }
    return result;
}

struct WMPortRecvCallback gPortCallbackEvent;

void WmReceiveFifo(u32 tag, WirelessMessage *message, s32 err) {
    u32 secondValue;
    WMArm9Buf *work = wm9buf;
    u32 stateCode;
    u32 memberIndex;
    u32 ownIndex;
    u32 aidValue;
    u16 commandOrPort;
    void (*handler)();
    u8 *peerAddress;
    u8 *peerName;
    u32 firstValue;
    struct WMPortRecvCallback *portEvent;

    if (err != 0) {
        return;
    }
    DC_InvalidateRange(work->mMessageArea, 0x100);
    if (work->mScanOnlyFlag == 0) {
        DC_InvalidateRange(work->mStatusArea, 0x800);
    }
    if (message != work->mMessageArea) {
        DC_InvalidateRange(message, 0x100);
    }
    commandOrPort = message->mCommand;
    if (commandOrPort >= 0x2c) {
        if (commandOrPort == 0x80) {
            if (message->mResultCode == WIRELESS_RESULT_STORAGE_ERROR) {
                OS_Terminate();
            }
            handler = work->mIndicationCallback;
            if (handler != NULL) {
                handler(message);
            }
        } else if (commandOrPort == 0x82) {
            if (work->mPortCallbacks[message->mPort] != NULL) {
                message->mArg = work->mPortCallbackArgs[message->mPort];
                message->mConnectedAids = work->mConnectedAidBitmap;
                DC_InvalidateRange(message->mRecvBuf, work->mStatusArea->mMpRecvBufSize);
                work->mPortCallbacks[message->mPort](message);
            }
        } else if (commandOrPort == 0x81) {
            message->mCommand = WIRELESS_REQUEST_ID_QUEUE_EXCHANGE_DATA;
            if (message->mArg != NULL) {
                ((void (*)(void *)) message->mArg)(message);
            }
        }
    } else {
        if (commandOrPort == WIRELESS_REQUEST_ID_BEGIN_EXCHANGE) {
            if ((u16) (message->mState + 0xfff5) <= 1) {
                if (message->mResultCode == 0) {
                    DC_InvalidateRange(message->mRecvBuf, work->mStatusArea->mMpRecvBufSize);
                }
            }
        }
        commandOrPort = message->mCommand;
        if (commandOrPort == 2 && message->mResultCode == 0) {
            handler = work->mCommandCallbacks[commandOrPort];
            WM_Finish();
            if (handler == NULL) {
                return;
            }
            handler(message);
            return;
        }
        handler = work->mCommandCallbacks[commandOrPort];
        if (handler != NULL) {
            handler(message);
            if (wmInitialized == 0) {
                return;
            }
        }
        commandOrPort = message->mCommand;
        if (commandOrPort == 8 || commandOrPort == 12) {
            if (commandOrPort == 8) {
                peerAddress = message->mMacAddress;
                peerName = message->mPeerBytes;
                stateCode = message->mReplyState;
                memberIndex = message->mLength;
                aidValue = message->mAid;
                firstValue = message->mUnk_2c;
                secondValue = message->mUnk_2e;
                ownIndex = 0;
            } else if (commandOrPort == 12) {
                firstValue = message->mUnk_16;
                memberIndex = 0;
                stateCode = message->mReplyState;
                ownIndex = message->mBusyRatio;
                aidValue = message->mUnk_0c;
                secondValue = message->mUnk_18;
                peerName = NULL;
                peerAddress = (u8 *) &message->mLength;
            }
            if (stateCode == WIRELESS_STATE_LINKED || stateCode == WIRELESS_STATE_UNLINKED || stateCode == 0x1a) {
                if (stateCode == WIRELESS_STATE_LINKED) {
                    work->mConnectedAidBitmap |= 1 << memberIndex;
                } else {
                    work->mConnectedAidBitmap &= ~(1 << memberIndex);
                }
                work->mOwnAid = ownIndex;
                MI_CpuFill8(&gPortCallbackEvent, 0, sizeof(struct WMPortRecvCallback));
                gPortCallbackEvent.mCommand = WIRELESS_REQUEST_ID_PORT_DATA;
                gPortCallbackEvent.mState = stateCode;
                gPortCallbackEvent.mAid = memberIndex;
                gPortCallbackEvent.mOwnIndex = ownIndex;
                gPortCallbackEvent.mResultCode = 0;
                gPortCallbackEvent.mRecvBuf = 0;
                gPortCallbackEvent.mData = 0;
                gPortCallbackEvent.mLength = 0;
                gPortCallbackEvent.mConnectedAids = work->mConnectedAidBitmap;
                gPortCallbackEvent.mSeqNo = WIRELESS_SEQ_NO_NONE;
                gPortCallbackEvent.mUnk_3c = aidValue;
                MI_CpuCopy8(peerAddress, gPortCallbackEvent.mPeerBytes, 6);
                if (peerName != NULL) {
                    MIi_CpuCopy16(peerName, gPortCallbackEvent.mSsid, 24);
                } else {
                    MIi_CpuClear16(0, gPortCallbackEvent.mSsid, 24);
                }
                gPortCallbackEvent.mUnk_40 = ownIndex == 0 ? firstValue : secondValue;
                gPortCallbackEvent.mUnk_42 = ownIndex == 0 ? secondValue : firstValue;
                portEvent = &gPortCallbackEvent;
                for (commandOrPort = 0; commandOrPort < 16; commandOrPort++) {
                    portEvent->mPort = commandOrPort;
                    if (work->mPortCallbacks[commandOrPort] != NULL) {
                        portEvent->mArg = work->mPortCallbackArgs[commandOrPort];
                        work->mPortCallbacks[commandOrPort](&gPortCallbackEvent);
                    }
                }
            }
        }
    }
    DC_InvalidateRange(work->mMessageArea, 0x100);
    WmClearFifoRecvFlag();
    if (message == work->mMessageArea) {
        return;
    }
    message->mCommand |= WIRELESS_FREE_FLAG;
    DC_StoreRange(message, 0x100);
}

void WmClearFifoRecvFlag(void) {
    if ((SYSTEM_WORK_PTR->mWmCallbackControl & 1) != 0) {
        SYSTEM_WORK_PTR->mWmCallbackControl &= ~1;
    }
}

WMArm9Buf *wm9buf;

s32 WM_GetAID(void) {
    s32 savedInterrupts;
    WMArm9Buf *work;
    s32 aid;

    savedInterrupts = OS_DisableInterrupts();
    work = wm9buf;
    aid = work ? work->mOwnAid : 0;
    OS_RestoreInterrupts(savedInterrupts);
    return aid;
}

s32 WM_GetConnectedAIDs(void) {
    s32 savedInterrupts;
    WMArm9Buf *work;
    s32 aidBitmap;

    savedInterrupts = OS_DisableInterrupts();
    work = wm9buf;
    aidBitmap = work ? work->mConnectedAidBitmap : 0;
    OS_RestoreInterrupts(savedInterrupts);
    return (u16) aidBitmap;
}
