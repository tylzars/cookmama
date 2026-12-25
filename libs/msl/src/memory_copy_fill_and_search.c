#include "memory_copy_fill_and_search.h"

// Fills memory with a byte, whole words at a time when long.
void MemsetBody(u8 *dest, s32 value, u32 total) {
    u32 fill;
    u32 j;
    u32 k;
    u32 *wordOut;
    fill = (u8) value;
    if (total >= 32) {
        k = -((s32) dest) & 3;
        if (k != 0) {
            total -= k;
            do {
                *(dest++) = (u8) fill;
                k--;
            } while (k != 0);
        }
        if (fill != 0) {
            fill |= fill << 24 | fill << 16 | fill << 8;
        }
        wordOut = (u32 *) dest;
        for (k = total >> 5; k != 0; k--) {
            *(wordOut++) = fill;
            *(wordOut++) = fill;
            *(wordOut++) = fill;
            *(wordOut++) = fill;
            *(wordOut++) = fill;
            *(wordOut++) = fill;
            *(wordOut++) = fill;
            *(wordOut++) = fill;
        }

        for (j = (total & 31) >> 2; j != 0; j--) {
            *(wordOut++) = fill;
        }

        total &= 3;
        dest = (u8 *) wordOut;
    }
    if (total != 0) {
        do {
            *(dest++) = (u8) fill;
            total--;
        } while (total != 0);
    }
}
