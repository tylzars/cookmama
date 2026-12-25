#include "code_0200599c.h"
#include "code_02003834.h"
#include "console_type_detection.h"

// non-matching: size: 60 bytes smaller (0xf4 vs 0x130); 22 words differ (first +0x98)
void *func_02005a88(s32 a0) {
    u32 v1;
    s32 v2;

    switch (a0) {
        case 0:
            return (void *) (0x23e0000);
        case 2:
            if (*(s32 *) ((u8 *) &OSi_MainExArenaEnabled) == 0 || (OS_GetConsoleType() & 3) == 1) {
                return (void *) (0);
            }
            return (void *) (0x2700000);
        case 3:
            return (void *) (0x2000000);
        case 4:
            v1 = (s32) &OSi_IrqThreadQueue;
            v2 = v1 + 0x3b80;
            if (0 == 0) {
                if (v1 < 0x27e0060) {
                    v1 = 0x27e0060;
                }
                return (void *) (v1);
            }
            return (void *) (0 < 0 ? 0x27e0060 : v2);
        case 5:
            return (void *) (0x27ff680);
        case 6:
            return (void *) (0x37f8000);
    }
    return (void *) (0);
}

void *func_0200599c(u32 a0) {
    switch (a0) {
        case 0:
            return (void *) (0x2117500);
        case 2:
            if (OSi_MainExArenaEnabled == 0 || (OS_GetConsoleType() & 3) == 1) {
                return (void *) (0);
            }
            return (void *) (0x23e0000);
        case 3:
            return (void *) (0x1ff8320);
        case 4:
            return (void *) (0x27e0060);
        case 5:
            return (void *) (0x27ff000);
        case 6:
            return (void *) (0x37f8000);
    }
    return (void *) (0);
}
