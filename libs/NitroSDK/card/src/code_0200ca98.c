#include "code_0200ca98.h"
#include "card_backup_identify_and_requests.h"
#include "code_02004850.h"
#include "code_020049cc.h"
#include "code_02004ae4.h"
#include "code_02004b18.h"
#include "code_02006440.h"
#include "code_020084c8.h"
#include "code_02008ea4.h"
#include "code_0200c768.h"
#include "code_0200c7d4.h"
#include "code_0200c800.h"
#include "code_0200d360.h"
#include "code_0200d794.h"
#include "code_0200d82c.h"
#include "code_0200da90.h"
#include "code_0200db00.h"
#include "main/code_02000b44.h"
#include "thread_scheduler_2.h"

void func_0200d250(void) {
    s32 (**v1)();
    struct Unk0200d250Z *v2;
    s32 (*v3)();
    s32 v4;
    s32 v5;

    v1 = (s32(**)())(&data_020c5340);
    if (func_0200d794((struct Unk0200d794Z *) v1) != 0) {
        (*v1)(v1);
    }
    v2 = (struct Unk0200d250Z *) (&gAccessState);
    func_0200da90(CARDi_ReadRomIDCore());
    *v2->mUnk_00 = 0;
    v3 = v2->mUnk_38;
    v4 = v2->mUnk_3c;
    v5 = OS_DisableInterrupts();
    v2->mUnk_114 = v2->mUnk_114 & ~0x4c;
    OS_WakeupThread((OSThreadQueue *) ((struct Unk020054b8 *) v2->mUnk_10c));
    if ((v2->mUnk_114 & 0x10) != 0) {
        OS_WakeupThreadDirect((OSThread *) v2->mUnk_44);
    }
    OS_RestoreInterrupts(v5);
    if (v3 == 0) {
        return;
    }
    v3(v4);
}

void CARD_Init(void) {
    struct Unk0200d0a4Z *v1;

    v1 = (struct Unk0200d0a4Z *) (&gAccessState);
    if (v1->mUnk_114 != 0) {
        return;
    }
    v1->mUnk_114 = 1;
    v1->mUnk_24 = 0;
    v1->mUnk_20 = v1->mUnk_24;
    v1->mUnk_1c = v1->mUnk_20;
    v1->mUnk_28 = -1;
    v1->mUnk_38 = 0;
    v1->mUnk_3c = 0;
    data_020c5320 = 0;
    func_0200c810();
    data_020c5340 = func_0200d08c();
    CARD_InitPulledOutCallback();
}

void func_0200d098(void) {
    func_0200c768();
}

s32 func_0200d08c(void) {
    return (s32) func_0200d360;
}

// non-matching: size: 4 bytes smaller (0x1b8 vs 0x1bc); 32 words differ (first +0x20)
void func_0200ced0(struct Unk0200ced0X *a0) {
    s32 v1;
    s32 v2;
    s32 v3;
    struct Unk0200ced0Y *v4;
    s32 v5;
    u32 v6;
    struct Unk0200ced0Z *v7;
    s32 (*v8)();
    s32 v9;
    s32 v10;

    v1 = a0->mUnk_2c;
    v2 = a0->mUnk_34;
    v3 = a0->mUnk_30;
    func_02000b44(0x2000b70);
    v4 = &a0->mUnk_120;
    v5 = 1;
    do {
        v6 = a0->mUnk_24;
        v7 = a0->mUnk_00;
        if (v6 > 0x100) {
            v6 = 0x100;
        }
        v7->mUnk_14 = v6;
        if ((a0->mUnk_114 & 0x40) != 0) {
            a0->mUnk_114 = a0->mUnk_114 & ~0x40;
            a0->mUnk_00->mUnk_00 = 7;
            break;
        }
        if (v2 == 0) {
            DC_InvalidateRange(&a0->mUnk_120, v6);
            a0->mUnk_00->mUnk_0c = a0->mUnk_1c;
            a0->mUnk_00->mUnk_10 = v4;
        } else {
            MI_CpuCopy8(a0->mUnk_1c, v4, v6);
            DC_FlushRange(&a0->mUnk_120, v6);
            DC_WaitWriteBufferEmpty();
            a0->mUnk_00->mUnk_0c = v4;
            a0->mUnk_00->mUnk_10 = a0->mUnk_20;
        }
        if (func_0200d82c((struct Unk0200d82c *) a0, v1, v3) != 0) {
            if (v2 == 2) {
                if (func_0200d82c((struct Unk0200d82c *) a0, 9, v5) == 0) {
                    break;
                }
            } else if (v2 == 0) {
                MI_CpuCopy8(&a0->mUnk_120, a0->mUnk_20, v6);
            }
        } else {
            break;
        }
        a0->mUnk_1c = (void *) ((u8 *) a0->mUnk_1c + v6);
        a0->mUnk_20 = (void *) ((u8 *) a0->mUnk_20 + v6);
        a0->mUnk_24 = a0->mUnk_24 - v6;
    } while (a0->mUnk_24 != 0);
    v8 = a0->mUnk_38;
    v9 = a0->mUnk_3c;
    v10 = OS_DisableInterrupts();
    a0->mUnk_114 = a0->mUnk_114 & ~0x4c;
    OS_WakeupThread((OSThreadQueue *) ((struct Unk020054b8 *) a0->mUnk_10c));
    if ((a0->mUnk_114 & 0x10) != 0) {
        OS_WakeupThreadDirect((OSThread *) a0->mUnk_44);
    }
    OS_RestoreInterrupts(v10);
    if (v8 == 0) {
        return;
    }
    v8(v9);
}

s32 func_0200cddc(u16 *a0, u16 *a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7, s32 a8) {
    struct Unk0200cddcY *v1;
    s32 v2;
    struct Unk0200cddcZ *v3;

    v1 = (struct Unk0200cddcY *) (&gAccessState);
    func_02000b44(0x2000b70);
    v2 = OS_DisableInterrupts();
    if ((v1->mUnk_114 & 4) != 0) {
        v3 = &v1->mUnk_10c;
        do {
            OS_SleepThread((OSThreadQueue *) v3);
        } while ((v1->mUnk_114 & 4) != 0);
    }
    v1->mUnk_114 = v1->mUnk_114 | 4;
    v1->mUnk_38 = a3;
    v1->mUnk_3c = a4;
    OS_RestoreInterrupts(v2);
    v1->mUnk_1c = a0;
    v1->mUnk_20 = a1;
    v1->mUnk_24 = a2;
    v1->mUnk_2c = a6;
    v1->mUnk_30 = a7;
    v1->mUnk_34 = a8;
    if (a5 != 0) {
        func_0200ca50(func_0200ced0);
        return 1;
    }
    gAccessState.mUnk_104 = OSi_ThreadInfo.mUnk_04;
    func_0200ced0((struct Unk0200ced0X *) v1);
    return *v1->mUnk_00 == 0;
}

s32 func_0200cc94(s32 a0) {
    struct Unk0200cc94W *v1;
    s32 v2;
    struct Unk0200cc94Y *v3;
    s32 (*v4)();
    s32 v5;
    s32 v6;

    v1 = (struct Unk0200cc94W *) (&gAccessState);
    func_02000b44(0x2000b70);
    if (a0 == 0) {
        func_02006440();
    }
    CARD_CheckEnabled();
    v2 = OS_DisableInterrupts();
    if ((v1->mUnk_114 & 4) != 0) {
        v3 = &v1->mUnk_10c;
        do {
            OS_SleepThread((OSThreadQueue *) v3);
        } while ((v1->mUnk_114 & 4) != 0);
    }
    v1->mUnk_114 = v1->mUnk_114 | 4;
    v1->mUnk_38 = 0;
    v1->mUnk_3c = 0;
    OS_RestoreInterrupts(v2);
    func_0200ca98(a0);
    gAccessState.mUnk_104 = OSi_ThreadInfo.mUnk_04;
    func_0200d82c((struct Unk0200d82c *) v1, 2, 1);
    v1->mUnk_00->mUnk_0c = 0;
    v1->mUnk_00->mUnk_10 = &v1->mUnk_120;
    v1->mUnk_00->mUnk_14 = 1;
    func_0200d82c((struct Unk0200d82c *) v1, 6, 1);
    v4 = v1->mUnk_38;
    v5 = v1->mUnk_3c;
    v6 = OS_DisableInterrupts();
    v1->mUnk_114 = v1->mUnk_114 & ~0x4c;
    OS_WakeupThread((OSThreadQueue *) ((struct Unk020054b8 *) (&v1->mUnk_10c)));
    if ((v1->mUnk_114 & 0x10) != 0) {
        OS_WakeupThreadDirect((OSThread *) v1->mUnk_44);
    }
    OS_RestoreInterrupts(v6);
    if (v4 != 0) {
        v4(v5);
    }
    return v1->mUnk_00->mUnk_00 == 0;
}

s32 func_0200cc88(void) {
    return func_0200c768();
}

// non-matching: size: 88 bytes larger (0x248 vs 0x1f0); 28 words differ (first +0xe0)
void func_0200ca98(s32 a0) {
    struct Unk020c4ca0 *v1;
    s32 v2;
    s32 v3;

    v1 = gAccessState.mUnk_00;
    MI_CpuFill8(&v1->mUnk_18, 0, 0x48);
    v1->mUnk_04 = a0;
    if (a0 == 0) {
        return;
    }
    v2 = 1 << ((a0 >> 8) & 0xff);
    v3 = a0 & 0xff;
    v1->mUnk_18 = v2;
    v1->mUnk_40 = 0xff;
    if (v3 == 1) {
        switch (v2) {
            case 0x200:
                v1->mUnk_20 = 0x10;
                v1->mUnk_24 = 1;
                v1->mUnk_28 = 5;
                v1->mUnk_40 = 0xf0;
                break;
            case 0x2000:
                v1->mUnk_20 = 0x20;
                v1->mUnk_24 = 2;
                v1->mUnk_28 = 5;
                v1->mUnk_40 = 0;
                break;
            case 0x10000:
                v1->mUnk_20 = 0x80;
                v1->mUnk_24 = 2;
                v1->mUnk_28 = 0xa;
                v1->mUnk_40 = 0;
                break;
            default:
                v1->mUnk_04 = 0;
                v1->mUnk_18 = 0;
                gAccessState.mUnk_00->mUnk_00 = 3;
                return;
        }
        v1->mUnk_1c = v1->mUnk_20;
        return;
    }
    if (v3 == 2) {
        switch (v2) {
            case 0x40000:
                v1->mUnk_2c = 0x19;
                v1->mUnk_30 = 0x12c;
                v1->mUnk_3c = 0x12c;
                v1->mUnk_38 = 0x1388;
                v1->mUnk_34 = 0x1388;
                break;
            case 0x80000:
            case 0x100000:
                v1->mUnk_2c = 0x19;
                v1->mUnk_30 = 0x12c;
                v1->mUnk_3c = 0x12c;
                v1->mUnk_38 = 0x1388;
                break;
            default:
                v1->mUnk_04 = 0;
                v1->mUnk_18 = 0;
                gAccessState.mUnk_00->mUnk_00 = 3;
                return;
        }
        v1->mUnk_1c = 0x10000;
        v1->mUnk_20 = 0x100;
        v1->mUnk_24 = 3;
        v1->mUnk_28 = 5;
        return;
    }
    if (v3 == 3 && (v2 == 0x2000 || v2 == 0x8000)) {
        v1->mUnk_20 = v2;
        v1->mUnk_1c = v2;
        v1->mUnk_24 = 2;
        v1->mUnk_40 = 0;
        return;
    }
    v1->mUnk_04 = 0;
    v1->mUnk_18 = 0;
    gAccessState.mUnk_00->mUnk_00 = 3;
}
