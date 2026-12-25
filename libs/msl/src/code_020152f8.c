#include "code_020152f8.h"

s32 memcmp(void *left, void *right, s32 count) {
    u8 *v1;
    u8 *v2;

    v1 = left;
    v2 = right;
    if (count != 0) {
        do {
            if (*v1++ != *v2++) {
                return v1[-1] < v2[-1] ? -1 : 1;
            }
        } while (--count != 0);
    }
    return 0;
}

u32 Abs(u32 value) {
    u32 absValue = value;
    s32 left;
    s32 right;
    left = absValue;
    right = 0u;
    if (left < right) {
        absValue = (0u) - (absValue);
    }
    return absValue;
}
