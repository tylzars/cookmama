#include "code_02015424.h"

// non-matching: size: 32 bytes larger (0xe8 vs 0xc8); 51 words differ (first +0x0)
void func_0201552c(s32 a0, s32 a1) {
    s32 v1;
    s32 v2;
    s32 v3;
    s32 v4;
    s32 v5;
    s32 v6;
    s32 v7;

    v1 = a1 & 3;
    v2 = a0;
    if ((a0 & 3) == v1) {
        if (v1 != 0) {
            *(u8 *) ((u8 *) a0) = *(u8 *) ((u8 *) a1);
            if (*(u8 *) ((u8 *) a0) == 0) {
                return;
            }
            for (v3 = 3 - v1; v3 != 0; v3--) {
                a1++;
                v4 = *(u8 *) ((u8 *) a1);
                v2++;
                *(u8 *) ((u8 *) v2) = v4;
                if (*(u8 *) ((u8 *) v2) == 0) {
                    return;
                }
            }
            v2++;
            a1++;
        }
        v5 = *(s32 *) ((u8 *) a1);
        if (((v5 + 0xfefefeff) & 0x80808080) == 0) {
            v6 = v2 - 4;
            do {
                v6 += 4;
                *(s32 *) ((u8 *) v6) = v5;
                a1 += 4;
                v5 = *(s32 *) ((u8 *) a1);
            } while (((v5 + 0xfefefeff) & 0x80808080) == 0);
            v2 = v6 + 4;
        }
    }
    *(u8 *) ((u8 *) v2) = *(u8 *) ((u8 *) a1);
    if (*(u8 *) ((u8 *) v2) == 0) {
        return;
    }
    do {
        a1++;
        v7 = *(u8 *) ((u8 *) a1);
        v2++;
        *(u8 *) ((u8 *) v2) = v7;
    } while (*(u8 *) ((u8 *) v2) != 0);
}

// non-matching: size: 16 bytes larger (0x74 vs 0x64); 9 words differ (first +0xc)
u8 *func_020154c8(u8 *a0, u8 *a1, s32 a2) {
    u8 *v1;
    s32 v2;
    u8 *v3;
    s32 v4;

    v1 = a0;
    if (a2 == 0) {
        return a0;
    }
    do {
        v2 = *a1;
        a1++;
        v3 = v1;
        *v1 = v2;
        v1++;
        if (*v3 == 0) {
            v4 = a2 - 1;
            if (v4 == 0) {
                return a0;
            }
            do {
                *v1 = 0;
                v1++;
                v4--;
            } while (v4 != 0);
            return a0;
        }
        a2--;
    } while (a2 != 0);
    return a0;
}

// non-matching: regs: 3 words differ (first +0x0)
u8 *func_02015498(u8 *a0, u8 *a1) {
    u8 *v1;
    s32 v2;
    u8 *v3;
    s32 v4;
    u8 *v5;

    v1 = a0;
    do {
        v2 = *v1;
        v1++;
    } while (v2 != 0);
    v3 = v1 - 1;
    do {
        v4 = *a1;
        a1++;
        v5 = v3;
        *v3 = v4;
        v3++;
    } while (*v5 != 0);
    return a0;
}
