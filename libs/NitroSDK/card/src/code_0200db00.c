#include "code_0200db00.h"
#include "code_0200622c.h"

void func_02007f64(void);
extern CARDPulledOutCallback gRemovalCallback;
void PXI_SetFifoRecvCallback(s32 fifotag, PXIFifoCallback callback);
void func_02006440(void);
extern u32 gRemovalSeen;
u32 PM_ForceToPowerOff(void);
void CARDi_SendtoPxi(u32 data, u32 wait);

// Installs CARDi_PulledOutCallback on tag 14 and clears the user callback.
void CARD_InitPulledOutCallback(void) {
    func_02007f64();
    PXI_SetFifoRecvCallback(14, CARDi_PulledOutCallback);
    gRemovalCallback = 0;
}

// Tag 14 callback: on the pulled-out command sets gRemovalSeen, calls the user callback and ends the program when there
// is none or it returns non-zero. Any other command ends in func_02006440.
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
        func_02006440();
    }
}

void CARD_TerminateForPulledOut(void) {
    if ((*HW_BUTTON_XY_BUF & 0x8000) >> 15 != 0) {
        PM_ForceToPowerOff();
    }
    CARDi_SendtoPxi(1, 1);
    func_02006440();
}
