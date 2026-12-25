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

// non-matching: frame, pool, regs, order: 18 words differ (first +0x1c)
s32 func_02018708(struct Unk0201790cY *a0, s32 a1, s32 a2) {
    s32 v1;
    s32 v2;
    u8 b4[2];
    u8 b6[22];

    MI_CpuCopy8(a0, (void *) ((s32) b6), a1 << 1);
    *(u8 *) ((u8 *) b4) = (*(u8 *) ((u8 *) b4) & ~0xf) | a2 & 0xff & 0xf;
    v1 = *(u8 *) ((u8 *) b4) & ~0xf0;
    *(u8 *) ((u8 *) b4 + 1) = a1;
    *(u8 *) ((u8 *) b4) = v1;
    MI_CpuCopy8((void *) ((s32) data_02080acc), (void *) ((s32) &data_020c8188), 0xe);
    v2 = func_02016808();
    MI_CpuFill8((void *) ((s32) data_020c8210), 0, 0xb100);
    if (func_02012ed8((s32) data_020c8210, (struct Unk02012ed8 *) ((s32) b4), 0x218, v2, 2) != 0) {
        return -1;
    }
    MB_SetParentCommParam(0x100, 4);
    MB_CommSetParentStateCallback((void (*)())((s32) func_020187d8));
    func_0201678c(1);
    return 0;
}

// non-matching: size, frame: 4 bytes larger (0x118 vs 0x114); 43 words differ (first +0x0)
s32 func_020185f4(u8 *a0) {
    s32 v1;
    u8 *v2;
    u8 b0[76];

    func_0201678c(9);
    if (*(s32 *) (a0) == 0) {
        func_0201678c(4);
        return 0;
    }
    func_02009c90((struct Unk02009c90 *) ((s32) b0));
    if (FS_OpenFile((FSFile *) ((s32) b0), (char *) (*(s32 *) (a0))) == 0) {
        func_0201678c(4);
        return 0;
    }
    v1 = func_02011b80((struct Unk020098f8 *) ((s32) b0));
    if (v1 == 0) {
        func_0201678c(4);
        return 0;
    }
    v2 = func_0202e6ac(v1, 0, 0x10);
    *(s32 *) ((u8 *) &data_020c8184) = (s32) v2;
    if (v2 == 0) {
        return 0;
    }
    if (func_02011714((struct Unk020098f8 *) ((s32) b0), v2, v1) == 0) {
        FS_CloseFile((FSFile *) ((s32) b0));
    }
    if (MB_RegisterFile(a0, (SegmentBuffer *) (*(s32 *) ((u8 *) &data_020c8184))) == 0) {
        FS_CloseFile((FSFile *) ((s32) b0));
        func_0201678c(4);
        return 0;
    }
    FS_CloseFile((FSFile *) ((s32) b0));
    return 1;
}

// non-matching: size: 4 bytes smaller (0x34 vs 0x38); 2 words differ (first +0x10)
s32 func_020185bc(s32 a0) {
    u16 v1;

    for (v1 = 0; v1 < 0x10; v1++) {
        if ((a0 & (1 << v1)) != 0) {
            return v1;
        }
    }
    return 0;
}

// non-matching: regs, order: 41 words differ (first +0x1c)
void func_020184d4(s32 a0) {
    u32 v1;
    s32 v2;
    s32 v3;
    s32 v4;
    s32 v5;
    s32 v6;
    s32 v7;
    s32 v8;
    s32 v9;
    s32 v10;
    s32 v11;
    s32 v12;

    if (MB_CommResponseRequest(a0, 0) == 0) {
        v1 = ~(1 << a0) << 0x10;
        func_0201801c();
        v2 = data_020c8188.mUnk_04 & (v1 >> 0x10);
        v3 = data_020c8188.mUnk_06 & (v1 >> 0x10);
        v4 = data_020c8188.mUnk_08 & (v1 >> 0x10);
        v5 = data_020c8188.mUnk_0a & (v1 >> 0x10);
        v6 = data_020c8188.mUnk_0c & (v1 >> 0x10);
        data_020c8188.mUnk_02 = data_020c8188.mUnk_02 & (v1 >> 0x10);
        data_020c8188.mUnk_04 = v2;
        data_020c8188.mUnk_06 = v3;
        data_020c8188.mUnk_08 = v4;
        data_020c8188.mUnk_0a = v5;
        data_020c8188.mUnk_0c = v6;
        func_02018004();
        MB_DisconnectChild(a0);
        return;
    }
    func_0201801c();
    v7 = ~(1 << a0);
    v8 = data_020c8188.mUnk_06 & v7;
    v9 = data_020c8188.mUnk_04 & v7;
    v10 = data_020c8188.mUnk_08 & v7;
    v11 = data_020c8188.mUnk_0a & v7;
    v12 = data_020c8188.mUnk_0c & v7;
    data_020c8188.mUnk_02 = data_020c8188.mUnk_02 & v7;
    data_020c8188.mUnk_06 = v8;
    data_020c8188.mUnk_04 = v9;
    data_020c8188.mUnk_08 = v10;
    data_020c8188.mUnk_0a = v11;
    data_020c8188.mUnk_0c = v12;
    func_02018004();
}

// non-matching: size, frame: 16 bytes smaller (0x10c vs 0x11c); 53 words differ (first +0x0)
void func_02018398(s32 a0) {
    s32 v1;
    u16 v2;
    u32 v3;
    s32 v4;

    v1 = 1 << a0;
    v2 = v1;
    if ((data_020c8188.mUnk_06 & v2) == 0) {
        return;
    }
    if (MB_CommResponseRequest(a0, 2) == 0) {
        v3 = ~v1 << 0x10;
        func_0201801c();
        data_020c8188.mUnk_02 = data_020c8188.mUnk_02 & (v3 >> 0x10);
        data_020c8188.mUnk_04 = data_020c8188.mUnk_04 & (v3 >> 0x10);
        data_020c8188.mUnk_06 = data_020c8188.mUnk_06 & (v3 >> 0x10);
        data_020c8188.mUnk_08 = data_020c8188.mUnk_08 & (v3 >> 0x10);
        data_020c8188.mUnk_0a = data_020c8188.mUnk_0a & (v3 >> 0x10);
        data_020c8188.mUnk_0c = data_020c8188.mUnk_0c & (v3 >> 0x10);
        func_02018004();
        MB_DisconnectChild(a0);
        return;
    }
    func_0201801c();
    v4 = ~v2;
    data_020c8188.mUnk_08 = data_020c8188.mUnk_08 & v4;
    data_020c8188.mUnk_02 = data_020c8188.mUnk_02 & v4;
    data_020c8188.mUnk_04 = data_020c8188.mUnk_04 & v4;
    data_020c8188.mUnk_0a = data_020c8188.mUnk_0a & v4;
    data_020c8188.mUnk_0c = data_020c8188.mUnk_0c & v4;
    data_020c8188.mUnk_06 = data_020c8188.mUnk_06 & v4;
    data_020c8188.mUnk_08 = data_020c8188.mUnk_08 | v2;
    func_02018004();
}

// non-matching: regs, order: 59 words differ (first +0x8)
void func_02018230(void) {
    s32 v1;
    u16 v2;
    s32 v3;
    s32 v4;
    u32 v5;
    s32 v6;
    s32 v7;
    s32 v8;
    s32 v9;
    s32 v10;
    u32 v11;
    s32 v12;
    s32 v13;
    s32 v14;
    s32 v15;
    s32 v16;

    v1 = 0;
    for (v2 = 0; v2 < 0x10; v2++) {
        v3 = 1 << v2;
        v4 = data_020c8188.mUnk_06 & v3;
        if (v4 != 0) {
            if (data_020c8180 != 0) {
                if (func_02018c0c(v2) == 1) {
                    v11 = ~v3 << 0x10;
                    func_0201801c();
                    v12 = data_020c8188.mUnk_04 & (v11 >> 0x10);
                    v13 = data_020c8188.mUnk_06 & (v11 >> 0x10);
                    v14 = data_020c8188.mUnk_08 & (v11 >> 0x10);
                    v15 = data_020c8188.mUnk_0a & (v11 >> 0x10);
                    v16 = data_020c8188.mUnk_0c & (v11 >> 0x10);
                    data_020c8188.mUnk_02 = data_020c8188.mUnk_02 & (v11 >> 0x10);
                    data_020c8188.mUnk_04 = v12;
                    data_020c8188.mUnk_06 = v13;
                    data_020c8188.mUnk_08 = v14;
                    data_020c8188.mUnk_0a = v15;
                    data_020c8188.mUnk_0c = v16;
                    func_02018004();
                    MB_DisconnectChild(v2);
                }
            } else if ((data_020c8188.mUnk_04 & v3) == 0) {
                if (v4 == 0) {
                    v5 = ~v3 << 0x10;
                    func_0201801c();
                    v6 = data_020c8188.mUnk_04 & (v5 >> 0x10);
                    v7 = data_020c8188.mUnk_06 & (v5 >> 0x10);
                    v8 = data_020c8188.mUnk_08 & (v5 >> 0x10);
                    v9 = data_020c8188.mUnk_0a & (v5 >> 0x10);
                    v10 = data_020c8188.mUnk_0c & (v5 >> 0x10);
                    data_020c8188.mUnk_02 = data_020c8188.mUnk_02 & (v5 >> 0x10);
                    data_020c8188.mUnk_04 = v6;
                    data_020c8188.mUnk_06 = v7;
                    data_020c8188.mUnk_08 = v8;
                    data_020c8188.mUnk_0a = v9;
                    data_020c8188.mUnk_0c = v10;
                    func_02018004();
                    MB_DisconnectChild(v2);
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

// non-matching: regs, order: 53 words differ (first +0x14)
void func_020180a0(s32 a0, s32 a1) {
    u16 v1;
    s32 v2;
    u32 v3;
    s32 v4;
    s32 v5;
    s32 v6;
    s32 v7;
    s32 v8;
    s32 v9;
    u32 v10;
    s32 v11;
    s32 v12;
    s32 v13;
    s32 v14;
    s32 v15;

    if (a1 != 0) {
        for (v1 = 0; v1 < 0x10; v1++) {
            if (v1 != a0) {
                v2 = 1 << v1;
                if ((data_020c8188.mUnk_02 & v2) != 0 || (data_020c8188.mUnk_04 & v2) != 0 ||
                    (data_020c8188.mUnk_06 & v2) != 0 || (data_020c8188.mUnk_08 & v2) != 0 ||
                    (data_020c8188.mUnk_0a & v2) != 0) {
                    v3 = ~v2 << 0x10;
                    func_0201801c();
                    v4 = data_020c8188.mUnk_04 & (v3 >> 0x10);
                    v5 = data_020c8188.mUnk_06 & (v3 >> 0x10);
                    v6 = data_020c8188.mUnk_08 & (v3 >> 0x10);
                    v7 = data_020c8188.mUnk_0a & (v3 >> 0x10);
                    v8 = data_020c8188.mUnk_0c & (v3 >> 0x10);
                    data_020c8188.mUnk_02 = data_020c8188.mUnk_02 & (v3 >> 0x10);
                    data_020c8188.mUnk_04 = v4;
                    data_020c8188.mUnk_06 = v5;
                    data_020c8188.mUnk_08 = v6;
                    data_020c8188.mUnk_0a = v7;
                    data_020c8188.mUnk_0c = v8;
                    func_02018004();
                    MB_DisconnectChild(v1);
                }
            }
        }
    }
    v9 = 1 << a0;
    if ((data_020c8188.mUnk_0a & v9) == 0) {
        return;
    }
    if (MB_CommResponseRequest(a0, 3) == 0) {
        v10 = ~v9 << 0x10;
        func_0201801c();
        v11 = data_020c8188.mUnk_04 & (v10 >> 0x10);
        v12 = data_020c8188.mUnk_06 & (v10 >> 0x10);
        v13 = data_020c8188.mUnk_08 & (v10 >> 0x10);
        v14 = data_020c8188.mUnk_0a & (v10 >> 0x10);
        v15 = data_020c8188.mUnk_0c & (v10 >> 0x10);
        data_020c8188.mUnk_02 = data_020c8188.mUnk_02 & (v10 >> 0x10);
        data_020c8188.mUnk_04 = v11;
        data_020c8188.mUnk_06 = v12;
        data_020c8188.mUnk_08 = v13;
        data_020c8188.mUnk_0a = v14;
        data_020c8188.mUnk_0c = v15;
        func_02018004();
        MB_DisconnectChild(a0);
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
