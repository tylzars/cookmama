#include "multiboot_parent_events_and_receive.h"
#include "multiboot_communication.h"
#include "multiboot_parent_state_machine.h"

s32 MBi_CommCallParentError(u32 aid, u16 errcode) {
    u16 reportedCode;

    reportedCode = errcode;
    return MBi_CommChangeParentStateCallbackOnly(aid, MULTIBOOT_PARENT_ERROR, (s32) (&reportedCode));
}
