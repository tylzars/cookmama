#include "memory_compare_and_absolute_value.h"

s32 memcmp(void *left, void *right, s32 count) {
    u8 *leftBytes;
    u8 *rightBytes;

    leftBytes = left;
    rightBytes = right;
    if (count != 0) {
        do {
            if (*leftBytes++ != *rightBytes++) {
                return leftBytes[-1] < rightBytes[-1] ? -1 : 1;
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
