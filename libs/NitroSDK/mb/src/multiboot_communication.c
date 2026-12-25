#include "multiboot_communication.h"

extern struct MBiParam *p_mbi_param;

u32 MBi_IsStarted(void) {
    if (p_mbi_param->mMbIsStarted == 1) {
        return 1;
    }
    return 0;
}

void MBi_CheckWmErrcode(u16 command, s32 resultCode) {
    u16 report[2];
    if (resultCode != 2 && resultCode != 0) {
        report[0] = command;
        report[1] = resultCode;
        p_mbi_param->mCallback(MULTIBOOT_PARENT_EVENT_CALL_ERROR, (WirelessMessage *) report);
    }
}
