#include "code_020082e8.h"
#include "code_02004b18.h"
#include "code_020091a8.h"
#include "file_command_handlers.h"

// non-matching: size: 24 bytes smaller (0x164 vs 0x17c); 44 words differ (first +0x14)
s32 func_020082e8(FSFile *a0, u32 a1) {
    s32 v1;
    struct Unk020082e8Y *v2;
    s32 v3;
    s32 v4;
    s32 v5;
    s32 v6;
    struct Unk020082e8Z *v7;
    s32 v8;

    v1 = 1;
    v2 = ((struct Unk02009c90 *) a0)->mUnk_08;
    v3 = v1 << a1;
    if ((((struct Unk02009c90 *) a0)->mUnk_0c & 4) == 0) {
        v1 = 0;
    }
    if (v1 != 0) {
        v2->mUnk_1c = v2->mUnk_1c | 0x200;
    } else {
        v2->mUnk_1c = v2->mUnk_1c | 0x100;
    }
    if ((v2->mUnk_58 & v3) != 0) {
        v4 = v2->mUnk_54(((struct Unk02009c90 *) a0), a1);
        switch (v4) {
            case 0:
            case 1:
            case 4:
                ((struct Unk02009c90 *) a0)->mUnk_14 = v4;
                break;
            case 8:
                v2->mUnk_58 = v2->mUnk_58 & ~v3;
                v4 = 7;
                break;
        }
    } else {
        v4 = 7;
    }
    if (v4 == 7) {
        v4 = data_02080a84[a1](((struct Unk02009c90 *) a0));
    }
    if (v4 == 6) {
        v5 = (((struct Unk02009c90 *) a0)->mUnk_0c & 4) != 0;
        if (v5 != 0) {
            v6 = OS_DisableInterrupts();
            if ((v2->mUnk_1c & 0x200) != 0) {
                v7 = &v2->mUnk_0c;
                do {
                    OS_SleepThread((OSThreadQueue *) v7);
                } while ((v2->mUnk_1c & 0x200) != 0);
            }
            v4 = ((struct Unk02009c90 *) a0)->mUnk_14;
            OS_RestoreInterrupts(v6);
        }
    } else {
        v8 = (((struct Unk02009c90 *) a0)->mUnk_0c & 4) != 0;
        if (v8 != 0) {
            v2->mUnk_1c = v2->mUnk_1c & ~0x200;
            ((struct Unk02009c90 *) a0)->mUnk_14 = v4;
        } else {
            v2->mUnk_1c = v2->mUnk_1c & ~0x100;
            FSi_ReleaseCommand((FSFile *) ((struct Unk02009c90 *) a0), v4);
        }
    }
    return v4;
}
