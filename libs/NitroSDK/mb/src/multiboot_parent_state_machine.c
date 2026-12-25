#include "multiboot_parent_state_machine.h"

s32 MBi_CommChangeParentStateCallbackOnly(s32 a, s32 b, s32 c);

s32 MBi_CommCallParentError(u32 aid, u16 errcode) {
    u16 t;

    t = errcode;
    return MBi_CommChangeParentStateCallbackOnly(aid, 13, (s32) (&t));
}
