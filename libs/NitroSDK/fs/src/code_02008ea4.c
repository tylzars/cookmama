#include "code_02008ea4.h"
#include "archive_register_load_and_command_queue.h"
#include "code_02004850.h"
#include "code_02004b18.h"
#include "code_020082e8.h"
#include "code_020091a8.h"
#include "code_020094d8.h"
#include "code_020096d0.h"
#include "code_020096f4.h"
#include "code_02009748.h"
#include "code_020097ac.h"
#include "code_020098f8.h"
#include "code_02009990.h"
#include "file_command_handlers.h"

u32 func_020090e8(FSArchive *a0, const char *a1, s32 a2) {
    s32 v1;
    s32 v2;
    struct Unk020c4b28 *v3;
    struct Unk020c4b28 *v4;

    v1 = 0;
    v2 = OS_DisableInterrupts();
    if (!FS_FindArchive(((void *) a1), a2)) {
        v3 = arc_list;
        if (!v3) {
            arc_list = ((struct Unk020c4b28 *) a0);
            data_020c4b2c.mUnk_00.mUnk_00 = ((struct Unk020c4b28 *) a0);
            data_020c4b2c.mUnk_00.mUnk_08 = 0;
            data_020c4b2c.mUnk_00.mUnk_06 = 0;
            data_020c4b2c.mUnk_00.mUnk_04 = 0;
        } else {
            for (v4 = v3->mUnk_04; v4; v4 = v4->mUnk_04) {
                v3 = v4;
            }
            v3->mUnk_04 = ((struct Unk020c4b28 *) a0);
            ((struct Unk020c4b28 *) a0)->mUnk_08 = v3;
        }
        ((struct Unk020c4b28 *) a0)->mUnk_00 = FSi_GetPackedName(((void *) a1), a2);
        v1 = 1;
        ((struct Unk020c4b28 *) a0)->mUnk_1c = ((struct Unk020c4b28 *) a0)->mUnk_1c | 1;
    }
    OS_RestoreInterrupts(v2);
    return v1;
}

u32 func_02009070(FSArchive *a0, u8 *a1, u32 a2, u32 a3, u32 a4, u32 a5, FS_ARCHIVE_READ_FUNC a6,
                  FS_ARCHIVE_WRITE_FUNC a7) {
    s32 (*v1)();
    s32 (*v2)();

    ((struct Unk020c4b28 *) a0)->mUnk_28 = ((s32) a1);
    ((struct Unk020c4b28 *) a0)->mUnk_30 = a3;
    ((struct Unk020c4b28 *) a0)->mUnk_3c = a2;
    ((struct Unk020c4b28 *) a0)->mUnk_2c = ((struct Unk020c4b28 *) a0)->mUnk_3c;
    ((struct Unk020c4b28 *) a0)->mUnk_38 = a5;
    v1 = ((s32(*)()) a6);
    ((struct Unk020c4b28 *) a0)->mUnk_40 = a4;
    ((struct Unk020c4b28 *) a0)->mUnk_34 = ((struct Unk020c4b28 *) a0)->mUnk_40;
    if (v1 == 0) {
        v1 = func_02009720;
    }
    v2 = ((s32(*)()) a7);
    ((struct Unk020c4b28 *) a0)->mUnk_48 = v1;
    if (v2 == 0) {
        v2 = func_020096f4;
    }
    ((struct Unk020c4b28 *) a0)->mUnk_4c = v2;
    ((struct Unk020c4b28 *) a0)->mUnk_50 = ((struct Unk020c4b28 *) a0)->mUnk_48;
    ((struct Unk020c4b28 *) a0)->mUnk_44 = 0;
    ((struct Unk020c4b28 *) a0)->mUnk_1c = ((struct Unk020c4b28 *) a0)->mUnk_1c | 2;
    return 1;
}

// non-matching: size: 4 bytes smaller (0x128 vs 0x12c); 11 words differ (first +0x1c)
s32 func_02008f44(struct Unk02008f44 *a0, s32 a1, u32 a2) {
    u32 v1;
    s32 v2;
    s32 v3;
    s32 v4;
    void *v5;
    u8 b4[72];

    v1 = (a0->mUnk_30 + a0->mUnk_38 + 0x3f) & ~0x1f;
    if (v1 <= a2) {
        v2 = (a1 + 0x1f) & ~0x1f;
        func_02009c90((struct Unk02009c90 *) b4);
        v3 = a0->mUnk_2c;
        if (func_02009a0c((struct Unk020098f8 *) b4, a0, v3, v3 + a0->mUnk_30, -1) != 0) {
            if (func_02009818(b4, (void *) v2, a0->mUnk_30) < 0) {
                MI_CpuFill8((void *) v2, 0, a0->mUnk_30);
            }
            FS_CloseFile((FSFile *) b4);
        }
        a0->mUnk_2c = v2;
        v4 = (s32) a0->mUnk_34;
        v5 = (void *) (v2 + a0->mUnk_30);
        if (func_02009a0c((struct Unk020098f8 *) b4, a0, v4, v4 + a0->mUnk_38, -1) != 0) {
            if (func_02009818(b4, v5, a0->mUnk_38) < 0) {
                MI_CpuFill8(v5, 0, a0->mUnk_38);
            }
            FS_CloseFile((FSFile *) b4);
        }
        a0->mUnk_34 = v5;
        a0->mUnk_44 = a1;
        a0->mUnk_50 = FSi_ReadMemoryCore;
        a0->mUnk_1c = a0->mUnk_1c | 4;
    }
    return v1;
}

void func_02008f24(FSArchive *a0, FS_ARCHIVE_PROC_FUNC a1, u32 a2) {
    s32 v1;
    s32 v2;
    v1 = (s32) a1;
    v2 = (s32) a2;
    if (v2 == 0) {
        v1 = 0;
    } else if (v1 == 0) {
        v2 = 0;
    }
    ((struct Unk020c4b28 *) a0)->mUnk_54 = v1;
    ((struct Unk020c4b28 *) a0)->mUnk_58 = v2;
}

// non-matching: size: 4 bytes smaller (0x7c vs 0x80); 10 words differ (first +0x8)
void func_02008ea4(struct Unk02008ea4 *a0, s32 a1) {
    struct Unk02009828 *v1;
    struct Unk02009828 *v2;
    struct Unk02009828 *v3;
    s32 v4;

    if ((a0->mUnk_1c & 0x100) != 0) {
        v1 = a0->mUnk_24;
        a0->mUnk_1c = a0->mUnk_1c & ~0x100;
        FSi_ReleaseCommand((FSFile *) v1, a1);
        v2 = ((struct Unk02009828 *) func_020094d8((FSArchive *) a0));
        if (!v2) {
            return;
        }
        FSi_ExecuteAsyncCommand((FSFile *) v2);
        return;
    }
    v3 = a0->mUnk_24;
    v4 = OS_DisableInterrupts();
    v3->mUnk_14 = a1;
    a0->mUnk_1c = a0->mUnk_1c & ~0x200;
    OS_WakeupThread((OSThreadQueue *) ((struct Unk020054b8 *) a0->mUnk_0c));
    OS_RestoreInterrupts(v4);
}
