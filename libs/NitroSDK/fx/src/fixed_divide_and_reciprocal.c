#include "fixed_divide_and_reciprocal.h"
#include "fixed_divide_async_and_result.h"

s32 FX_Div(s32 numer, s32 denom) {
    FX_DivAsync(numer, denom);
    return FX_GetDivResult();
}

s32 FX_Inv(s32 denom) {
    FX_InvAsync(denom);
    return FX_GetDivResult();
}
