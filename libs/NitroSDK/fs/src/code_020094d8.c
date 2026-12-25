#include "code_020094d8.h"
#include "code_02004850.h"
#include "code_02004b18.h"
#include "code_020082e8.h"
#include "code_02008ea4.h"
#include "code_020091a8.h"
#include "code_02009990.h"
#include "file_command_handlers.h"

// non-matching: size, frame: 76 bytes smaller (0x1ac vs 0x1f8); 57 words differ (first +0x0)
FSFile *func_020094d8(FSArchive *a0) {
    s32 v1;
    s32 v2;
    s32 v3;
    s32 v4;
    s32 v5;
    s32 v6;
    s32 v7;
    s32 v8;
    s32 v9;
    s32 v10;
    u8 b0[76];

    v1 = OS_DisableInterrupts();
    if ((*(s32 *) ((u8 *) ((struct Unk02008ea4 *) a0) + 0x1c) & 0x20) != 0) {
        *(s32 *) ((u8 *) ((struct Unk02008ea4 *) a0) + 0x1c) &= ~0x20;
        v2 = *(s32 *) ((u8 *) ((struct Unk02008ea4 *) a0) + 0x24);
        switch (v2) {
            case 0:
                break;
            default:
                do {
                    v3 = *(s32 *) ((u8 *) v2 + 4);
                    v4 = (*(s32 *) ((u8 *) v2 + 0xc) & 2) != 0;
                    if (v4 != 0) {
                        if (*(s32 *) ((u8 *) ((struct Unk02008ea4 *) a0) + 0x24) == v2) {
                            *(s32 *) ((u8 *) ((struct Unk02008ea4 *) a0) + 0x24) = v3;
                        }
                        FSi_ReleaseCommand((FSFile *) v2, 3);
                        if (v3 == 0) {
                            v3 = *(s32 *) ((u8 *) ((struct Unk02008ea4 *) a0) + 0x24);
                        }
                    }
                    v2 = v3;
                } while (v3 != 0);
                break;
        }
    }
    if ((*(s32 *) ((u8 *) ((struct Unk02008ea4 *) a0) + 0x1c) & 0x40) == 0) {
        v5 = (*(s32 *) ((u8 *) ((struct Unk02008ea4 *) a0) + 0x1c) & 8) != 0;
        if (v5 == 0 && (v6 = *(s32 *) ((u8 *) ((struct Unk02008ea4 *) a0) + 0x24)) != 0) {
            v7 = (*(s32 *) ((u8 *) ((struct Unk02008ea4 *) a0) + 0x1c) & 0x10) != 0;
            v8 = v7 == 0;
            if (v8 != 0) {
                *(s32 *) ((u8 *) ((struct Unk02008ea4 *) a0) + 0x1c) |= 0x10;
            }
            OS_RestoreInterrupts(v1);
            if (v8 != 0 && (*(s32 *) ((u8 *) ((struct Unk02008ea4 *) a0) + 0x58) & 0x200) != 0) {
                ((s32(*)()) * (s32 *) ((u8 *) ((struct Unk02008ea4 *) a0) + 0x54))(v6, 9);
            }
            v9 = OS_DisableInterrupts();
            *(s32 *) ((u8 *) v6 + 0xc) |= 0x40;
            v10 = (*(s32 *) ((u8 *) v6 + 0xc) & 4) != 0;
            if (v10 != 0) {
                OS_WakeupThread((OSThreadQueue *) ((struct Unk020054b8 *) (v6 + 0x18)));
                OS_RestoreInterrupts(v9);
                return (FSFile *) (0);
            }
            OS_RestoreInterrupts(v9);
            return (FSFile *) ((struct Unk02009828 *) v6);
        }
    }
    if ((*(s32 *) ((u8 *) ((struct Unk02008ea4 *) a0) + 0x1c) & 0x10) != 0) {
        *(s32 *) ((u8 *) ((struct Unk02008ea4 *) a0) + 0x1c) &= ~0x10;
        if ((*(s32 *) ((u8 *) ((struct Unk02008ea4 *) a0) + 0x58) & 0x400) != 0) {
            func_02009c90((struct Unk02009c90 *) ((s32) b0));
            *(s32 *) ((u8 *) b0 + 8) = (s32) ((struct Unk02008ea4 *) a0);
            ((s32(*)()) * (s32 *) ((u8 *) ((struct Unk02008ea4 *) a0) + 0x54))((s32) b0, 0xa);
        }
    }
    if ((*(s32 *) ((u8 *) ((struct Unk02008ea4 *) a0) + 0x1c) & 0x40) != 0) {
        *(s32 *) ((u8 *) ((struct Unk02008ea4 *) a0) + 0x1c) &= ~0x40;
        *(s32 *) ((u8 *) ((struct Unk02008ea4 *) a0) + 0x1c) |= 8;
        OS_WakeupThread((OSThreadQueue *) ((struct Unk020054b8 *) ((s32) ((struct Unk02008ea4 *) a0) + 0x14)));
    }
    OS_RestoreInterrupts(v1);
    return (FSFile *) (0);
}
