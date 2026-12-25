#include "code_02015358.h"

void *memcpy(void *dst, const void *src, u32 count) {
    const u8 *srcBytes;
    char *dstBytes;

    srcBytes = src;
    dstBytes = dst;
    while (count != 0) {
        *dstBytes++ = *srcBytes++;
        count--;
    }
    return dst;
}
