#include "code_02015424.h"

char *strcpy(char *dst, char *src) {
    u8 *v1;
    u8 *v2;
    u32 v3;
    u32 v4;

    v2 = (u8 *) src;
    v1 = (u8 *) dst;
    v4 = (u32) v2 & 3;
    if (((u32) v1 & 3) == v4) {
        if (v4 != 0) {
            if ((*v1 = *v2) == 0) {
                return dst;
            }
            for (v4 = 3 - v4; v4 != 0; v4--) {
                if ((*++v1 = *++v2) == 0) {
                    return dst;
                }
            }
            v1++;
            v2++;
        }
        v3 = *(u32 *) v2;
        if (!((v3 + 0xfefefeff) & 0x80808080)) {
            v1 -= 4;
            do {
                *(u32 *) (v1 += 4) = v3;
                v2 += 4;
                v3 = *(u32 *) v2;
            } while (!((v3 + 0xfefefeff) & 0x80808080));
            v1 += 4;
        }
    }
    if ((*v1 = *v2) == 0) {
        return dst;
    }
    while ((*++v1 = *++v2) != 0) {
    }
    return dst;
}

char *strncpy(char *dst, char *src, u32 count) {
    u8 *v1;
    u8 *v2;

    v2 = (u8 *) src;
    v1 = (u8 *) dst;
    count++;
    while (--count) {
        if ((*v1++ = *v2++) == 0) {
            while (--count) {
                *v1++ = 0;
            }
            break;
        }
    }
    return dst;
}

char *strcat(char *dst, char *src) {
    u8 *v1;
    u8 *v2;

    v2 = (u8 *) src;
    v1 = (u8 *) dst;
    while (*v1++) {
    }
    v1--;
    while ((*v1++ = *v2++) != 0) {
    }
    return dst;
}

char *strstr(char *haystack, char *needle) {
    u8 *v1;
    u32 v6;
    u32 v5;
    u8 *v2;
    u8 *v3;
    u32 v4;

    v1 = (u8 *) haystack;
    if (needle == 0 || (v6 = *(u8 *) needle) == 0) {
        return haystack;
    }
    while ((v4 = *v1++) != 0) {
        if (v4 == v6) {
            v2 = v1;
            v3 = (u8 *) needle + 1;
            do {
                v5 = *v3++;
                v4 = *v2++;
            } while (v4 == v5 && v4 != 0);
            if (v5 == 0) {
                return (char *) (v1 - 1);
            }
        }
    }
    return 0;
}
