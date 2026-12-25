#include "code_02000d1c.h"
#include "fixed_divide_and_square_root.h"

s32 func_02000d38(s32 a0, s32 a1) {
    FX_DivAsync(a0, a1);
    return FX_GetDivResult();
}

s32 func_02000d1c(s32 a0) {
    FX_InvAsync(a0);
    return FX_GetDivResult();
}
