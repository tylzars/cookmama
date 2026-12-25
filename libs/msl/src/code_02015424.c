#include "code_02015424.h"

char *func_0201552c(char *a0, char *a1) {
    u8 *v1;
    u8 *v2;
    u32 v3;
    u32 v4;

    v2 = (u8 *) a1;
    v1 = (u8 *) a0;
    v4 = (u32) v2 & 3;
    if (((u32) v1 & 3) == v4) {
        if (v4 != 0) {
            if ((*v1 = *v2) == 0) {
                return a0;
            }
            for (v4 = 3 - v4; v4 != 0; v4--) {
                if ((*++v1 = *++v2) == 0) {
                    return a0;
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
        return a0;
    }
    while ((*++v1 = *++v2) != 0) {
    }
    return a0;
}

char *func_020154c8(char *a0, char *a1, u32 a2) {
    u8 *v1;
    u8 *v2;

    v2 = (u8 *) a1;
    v1 = (u8 *) a0;
    a2++;
    while (--a2) {
        if ((*v1++ = *v2++) == 0) {
            while (--a2) {
                *v1++ = 0;
            }
            break;
        }
    }
    return a0;
}

char *func_02015498(char *a0, char *a1) {
    u8 *v1;
    u8 *v2;

    v2 = (u8 *) a1;
    v1 = (u8 *) a0;
    while (*v1++) {
    }
    v1--;
    while ((*v1++ = *v2++) != 0) {
    }
    return a0;
}

char *func_02015424(char *a0, char *a1) {
    u8 *v1;
    u32 v6;
    u32 v5;
    u8 *v2;
    u8 *v3;
    u32 v4;

    v1 = (u8 *) a0;
    if (a1 == 0 || (v6 = *(u8 *) a1) == 0) {
        return a0;
    }
    while ((v4 = *v1++) != 0) {
        if (v4 == v6) {
            v2 = v1;
            v3 = (u8 *) a1 + 1;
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
