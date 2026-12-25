#include "code_020091f8.h"
#include "archive_register_load_and_command_queue.h"
#include "code_02004850.h"
#include "code_02004b18.h"
#include "code_02008ea4.h"
#include "code_020091a8.h"
#include "code_020093ec.h"
#include "file_command_handlers.h"

// non-matching: size: 24 bytes smaller (0x1a4 vs 0x1bc); 37 words differ (first +0xc)
u32 func_02009230(FSFile *a0, u32 a1) {
    struct Unk02009230Z *v1;
    s32 v2;
    struct Unk02009828 *v3;
    struct Unk02009828 *v4;
    s32 v5;
    struct Unk02009828 *v6;
    s32 v7;
    s32 v8;
    struct Unk02009828 *v9;
    v9 = (struct Unk02009828 *) a0;

    v1 = *(struct Unk02009230Z **) ((u8 *) v9 + 8);
    *(s32 *) ((u8 *) v9 + 0x10) = a1;
    *(s32 *) ((u8 *) v9 + 0x14) = 2;
    *(s32 *) ((u8 *) v9 + 0xc) |= 1;
    v2 = OS_DisableInterrupts();
    if ((*(s32 *) ((u8 *) v1 + 0x1c) & 0x80) != 0) {
        FSi_ReleaseCommand((FSFile *) v9, 3);
        OS_RestoreInterrupts(v2);
        return 0;
    }
    v3 = &v1->mUnk_20;
    if (((1 << a1) & 0x1fc) != 0) {
        *(s32 *) ((u8 *) v9 + 0xc) |= 4;
    }
    v4 = *(struct Unk02009828 **) ((u8 *) v9);
    v5 = *(s32 *) ((u8 *) v9 + 4);
    if (v4) {
        *(s32 *) ((u8 *) v4 + 4) = v5;
    }
    if (v5 != 0) {
        *(struct Unk02009828 **) ((u8 *) v5) = v4;
    }
    for (v6 = *(struct Unk02009828 **) ((u8 *) v3 + 4); v6; v6 = *(struct Unk02009828 **) ((u8 *) v6 + 4)) {
        v3 = v6;
    }
    *(struct Unk02009828 **) ((u8 *) v3 + 4) = v9;
    *(struct Unk02009828 **) ((u8 *) v9) = v3;
    v7 = 0;
    *(s32 *) ((u8 *) v9 + 4) = v7;
    if ((*(s32 *) ((u8 *) v1 + 0x1c) & 8) != 0) {
        v7 = 1;
    }
    if (v7 == 0 && (*(s32 *) ((u8 *) v1 + 0x1c) & 0x10) == 0) {
        *(s32 *) ((u8 *) v1 + 0x1c) |= 0x10;
        OS_RestoreInterrupts(v2);
        if ((*(s32 *) ((u8 *) v1 + 0x58) & 0x200) != 0) {
            (*(s32(**)())((u8 *) v1 + 0x54))(v9, 9);
        }
        v8 = OS_DisableInterrupts();
        *(s32 *) ((u8 *) v9 + 0xc) |= 0x40;
        if (((*(s32 *) ((u8 *) v9 + 0xc) & 4) != 0) == 0) {
            OS_RestoreInterrupts(v8);
            FSi_ExecuteAsyncCommand((FSFile *) v9);
            return 1;
        }
        OS_RestoreInterrupts(v8);
    } else {
        if (((*(s32 *) ((u8 *) v9 + 0xc) & 4) != 0) == 0) {
            OS_RestoreInterrupts(v2);
            return 1;
        }
        do {
            OS_SleepThread((OSThreadQueue *) (&v9->mUnk_18));
        } while ((*(s32 *) ((u8 *) v9 + 0xc) & 0x40) == 0);
        OS_RestoreInterrupts(v2);
    }
    return FSi_ExecuteSyncCommand((FSFile *) v9);
}

void func_020091f8(FSArchive *a0) {
    MI_CpuFill8(((struct Unk020c4b28 *) a0), 0, 0x5c);
    ((struct Unk020c4b28 *) a0)->mUnk_10 = 0;
    ((struct Unk020c4b28 *) a0)->mUnk_0c = ((struct Unk020c4b28 *) a0)->mUnk_10;
    ((struct Unk020c4b28 *) a0)->mUnk_18 = 0;
    ((struct Unk020c4b28 *) a0)->mUnk_14 = ((struct Unk020c4b28 *) a0)->mUnk_18;
}
