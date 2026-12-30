#include "card_removal_handling.h"
#include "terminate_by_endless_halt.h"
#include "arm_fifo_init.h"
#include "arm_fifo_messaging.h"
#include "card_pulled_out_callbacks.h"
#include "reset_owner_info_and_mac_address.h"
#include "power_management_commands.h"

CARDPulledOutCallback gRemovalCallback;
u32 gRemovalSeen;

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
