#include "card_pulled_out_callbacks.h"
#include "reset_owner_info_and_mac_address.h"

void PXI_Init(void);
CARDPulledOutCallback gRemovalCallback;
void PXI_SetFifoRecvCallback(s32 fifotag, PXIFifoCallback callback);
void OS_Terminate(void);
u32 gRemovalSeen;
u32 PM_ForceToPowerOff(void);
void CARDi_SendtoPxi(u32 data, u32 wait);

// Installs CARDi_PulledOutCallback on tag 14 and clears the user callback.
void CARD_InitPulledOutCallback(void) {
    PXI_Init();
    PXI_SetFifoRecvCallback(14, CARDi_PulledOutCallback);
    gRemovalCallback = 0;
}

// Tag 14 callback: on the pulled-out command sets gRemovalSeen, calls the user callback and ends the program when there
// is none or it returns non-zero. Any other command ends in OS_Terminate.
void CARDi_PulledOutCallback(u32 tag, u32 data, BOOL err) {
    u32 terminate;
    CARDPulledOutCallback callback;

    if ((data & 0x3F) == 0x11) {
        callback = gRemovalCallback;
        gRemovalSeen = 1;
        terminate = 1;
        if (callback != 0) {
            terminate = callback();
        }
        if (terminate != 0) {
            CARD_TerminateForPulledOut();
        }
    } else {
        OS_Terminate();
    }
}

void CARD_TerminateForPulledOut(void) {
    if ((*HW_BUTTON_XY_BUF & 0x8000) >> 15 != 0) {
        PM_ForceToPowerOff();
    }
    CARDi_SendtoPxi(1, 1);
    OS_Terminate();
}
