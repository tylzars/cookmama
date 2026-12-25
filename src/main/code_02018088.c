#include "main/code_02018088.h"
#include "code_020082e8.h"
#include "code_020084c8.h"
#include "code_02008ea4.h"
#include "code_020091a8.h"
#include "code_020098f8.h"
#include "code_02009990.h"
#include "code_020100d4.h"
#include "code_02011324.h"
#include "code_02011714.h"
#include "code_02012770.h"
#include "code_02012dc4.h"
#include "code_02012ed8.h"
#include "main/code_020166d8.h"
#include "main/code_02017158.h"
#include "main/code_02017df0.h"
#include "main/code_020187d8.h"
#include "main/code_0202dfd8.h"
#include "multiboot_parent_callback_and_block_info.h"

s32 data_020c8180;
struct Unk020c8188 data_020c8188;

const u8 data_02080acc[16] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
u8 data_020c8210[45312];

static inline void clearChildBit(s32 a0) {
    u16 v1 = ~a0;

    func_0201801c();
    data_020c8188.mUnk_02 &= v1;
    data_020c8188.mUnk_04 &= v1;
    data_020c8188.mUnk_06 &= v1;
    data_020c8188.mUnk_08 &= v1;
    data_020c8188.mUnk_0a &= v1;
    data_020c8188.mUnk_0c &= v1;
    func_02018004();
}

static inline void dropChild(s32 a0, s32 a1) {
    clearChildBit(a1);
    MB_DisconnectChild(a0);
}

s32 func_02018708(struct Unk0201790cY *a0, s32 a1, s32 a2) {
    s32 v1;
    MBUserInfo v2;

    MI_CpuCopy8(a0, v2.mName, a1 << 1);
    v2.mUnk_00 = (u8) a2;
    v2.mNameLength = a1;
    v2.mUnk_00b = 0;
    MI_CpuCopy8(data_02080acc, &data_020c8188, 0xe);
    v1 = func_02016808();
    MI_CpuFill8(data_020c8210, 0, 0xb100);
    if (func_02012ed8((u32) data_020c8210, &v2, 0x218, v1, 2) != 0) {
        return -1;
    }
    MB_SetParentCommParam(0x100, 4);
    MB_CommSetParentStateCallback((void (*)()) func_020187d8);
    func_0201678c(1);
    return 0;
}

s32 func_020185f4(u8 *a0) {
    s32 v1;
    u8 *v2;
    FSFile b0;

    func_0201678c(9);
    if (*(s32 *) (a0) == 0) {
        func_0201678c(4);
        return 0;
    }
    func_02009c90(&b0);
    if (FS_OpenFile(&b0, *(char **) a0) == 0) {
        func_0201678c(4);
        return 0;
    }
    v1 = func_02011b80(&b0);
    if (v1 == 0) {
        func_0201678c(4);
        return 0;
    }
    v2 = func_0202e6ac(v1, 0, 0x10);
    data_020c8184.mUnk_00 = v2;
    if (v2 == 0) {
        return 0;
    }
    if (func_02011714(&b0, v2, v1) == 0) {
        FS_CloseFile(&b0);
    }
    if (MB_RegisterFile(a0, (SegmentBuffer *) data_020c8184.mUnk_00) == 0) {
        FS_CloseFile(&b0);
        func_0201678c(4);
        return 0;
    }
    FS_CloseFile(&b0);
    return 1;
}

s32 func_020185bc(s32 a0) {
    u16 v1;

    for (v1 = 0; v1 < 0x10; v1++) {
        if ((a0 & (1 << v1)) != 0) {
            return (u16) (s32) v1;
        }
    }
    return 0;
}

void func_020184d4(s32 a0) {
    s32 v1;

    if (MB_CommResponseRequest(a0, 0) == 0) {
        dropChild(a0, 1 << a0);
        return;
    }
    func_0201801c();
    v1 = ~(1 << a0);
    data_020c8188.mUnk_02 &= v1;
    data_020c8188.mUnk_06 &= v1;
    data_020c8188.mUnk_04 &= v1;
    data_020c8188.mUnk_08 &= v1;
    data_020c8188.mUnk_0a &= v1;
    data_020c8188.mUnk_0c &= v1;
    func_02018004();
}

s32 func_020184b4(s32 a0) {
    data_020c8180 = a0;
    return func_020167a4(0xf, 7);
}

void func_02018398(s32 a0) {
    u16 v2;
    s32 v4;

    v2 = 1 << a0;
    if ((data_020c8188.mUnk_06 & v2) == 0) {
        return;
    }
    if (MB_CommResponseRequest(a0, 2) == 0) {
        dropChild(a0, 1 << a0);
        return;
    }
    func_0201801c();
    v4 = ~v2;
    data_020c8188.mUnk_02 &= v4;
    data_020c8188.mUnk_04 &= v4;
    data_020c8188.mUnk_0a &= v4;
    data_020c8188.mUnk_0c &= v4;
    data_020c8188.mUnk_06 &= v4;
    data_020c8188.mUnk_08 &= v4;
    data_020c8188.mUnk_08 |= v2;
    func_02018004();
}

void func_02018230(void) {
    u16 v2;
    s32 v1;
    s32 v3;
    s32 v4;

    v1 = 0;
    for (v2 = 0; v2 < 0x10; v2++) {
        v3 = 1 << v2;
        v4 = data_020c8188.mUnk_06 & v3;
        if (v4 != 0) {
            if (data_020c8180 != 0) {
                if (func_02018c0c(v2) == 1) {
                    dropChild(v2, v3);
                }
            } else if ((data_020c8188.mUnk_04 & v3) == 0) {
                if (v4 == 0) {
                    dropChild(v2, v3);
                } else {
                    func_02018398(v2);
                    v1 = 1;
                }
            }
        }
    }
    if (v1 == 0) {
        return;
    }
    func_0201678c(0xa);
}

void func_020180a0(s32 a0, s32 a1) {
    u16 v1;
    s32 v2;
    s32 v9;

    if (a1 != 0) {
        for (v1 = 0; v1 < 0x10; v1++) {
            if (v1 != a0) {
                v2 = 1 << v1;
                if ((data_020c8188.mUnk_02 & v2) != 0 || (data_020c8188.mUnk_04 & v2) != 0 ||
                    (data_020c8188.mUnk_06 & v2) != 0 || (data_020c8188.mUnk_08 & v2) != 0 ||
                    (data_020c8188.mUnk_0a & v2) != 0) {
                    dropChild(v1, v2);
                }
            }
        }
    }
    v9 = 1 << a0;
    if ((data_020c8188.mUnk_0a & v9) == 0) {
        return;
    }
    if (MB_CommResponseRequest(a0, 3) == 0) {
        dropChild(a0, v9);
    }
    if (a1 == 0) {
        return;
    }
    func_0201678c(0xb);
}

void func_02018088(void) {
    func_0201803c();
    func_020166d8();
}
