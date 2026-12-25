#include "wireless_init_and_command_send.h"
#include "code_02007f70.h"

void DC_InvalidateRange(void *startAddr, u32 nBytes);
BOOL OS_JamMessage(OSMessageQueue *queue, OSMessage message, s32 flags);
extern OSMessageQueue bufMsgQ;
BOOL OS_ReceiveMessage(OSMessageQueue *queue, OSMessage *message, s32 flags);
BOOL OS_SendMessage(OSMessageQueue *queue, OSMessage message, s32 flags);
void DC_StoreRange(const void *startAddr, u32 nBytes);
void MI_CpuCopy8(const void *srcp, void *dstp, u32 c);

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
