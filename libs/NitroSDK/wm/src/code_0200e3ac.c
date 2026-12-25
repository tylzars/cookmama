#include "code_0200e3ac.h"
#include "code_0200622c.h"
#include "code_020066a0.h"
#include "code_02007f64.h"
#include "code_02007f70.h"
#include "code_0200ca98.h"
#include "code_0200d360.h"
#include "code_0200dbe4.h"
#include "code_0200dc68.h"
#include "code_0200e04c.h"
#include "code_0200eacc.h"
#include "thread_sync_and_console_info_6.h"
#include "wireless_init_and_command_send.h"
#include "wireless_library_init_and_messaging.h"

OSMessageQueue bufMsgQ;

u16 wmInitialized;
u8 data_020c5590[40];
struct Unk0200e3acU data_020c5600[10];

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
