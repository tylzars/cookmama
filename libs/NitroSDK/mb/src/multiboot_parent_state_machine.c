#include "multiboot_parent_state_machine.h"

s32 MBi_CommChangeParentStateCallbackOnly(s32 child, s32 value, s32 data);

s32 MBi_CommCallParentError(u32 aid, u16 errcode) {
    u16 reportedCode;

    reportedCode = errcode;
    return MBi_CommChangeParentStateCallbackOnly(aid, 13, (s32) (&reportedCode));
}
