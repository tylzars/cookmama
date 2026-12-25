#include "code_02015358.h"

void *memcpy(void *a0, const void *a1, u32 a2) {
    const u8 *v1;
    char *v2;

    v1 = a1;
    v2 = a0;
    while (a2 != 0) {
        *v2++ = *v1++;
        a2--;
    }
    return a0;
}
