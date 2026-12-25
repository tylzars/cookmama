#include "main/code_0202c648.h"
#include "code_02000f2c.h"
#include "code_020023b4.h"
#include "code_0200386c.h"
#include "code_02006440.h"
#include "code_020082e8.h"
#include "code_02008ea4.h"
#include "code_020091a8.h"
#include "code_020097ac.h"
#include "code_020098f8.h"
#include "code_02009990.h"
#include "code_02009cc0.h"
#include "code_02009cfc.h"
#include "code_02076fc8.h"
#include "code_02077104.h"
#include "main/code_02000b44.h"
#include "main/code_0201a04c.h"
#include "main/code_0202a2a0.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202d308.h"
#include "main/code_0202dfd8.h"
#include "main/code_0202ec14.h"
#include "main/code_02053080.h"
#include "registers.h"

struct Unk020e8fdc data_020e8fdc[2];

char data_020afa4c[4] = "*";
struct Unk0202c610 *data_020e82a4;
s8 *data_020e82a8;
s8 data_020e834c;
s8 data_020e8350;
s32 data_020e8354;
struct Unk0202e6ac *data_020e8358;
struct Unk0202c610 data_020e82ac[4];
struct Unk020e835c data_020e835c[40];

void func_0202cfb4(s32 a0, s16 a1, s16 a2, s16 a3, void *a4, u8 *a5, s32 a6, s32 a7, s32 a8, s32 a9) {
    s32 k = a0 - 3;
    s16 w = 0;
    u32 n;
    s32 i;
    s32 v1;
    s32 c;
    u8 *p;
    u8 b52[8];

    if (a7 > 8) {
        a7 = 8;
    }
    if (a5 == 0) {
        return;
    }
    func_020537a0((char *) a5);
    n = func_020537a0((char *) a5);
    for (i = 0; a5[i] != 0; i++) {
        if (a5[i] == 0x23 || a5[i] == 0x7e || a5[i] == 0x25) {
            n--;
        }
    }
    if (a8 == 1) {
        p = a5;
        for (i = data_020e8fdc[k].mUnk_00[a9].mUnk_0a; i < n + data_020e8fdc[k].mUnk_00[a9].mUnk_0a; i++) {
            if (*(s8 *) p == 0x69 || *(s8 *) p == 0x20 || *(s8 *) p == 0x2e || *(s8 *) p == 0x27) {
                w += 2;
            }
            p++;
        }
        a1 = w + (a1 - a7 * n / 2 + a7 / 2);
    }
    w = 0;
    v1 = 0;
    for (i = data_020e8fdc[k].mUnk_00[a9].mUnk_0a; i < n + data_020e8fdc[k].mUnk_00[a9].mUnk_0a; i++) {
        if (i >= 0x78) {
            break;
        }
        c = *(s8 *) a5;
        if (c == 0x23 || c == 0x7e || c == 0x25) {
            if (c == 0x23) {
                v1 = 0;
            } else if (c == 0x7e) {
                v1 = 0x142;
            } else {
                v1 = 0xa1;
            }
            a5++;
            i--;
            continue;
        }
        b52[0] = func_0202cf70(a5);
        func_0202ad48(b52, 0, 0xa0);
        data_020e8fdc[k].mUnk_00[a9].mUnk_0c[i].mUnk_10 = func_0202b024(a0, a4, b52[0], -1, 0);
        if (*(s8 *) a5 == 0x69 || *(s8 *) a5 == 0x20 || *(s8 *) a5 == 0x2e || *(s8 *) a5 == 0x27) {
            w += 2;
        }
        func_0202b014(data_020e8fdc[k].mUnk_00[a9].mUnk_0c[i].mUnk_10,
                      (s16) (a1 + a7 * (i - data_020e8fdc[k].mUnk_00[a9].mUnk_0a)) - w, a2, a3);
        if (*(s8 *) a5 == 0x69 || *(s8 *) a5 == 0x20 || *(s8 *) a5 == 0x2e || *(s8 *) a5 == 0x27) {
            w += 2;
        }
        a5++;
        data_020e8fdc[k].mUnk_00[a9].mUnk_0c[i].mUnk_10->mUnk_18 =
            v1 + data_020e8fdc[k].mUnk_00[a9].mUnk_0c[i].mUnk_10->mUnk_18;
        if (a6 >= 0) {
            data_020e8fdc[k].mUnk_00[a9].mUnk_0c[i].mUnk_10->mUnk_1a = 0;
        }
    }
    data_020e8fdc[k].mUnk_00[a9].mUnk_0a += (u16) n;
}

s32 func_0202cf70(u8 *a0) {
    u32 v1;

    v1 = *a0;
    if (v1 >= 0x20 && v1 <= 0x7f) {
        return (v1 - 0x20) & 0xff;
    }
    if (v1 >= 0xbf && v1 <= 0xfc) {
        return ((v1 - 0xbf) & 0xff) + 0x60 & 0xff;
    }
    return 0x60;
}

s32 func_0202cf28(void) {
    s32 v1;
    struct Unk0202e6ac *v2;

    OS_EnableIrqMask(0x40000);
    FS_Init(3);
    v1 = FS_TryLoadTable(0, 0);
    v2 = func_0202e6ac(v1, 0, 0x10);
    data_020e8358 = v2;
    return FS_TryLoadTable(v2, v1);
}

NNSG2dBinaryFileHeader *func_0202cefc(char *a0, s32 a1) {
    NNSG2dBinaryFileHeader *v1;

    v1 = func_0202cdc0(a0, a1);
    if (v1 == 0) {
        return 0;
    }
    while (func_0202cd5c(v1) == 0) {
    }
    return v1;
}

NNSG2dBinaryFileHeader *func_0202cdc0(char *a0, s32 a1) {
    char *v1;
    s32 v2;
    s32 v4;
    char b0[260];

    func_0202cc6c();
    func_020537c4(b0, 0, 0x100);
    func_020537ac(b0, a0);
    v1 = func_02053788(b0, data_020afa4c);
    if (v1 != 0) {
        *v1 = func_0202f6d0() + 0x30;
    }
    v2 = func_0202cc6c();
    if (v2 == -1) {
        OS_Terminate();
    }
    func_020537c4(&data_020e835c[v2], 0, 0x50);
    FS_InitFile((FSFile *) &data_020e835c[v2].mUnk_08);
    if (FS_OpenFile((FSFile *) &data_020e835c[v2].mUnk_08, (char *) b0) != 0) {
        v4 = data_020e835c[v2].mUnk_08.mProp.p.mUnk_08 - data_020e835c[v2].mUnk_08.mProp.p.mUnk_04;
        if (a1 == 0) {
            data_020e835c[v2].mUnk_04 = func_0202e6ac(v4, 0, 0x10);
        } else {
            data_020e835c[v2].mUnk_04 = func_0202e6ac(v4, 0, -0x10);
        }
        FS_ReadFile(&data_020e835c[v2].mUnk_08, data_020e835c[v2].mUnk_04, v4);
        data_020e835c[v2].mUnk_00 = 1;
    }
    return data_020e835c[v2].mUnk_04;
}

NNSG2dBinaryFileHeader *func_0202cd5c(NNSG2dBinaryFileHeader *a0) {
    s32 v1;
    s32 v2;

    v1 = func_0202cc38(a0);
    if (v1 != -1) {
        v2 = (data_020e835c[v1].mUnk_08.mStat & 1) ? 1 : 0;
        if (v2 == 0) {
            FS_CloseFile(&data_020e835c[v1].mUnk_08);
            return a0;
        }
    }
    return 0;
}

void func_0202cd08(void *a0) {
    s32 v1;

    v1 = func_0202cc38(a0);
    if (v1 == -1) {
        return;
    }
    if (data_020e835c[v1].mUnk_04 != 0) {
        func_0202e680(data_020e835c[v1].mUnk_04);
        data_020e835c[v1].mUnk_04 = 0;
    }
    data_020e835c[v1].mUnk_00 = 0;
}

void func_0202cc9c(s32 *a0) {
    s32 v1;

    v1 = func_0202cc38((NNSG2dBinaryFileHeader *) (*a0));
    if (v1 == -1) {
        return;
    }
    if (data_020e835c[v1].mUnk_04 != 0) {
        func_0202e680(data_020e835c[v1].mUnk_04);
        data_020e835c[v1].mUnk_04 = 0;
    }
    *a0 = 0;
    data_020e835c[v1].mUnk_00 = 0;
}

s32 func_0202cc6c(void) {
    struct Unk020e835c *v1;
    s32 v2;

    v1 = data_020e835c;
    v2 = 0;
    do {
        if (v1->mUnk_00 == 0) {
            return v2;
        }
        v2++;
        v1++;
    } while (v2 < 0x28);
    return -1;
}

s32 func_0202cc38(NNSG2dBinaryFileHeader *a0) {
    s32 v2;
    struct Unk020e835c *v1;

    v1 = data_020e835c;
    v2 = 0;
    do {
        if (v1->mUnk_04 == a0) {
            return v2;
        }
        v2++;
        v1++;
    } while (v2 < 0x28);
    return -1;
}

void func_0202cc20(s32 a0) {
    func_0202cbfc(a0);
    func_0202cbd8(a0);
}

void func_0202cbfc(s32 a0) {
    data_020e834c = a0;
    GXx_SetMasterBrightness_(&reg_GX_MASTER_BRIGHT, a0);
}

void func_0202cbd8(s32 a0) {
    data_020e8350 = a0;
    GXx_SetMasterBrightness_(&reg_GXS_DB_MASTER_BRIGHT, a0);
}

void func_0202caf0(void) {
    struct Unk0202caf0Z *v1;
    s32 v2;

    v1 = func_0202f368();
    if (v1->mUnk_1c == 0) {
        data_020e8354 = 1;
        v1->mUnk_1c = 1;
        v1->mUnk_14 = func_0202cac4;
    }
    if (v1->mUnk_22 != 0) {
        v1->mUnk_1c = v1->mUnk_1c + 1;
        if (v1->mUnk_1c % v1->mUnk_22 != 0) {
            return;
        }
    }
    v2 = data_020e8350 - 1;
    data_020e834c = data_020e834c - 1;
    data_020e8350 = v2;
    func_0202ad64(&data_020e834c, -0x10, 0x10);
    func_0202ad64(&data_020e8350, -0x10, 0x10);
    GXx_SetMasterBrightness_(&reg_GX_MASTER_BRIGHT, data_020e834c);
    GXx_SetMasterBrightness_(&reg_GXS_DB_MASTER_BRIGHT, data_020e8350);
    if (data_020e834c <= 0) {
        v1->mUnk_10 = 1;
    }
}

void func_0202cac4(void) {
    data_020e8354 = 0;
    data_020e834c = 0;
    data_020e8350 = 0;
}

s32 func_0202cab4(void) {
    return data_020e8354;
}

s32 func_0202ca14(void) {
    s32 v1;
    s32 v2;
    s32 v3;
    s32 v4;

    v1 = data_020e834c;
    if (v1 < 0x10) {
        data_020e834c = v1 + 1;
    }
    v2 = data_020e8350;
    if (v2 < 0x10) {
        data_020e8350 = v2 + 1;
    }
    func_0202ad64(&data_020e834c, -0x10, 0x10);
    func_0202ad64(&data_020e8350, -0x10, 0x10);
    GXx_SetMasterBrightness_(&reg_GX_MASTER_BRIGHT, data_020e834c);
    GXx_SetMasterBrightness_(&reg_GXS_DB_MASTER_BRIGHT, data_020e8350);
    v3 = data_020e8350;
    v4 = data_020e834c;
    if (v4 >= v3) {
        v4 = v3;
    }
    return v4;
}

s32 func_0202c950(s32 a0) {
    s32 v1;
    s32 v2;
    s32 v3;

    v1 = data_020e834c;
    if (func_0202cab4() == 0) {
        if ((a0 & 1) != 0) {
            v2 = data_020e834c;
            if (v2 > 0) {
                data_020e834c = v2 - 1;
            }
            func_0202ad64(&data_020e834c, -0x10, 0x10);
            GXx_SetMasterBrightness_(&reg_GX_MASTER_BRIGHT, data_020e834c);
            v1 = data_020e834c;
        }
        if ((a0 & 2) != 0) {
            v3 = data_020e8350;
            if (v3 > 0) {
                data_020e8350 = v3 - 1;
            }
            func_0202ad64(&data_020e8350, -0x10, 0x10);
            GXx_SetMasterBrightness_(&reg_GXS_DB_MASTER_BRIGHT, data_020e8350);
            v1 = data_020e8350;
        }
    }
    return v1;
}

void func_0202c918(void) {
    data_020e82a4 = data_020e82ac;
    data_020e82a0 = data_020e82ac;
    data_020e82a8 = &data_020e834c;
}

void func_0202c890(void) {
    s32 v1;
    struct Unk0202c610 *v2;

    G3X_Reset();
    v1 = 0;
    *(volatile s32 *) 0x4000440 = v1;
    *(volatile s32 *) 0x4000454 = v1;
    *(volatile s32 *) 0x4000440 = 2;
    *(volatile s32 *) 0x4000454 = v1;
    v2 = data_020e82ac;
    *(volatile s32 *) 0x4000444 = v1;
    do {
        if (v2->mUnk_00 != 0) {
            func_0202c648(v2);
        }
        v1++;
        v2++;
    } while (v1 < 4);
    *(volatile s32 *) 0x4000448 = 1;
    func_0207713c();
}

static inline void func_0202c648_inline(s16 x, s16 y, s16 z) {
    *(volatile u32 *) 0x400048c = (u32) ((u16) x | ((u16) y << 0x10));
    *(volatile s32 *) 0x400048c = (u16) z;
}

void func_0202c648(struct Unk0202c610 *a0) {
    s16 v8;
    s16 v9;
    s16 v10;
    s16 v11;

    if (func_0202c610(a0) != 0) {
        *(volatile s32 *) 0x40004a4 = (a0->mUnk_1c << 0x10) | ((a0->mUnk_0e << 0x18) | 0xc0);
        v8 = (a0->mUnk_06 - 0x80 << 0xc) / 0x80;
        v9 = (0x60 - a0->mUnk_08 << 0xc) / 0x60;
        v10 = (a0->mUnk_0a - 0x80 << 0xc) / 0x80;
        v11 = (0x60 - a0->mUnk_0c << 0xc) / 0x60;
        switch (a0->mUnk_00) {
            case 1:
                *(volatile s32 *) 0x4000500 = 0;
                *(volatile s32 *) 0x4000480 = a0->mUnk_1e;
                func_0202c648_inline(v8, v9, 0);
                *(volatile s32 *) 0x4000480 = a0->mUnk_20;
                func_0202c648_inline(v10, v11, 0);
                *(volatile s32 *) 0x4000480 = 0;
                func_0202c648_inline(v8, v9, 1);
                *(volatile s32 *) 0x4000504 = 0;
                break;
            case 2:
                *(volatile s32 *) 0x4000500 = 1;
                *(volatile s32 *) 0x4000480 = a0->mUnk_1e;
                func_0202c648_inline(v8, v9, 0);
                *(volatile s32 *) 0x4000480 = a0->mUnk_20;
                func_0202c648_inline(v10, v9, 0);
                *(volatile s32 *) 0x4000480 = a0->mUnk_22;
                func_0202c648_inline(v10, v11, 0);
                *(volatile s32 *) 0x4000480 = a0->mUnk_24;
                func_0202c648_inline(v8, v11, 0);
                *(volatile s32 *) 0x4000504 = 0;
                break;
        }
    }
    if ((a0->mUnk_04 & 4) == 0) {
        return;
    }
    func_0202c5e4(&a0);
}
