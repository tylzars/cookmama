#include "main/code_02017df0.h"
#include "code_02004b18.h"
#include "code_02006440.h"
#include "code_020084c8.h"
#include "code_02008ea4.h"
#include "wireless_library_init_and_messaging.h"
#include "code_0200e5d4.h"
#include "code_0200eacc.h"
#include "dma_busy_and_transfer_wait.h"
#include "main/code_0201662c.h"
#include "main/code_020166d8.h"
#include "main/code_0202dfd8.h"

void *gMultiBootFileBuffer;

void *FreeMultiBootFileBuffer(void) {
    void *buffer;

    buffer = gMultiBootFileBuffer;
    if (!buffer) {
        return buffer;
    }
    FreeMemory(buffer);
    gMultiBootFileBuffer = NULL;
    return &gMultiBootFileBuffer;
}

u16 gScannedParentUsed[4];
u16 gAidDataSizes[6];

s32 gSavedInterrupts;
u16 data_020c627c[4];
u16 data_020c628c[4];
struct WirelessWork gWirelessStorage;
u8 gWmSystemBuffer[3840];

void SaveAndDisableInterrupts(void) {
    gSavedInterrupts = OS_DisableInterrupts();
}

void RestoreSavedInterrupts(void) {
    OS_RestoreInterrupts(gSavedInterrupts);
}

void CopyBytes(void *dest, u8 *source, s32 size) {
    MI_CpuCopy8(source, dest, size);
}

s32 CompareBytes(u8 *first, u8 *second, s32 size) {
    u32 secondByte;
    u32 firstByte;

    while (size != 0) {
        secondByte = *second;
        firstByte = *first;
        if (firstByte > secondByte) {
            return 1;
        }
        if (firstByte < secondByte) {
            return -1;
        }
        size = (u16) (size - 1);
        first++;
        second++;
    }
    return 0;
}

void InitWirelessWork(void) {
    u16 i;

    gWireless = &gWirelessStorage;
    MI_CpuFill8(&gWirelessStorage, 0, 0x1c);
    MI_CpuFill8(gScannedParents, 0, 0xa0);
    gWireless->mState = 0;
    gWireless->mUnk_08 = 0;
    gWireless->mChosenParentIndex = 0xffff;
    gWireless->mMpStarted = FALSE;
    gWireless->mSendBufferSize = 0xe0;
    gWireless->mReceiveBufferSize = 0x240;
    for (i = 0; i < 4; i++) {
        gScannedParentUsed[i] = FALSE;
    }
    for (i = 0; i < 5; i++) {
        gAidDataSizes[i] = 0;
    }
    for (i = 0; i < 4; i++) {
        data_020c628c[i] = 0;
        data_020c627c[i] = 0;
    }
    gWireless->mAidBits = 0;
    if (MI_IsDmaBusy(2) != 0) {
        OS_Terminate();
    }
    WM_Init(gWmSystemBuffer, 2);
}

void FinishWireless(void) {
    s32 state;

    if (!gWireless) {
        return;
    }
    WM_SetPortCallback(0xc, 0, 0);
    state = gWireless->mState;
    switch (state) {
        case 1:
        case 4:
            switch (WM_Finish()) {
                case 0:
                    gWireless = NULL;
                    return;
            }
            return;
        default:
            return;
    }
}
