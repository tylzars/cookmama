#include "wireless_library_init_and_messaging.h"
#include "code_0200e5d4.h"
#include "code_0200c540.h"
#include "code_0200622c.h"
#include "code_020066a0.h"
#include "code_02007f64.h"
#include "code_02007f70.h"
#include "code_0200ca98.h"
#include "code_0200d360.h"
#include "code_0200eacc.h"
#include "thread_sync_and_console_info_6.h"
#include "code_02006440.h"
#include "code_020084c8.h"
#include "code_02008ea4.h"
#include "console_type_detection.h"
#include "thread_scheduler_2.h"
#include "code_02004b18.h"

// Sets up the system buffer for the DMA channel dmaNo and clears WMArm9Buf.mScanOnlyFlag.
s32 WM_Init(void *wmSysBuf, u16 dmaNo) {
    s32 result;

    result = WmInitCore(wmSysBuf, dmaNo, 0xf00);
    if (result == 0) {
        wm9buf->mScanOnlyFlag = 0;
    }
    return result;
}

OSMessageQueue bufMsgQ;

u16 wmInitialized;
u8 data_020c5590[40];
struct Unk0200e3acU data_020c5600[10] __attribute__((aligned(32)));

s32 WmInitCore(WMArm9Buf *wmSysBuf, u16 dmaNo, u32 bufSize) {
    s32 v6;
    struct Unk0200e3acU *v5;
    s32 v4;
    WMArm9Buf *v3;
    WMArm9Buf *v2;
    WMArm9Buf *v1;
    WMArm9Buf *v7;
    v7 = wmSysBuf;

    if (wmInitialized != 0) {
        return 3;
    }
    wmInitialized = 1;
    if (!v7) {
        wmInitialized = 0;
        return 6;
    }
    if (dmaNo > 3) {
        wmInitialized = 0;
        return 6;
    }
    if (((s32) v7 & 0x1f) != 0) {
        wmInitialized = 0;
        return 6;
    }
    PXI_Init();
    if (PXI_IsCallbackReady(0xa, 1) == 0) {
        wmInitialized = 0;
        return 4;
    }
    DC_InvalidateRange(v7, bufSize);
    MI_DmaFill32(dmaNo, v7, 0, bufSize);
    wm9buf = v7;
    v7->mWM7 = &v7->mArm7Buffer;
    v1 = wm9buf;
    v1->mStatusArea = &v1->mWM7->mStatus;
    v2 = wm9buf;
    v2->mRequestArea = &v2->mStatusArea->mUnk_800;
    v3 = wm9buf;
    v3->mMessageArea = (WirelessMessage *) (&v3->mRequestArea->mUnk_100);
    WmClearFifoRecvFlag();
    v4 = 0;
    wm9buf->mDmaNo = dmaNo;
    wm9buf->mUnk_14c = v4;
    wm9buf->mUnk_150 = v4;
    do {
        WM_SetPortCallback((u16) v4, 0, 0);
        v4++;
    } while (v4 < 0x10);
    OS_InitMessageQueue(&bufMsgQ, (OSMessage *) data_020c5590, 0xa);
    v5 = data_020c5600;
    v6 = 0;
    do {
        v5->mUnk_00 = 0x8000;
        DC_StoreRange(v5, 2);
        OS_SendMessage(&bufMsgQ, (OSMessage) v5, 1);
        v6++;
        v5++;
    } while (v6 < 0xa);
    PXI_SetFifoRecvCallback(0xa, (PXIFifoCallback) WmReceiveFifo);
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
    wmInitialized = 0;
    return 0;
}

void WMi_SetCallbackTable(u32 id, WirelessMessageCallback callback) {
    wm9buf->mCommandCallbacks[id] = callback;
}

Unk0200e17c *WmGetCommandBuffer4Arm7(void) {
    Unk0200e17c *m;

    if (OS_ReceiveMessage(&bufMsgQ, (OSMessage *) &m, 0) == 0) {
        return NULL;
    }
    DC_InvalidateRange(m, 2);
    if (m->mUnk_00 & 0x8000) {
        return m;
    }
    OS_JamMessage(&bufMsgQ, m, 1);
    return NULL;
}

s32 WMi_SendCommand(u32 id, u16 paramNum, ...) {
    u32 *args;
    s32 i;
    Unk0200e17c *m;
    s32 r;

    m = WmGetCommandBuffer4Arm7();
    if (m == NULL) {
        return 8;
    }
    m->mUnk_00 = id;
    args = (u32 *) (((u32) &paramNum & ~3) + 4);
    for (i = 0; i < paramNum; i++) {
        args++;
        m->mUnk_04[i] = args[-1];
    }
    DC_StoreRange(m, 0x100);
    r = PXI_SendWordByFifo(10, (u32) m, 0);
    OS_SendMessage(&bufMsgQ, m, 1);
    if (r < 0) {
        return 8;
    }
    return 2;
}

s32 WMi_SendCommandDirect(void *data, u32 length) {
    void *m;
    s32 r;

    m = WmGetCommandBuffer4Arm7();
    if (m == NULL) {
        return 8;
    }
    MI_CpuCopy8(data, m, length);
    DC_StoreRange(m, length);
    r = PXI_SendWordByFifo(10, (u32) m, 0);
    OS_SendMessage(&bufMsgQ, m, 1);
    if (r < 0) {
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

struct Unk0200dc68Z data_020c55b8;

void WmReceiveFifo(u32 tag, WirelessMessage *message, s32 err) {
    u32 l;
    WMArm9Buf *p = wm9buf;
    u32 i;
    u32 j;
    u32 m;
    u32 k;
    u16 d;
    void (*e)();
    u8 *g;
    u8 *f;
    u32 h;
    struct Unk0200dc68Z *n;

    if (err != 0) {
        return;
    }
    DC_InvalidateRange(p->mMessageArea, 0x100);
    if (p->mScanOnlyFlag == 0) {
        DC_InvalidateRange(p->mStatusArea, 0x800);
    }
    if (message != p->mMessageArea) {
        DC_InvalidateRange(message, 0x100);
    }
    d = message->mCommand;
    if (d >= 0x2c) {
        if (d == 0x80) {
            if (message->mResultCode == 0x13) {
                OS_Terminate();
            }
            e = p->mIndicationCallback;
            if (e != 0) {
                e(message);
            }
        } else if (d == 0x82) {
            if (p->mPortCallbacks[message->mPort] != 0) {
                message->mArg = p->mPortCallbackArgs[message->mPort];
                message->mUnk_22 = p->mUnk_14c;
                DC_InvalidateRange(message->mRecvBuf, p->mStatusArea->mUnk_72);
                p->mPortCallbacks[message->mPort](message);
            }
        } else if (d == 0x81) {
            message->mCommand = 0xf;
            if (message->mArg != 0) {
                ((void (*)(void *)) message->mArg)(message);
            }
        }
    } else {
        if (d == 14) {
            if ((u16) (message->mState + 0xfff5) <= 1) {
                if (message->mResultCode == 0) {
                    DC_InvalidateRange(message->mRecvBuf, p->mStatusArea->mUnk_72);
                }
            }
        }
        d = message->mCommand;
        if (d == 2 && message->mResultCode == 0) {
            e = p->mCommandCallbacks[d];
            WM_Finish();
            if (e == 0) {
                return;
            }
            e(message);
            return;
        }
        e = p->mCommandCallbacks[d];
        if (e != 0) {
            e(message);
            if (wmInitialized == 0) {
                return;
            }
        }
        d = message->mCommand;
        if (d == 8 || d == 12) {
            if (d == 8) {
                g = message->mMacAddress;
                f = message->mPeerBytes;
                i = message->mReplyState;
                j = message->mLength;
                k = message->mAid;
                h = message->mUnk_2c;
                l = message->mUnk_2e;
                m = 0;
            } else if (d == 12) {
                h = message->mUnk_16;
                j = 0;
                i = message->mReplyState;
                m = message->mBusyRatio;
                k = message->mUnk_0c;
                l = message->mUnk_18;
                f = 0;
                g = (u8 *) &message->mLength;
            }
            if (i == 7 || i == 9 || i == 0x1a) {
                if (i == 7) {
                    p->mUnk_14c |= 1 << j;
                } else {
                    p->mUnk_14c &= ~(1 << j);
                }
                p->mUnk_150 = m;
                MI_CpuFill8(&data_020c55b8, 0, 0x44);
                data_020c55b8.mUnk_00 = 0x82;
                data_020c55b8.mUnk_04 = i;
                data_020c55b8.mUnk_12 = j;
                data_020c55b8.mUnk_20 = m;
                data_020c55b8.mUnk_02 = 0;
                data_020c55b8.mUnk_08 = 0;
                data_020c55b8.mUnk_0c = 0;
                data_020c55b8.mUnk_10 = 0;
                data_020c55b8.mUnk_22 = p->mUnk_14c;
                data_020c55b8.mUnk_1a = 0xffff;
                data_020c55b8.mUnk_3c = k;
                MI_CpuCopy8(g, data_020c55b8.mUnk_14, 6);
                if (f != 0) {
                    MIi_CpuCopy16(f, data_020c55b8.mUnk_24, 24);
                } else {
                    MIi_CpuClear16(0, data_020c55b8.mUnk_24, 24);
                }
                data_020c55b8.mUnk_40 = m == 0 ? h : l;
                data_020c55b8.mUnk_42 = m == 0 ? l : h;
                n = &data_020c55b8;
                for (d = 0; d < 16; d++) {
                    n->mUnk_06 = d;
                    if (p->mPortCallbacks[d] != 0) {
                        n->mUnk_1c = p->mPortCallbackArgs[d];
                        p->mPortCallbacks[d](&data_020c55b8);
                    }
                }
            }
        }
    }
    DC_InvalidateRange(p->mMessageArea, 0x100);
    WmClearFifoRecvFlag();
    if (message == p->mMessageArea) {
        return;
    }
    message->mCommand |= 0x8000;
    DC_StoreRange(message, 0x100);
}

void WmClearFifoRecvFlag(void) {
    if ((SYSTEM_WORK_PTR->mWmCallbackControl & 1) != 0) {
        SYSTEM_WORK_PTR->mWmCallbackControl &= ~1;
    }
}

WMArm9Buf *wm9buf;

s32 WM_GetAID(void) {
    s32 v1;
    WMArm9Buf *v2;
    s32 v3;

    v1 = OS_DisableInterrupts();
    v2 = wm9buf;
    v3 = v2 ? v2->mUnk_150 : 0;
    OS_RestoreInterrupts(v1);
    return v3;
}

s32 WM_GetConnectedAIDs(void) {
    s32 v1;
    WMArm9Buf *v2;
    s32 v3;

    v1 = OS_DisableInterrupts();
    v2 = wm9buf;
    v3 = v2 ? v2->mUnk_14c : 0;
    OS_RestoreInterrupts(v1);
    return (u16) v3;
}
