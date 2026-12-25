#include "code_0200599c.h"
#include "code_02003834.h"
#include "code_02004850.h"
#include "console_type_detection.h"

s32 OSi_MainExArenaEnabled;

void *OS_GetInitArenaHi(s32 arenaId) {
    switch (arenaId) {
        case 0:
            return (void *) 0x23e0000;
        case 2:
            if (OSi_MainExArenaEnabled == 0 || (OS_GetConsoleType() & 3) == 1) {
                return (void *) 0;
            }
            return (void *) 0x2700000;
        case 3:
            return (void *) 0x2000000;
        case 4: {
            u32 irqStackBottom = (u32) &OSi_IrqThreadQueue + 0x3f80 - (u32) SDK_IRQ_STACKSIZE;
            s32 sysStackSize = (s32) SDK_SYS_STACKSIZE;

            if (sysStackSize == 0) {
                u32 dtcmStart = (u32) &OSi_IrqThreadQueue;

                if (dtcmStart < 0x27e0060) {
                    dtcmStart = 0x27e0060;
                }
                return (void *) dtcmStart;
            }
            if (sysStackSize < 0) {
                return (void *) (0x27e0060 - sysStackSize);
            }
            return (void *) (irqStackBottom - sysStackSize);
        }
        case 5:
            return (void *) 0x27ff680;
        case 6:
            return (void *) 0x37f8000;
    }
    return (void *) 0;
}

void *OS_GetInitArenaLo(u32 id) {
    switch (id) {
        case 0:
            return (void *) 0x2117500;
        case 2:
            if (OSi_MainExArenaEnabled == 0 || (OS_GetConsoleType() & 3) == 1) {
                return (void *) 0;
            }
            return (void *) 0x23e0000;
        case 3:
            return (void *) 0x1ff8320;
        case 4:
            return (void *) 0x27e0060;
        case 5:
            return (void *) 0x27ff000;
        case 6:
            return (void *) 0x37f8000;
    }
    return (void *) 0;
}
