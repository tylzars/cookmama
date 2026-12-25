#include "code_0200ef24.h"

s32 WMi_StartParentEx(void (*a)(void *), u32 b);

s32 WM_StartParent(void (*a)(void *)) {
    return WMi_StartParentEx(a, 1);
}
