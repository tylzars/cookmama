#include "main/code_0206e6a4.h"
#include "code_02006440.h"
#include "code_0200a46c.h"
#include "code_0200a600.h"
#include "code_0200a714.h"
#include "code_0200a85c.h"
#include "code_0200a908.h"
#include "main/code_020166d8.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201c078.h"
#include "main/code_0201c690.h"
#include "main/code_02020c84.h"
#include "main/code_0202ae20.h"
#include "main/code_0202dfd8.h"
#include "main/code_0202ec14.h"
#include "main/code_02053080.h"
#include "main/code_020552c0.h"
#include "main/code_0206c3d4.h"
#include "touch_panel_calibration_and_sampling.h"

struct Unk0206e94cZ data_020befd4 = {{"0", "1", "2", "3", "4", "5", "6", "7", "8", "9"}, " "};
void (*data_02113a18)();
s32 data_02113a1c;
struct Unk020bf1b4 *data_02113a20;

u8 data_02113994;
u8 data_02113998;
struct Unk0211399c data_0211399c;
TPData data_021139b4[5];
struct Unk021139dc data_021139dc;
char data_021139e8[16];
s32 data_021139f8[4];
struct Unk02113a08 data_02113a08;

void func_0206ef28(void) {
    struct Unk0206ef28Z *v1;
    struct Unk020d3328 *v2;
    s32 v3;
    s32 v4;
    s32 v5;

    v1 = GetCurrentTask();
    v2 = func_020197fc();
    if (func_0206cb6c() == 0) {
        return;
    }
    if (v1->mUnk_4c == 0xa) {
        if (v2->mUnk_16 == 4) {
            v2->mUnk_30.mUnk_02 = v2->mUnk_30.mUnk_00;
            if (v1->mUnk_48 == data_02113a20->mUnk_1c) {
                if (v2->mUnk_30.mUnk_00 == v2->mUnk_30.mUnk_01 - 1) {
                    v2->mUnk_30.mUnk_04 = 2;
                }
                func_02019818(0);
            } else {
                v2->mUnk_30.mUnk_04 = 1;
                func_02019818(2);
            }
        } else {
            v3 = v1->mUnk_48;
            v4 = data_02113a20->mUnk_1c;
            if (v3 == v4) {
                func_02019818(0);
            } else {
                v5 = v4 << 3;
                if (v3 >= v5 / 0xa) {
                    func_02019818(1);
                } else {
                    func_02019818(2);
                }
            }
        }
    }
    v1->mUnk_4c = v1->mUnk_4c + 1;
    if (func_02019808() == 3) {
        data_02113a18 = func_02019c34;
        v1->mUnk_10 = 1;
    }
}

void func_0206ed6c(void) {
    struct Unk0206ed6cZ *v1;
    s32 v2;
    s32 v3;
    struct Unk0210bc6c *v4;
    struct Unk020bf1b4 *v5;
    struct Unk020bf1b4 *v6;
    struct Unk020bf1b4 *v7;
    s32 v8;

    v1 = GetCurrentTask();
    v1->mUnk_48 = v1->mUnk_48 + 1;
    v2 = data_02113a1c;
    if (v2 == 3) {
        v3 = v1->mUnk_48 - 1;
        PlaySoundEffect(0x45);
    } else if (v2 == 4 || v2 == 1) {
        v3 = v1->mUnk_48 - 1;
        PlaySoundEffect(0x44);
    } else if (v2 == 5) {
        v3 = v1->mUnk_48 <= 5 ? v1->mUnk_48 - 1 : 0xa - v1->mUnk_48;
        PlaySoundEffect(0x44);
    } else if (v2 == 7 || v2 == 8) {
        v3 = v1->mUnk_48 <= 3 ? v1->mUnk_48 - 1 : 3;
        PlaySoundEffect(0x44);
    } else {
        v3 = v1->mUnk_48 != 1;
        PlaySoundEffect(0x44);
    }
    v4 = CreatePicture(1, &data_02113a8c, 0, v3, 0);
    v5 = data_02113a20;
    v4->mX = v5->mUnk_06 / 2 + 0x68 - v5->mUnk_14 * (v1->mUnk_48 - 1);
    v4->mY = data_02113a20->mUnk_1e + 0x54;
    v4->mPriority = 0x3e - v1->mUnk_48;
    v6 = data_02113a20;
    SetImagePictureRect(v1->mUnk_1c, v6->mUnk_02, v6->mUnk_04, (u16) (v6->mUnk_06 - v6->mUnk_14 * v1->mUnk_48),
                        v6->mUnk_08);
    v7 = data_02113a20;
    v8 = v7->mUnk_0e;
    if (v8 == 0) {
        return;
    }
    SetImagePictureRect(v1->mUnk_20, v7->mUnk_0a, v7->mUnk_0c, (u16) (v8 - v7->mUnk_14 * v1->mUnk_48), v7->mUnk_10);
}

void func_0206ed08(s32 a0, s32 a1, s32 a2) {
    if (data_02113a08.mUnk_00[a0]) {
        return;
    }
    data_02113a08.mUnk_00[a0] = AllocMemory(a1 * 0x14, 0, 0x10);
    data_02113a08.mUnk_00[a0]->mUnk_08 = 0;
    data_02113a08.mUnk_00[a0]->mUnk_0c = a2;
    data_021139f8[a0] = a1;
}

void func_0206ecd8(s32 a0) {
    struct Unk0206eaec *v1;

    v1 = data_02113a08.mUnk_00[a0];
    if (!v1) {
        return;
    }
    FreeMemory(v1);
    data_02113a08.mUnk_00[a0] = 0;
}

void func_0206ecb8(void) {
    s32 v1;

    for (v1 = 0; v1 < 4; v1++) {
        func_0206ecd8(v1);
    }
}

struct Unk0206eaec *func_0206ebf8(s32 a0, u32 a1) {
    struct Unk0206eaec *v1;
    struct Unk0206eaec *v2;

    v1 = data_02113a08.mUnk_00[a0];
    if (v1 == 0) {
        OS_Terminate();
    }
    while (TRUE) {
        if (v1->mUnk_10 == 0) {
            if (v1->mUnk_0c == a1) {
                v1->mUnk_10 = 1;
                break;
            }
            if (v1->mUnk_0c > a1) {
                v2 = func_0206eb90(a0);
                v2->mUnk_00 = v1;
                v2->mUnk_04 = v1->mUnk_04;
                v2->mUnk_08 = v1->mUnk_08 + a1;
                v2->mUnk_0c = v1->mUnk_0c - a1;
                v2->mUnk_10 = 0;
                if (v1->mUnk_04 != 0) {
                    v1->mUnk_04->mUnk_00 = v2;
                }
                v1->mUnk_04 = v2;
                v1->mUnk_0c = a1;
                v1->mUnk_10 = 1;
                break;
            }
        }
        if (v1->mUnk_04 == 0) {
            OS_Terminate();
        }
        v1 = v1->mUnk_04;
    }
    return v1;
}

struct Unk0206eaec *func_0206eb90(s32 a0) {
    struct Unk0206eaec *p;
    s32 i;

    p = data_02113a08.mUnk_00[a0];
    for (i = 1; i < data_021139f8[a0]; i++) {
        if (!p[i].mUnk_00) {
            return &p[i];
        }
    }
    OS_Terminate();
    return 0;
}

void func_0206eaec(struct Unk0206eaec *a0) {
    struct Unk0206eaec *v1;
    struct Unk0206eaec *v2;
    struct Unk0206eaec *v3;
    struct Unk0206eaec *v4;

    a0->mUnk_10 = 0;
    v1 = a0->mUnk_04;
    if (v1 && v1->mUnk_10 == 0) {
        v1->mUnk_00 = 0;
        a0->mUnk_0c = a0->mUnk_0c + a0->mUnk_04->mUnk_0c;
        a0->mUnk_10 = 0;
        a0->mUnk_04 = a0->mUnk_04->mUnk_04;
        v2 = a0->mUnk_04;
        if (v2) {
            v2->mUnk_00 = a0;
        }
    }
    v3 = a0->mUnk_00;
    if (!v3) {
        return;
    }
    if (v3->mUnk_10 != 0) {
        return;
    }
    v3->mUnk_0c = v3->mUnk_0c + a0->mUnk_0c;
    a0->mUnk_00->mUnk_04 = a0->mUnk_04;
    v4 = a0->mUnk_04;
    if (v4) {
        v4->mUnk_00 = a0->mUnk_00;
    }
    a0->mUnk_00 = 0;
}

s32 func_0206eac4(s32 a0) {
    data_021139dc.mUnk_00 = a0;
    data_021139dc.mUnk_04 = 0x5d588b65;
    data_021139dc.mUnk_08 = 0x269ec3;
    return a0;
}

struct Unk021139dc *func_0206eab8(void) {
    return &data_021139dc;
}

void func_0206ea34(s32 a0, struct PictureFiles *a1) {
    struct PictureFileNames b0 = {{1, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER"}};

    if ((a0 & 1) != 0) {
        b0.mSource.mTarget = 1;
        LoadPictureFiles(&b0, a1);
    } else if ((a0 & 2) != 0) {
        b0.mSource.mTarget = 2;
        LoadPictureFiles(&b0, a1);
    }
    LoadFontPalette(a0);
}

void *func_0206e94c(s32 a0, s32 a1) {
    s32 v1;
    s32 v3;
    s32 v2;
    s32 v4;
    s32 v5;

    v1 = a0;
    v2 = 0;
    v3 = 0x2710;
    func_020537c4(data_021139e8, v2, 0x10);
    while (TRUE) {
        v4 = v1 / v3;
        if (v4 == 0) {
            if (v3 == 1 || a1 == 1 || v2 == 1) {
                func_020537b8(data_021139e8, data_020befd4.mUnk_00[0]);
            } else if (a1 == 2) {
                func_020537b8(data_021139e8, data_020befd4.mUnk_28);
            }
        } else {
            func_020537b8(data_021139e8, data_020befd4.mUnk_00[v4]);
            v2 = 1;
        }
        v1 = v1 % v3;
        if (v3 != 1) {
            v5 = v3;
            v3 = v5 / 0xa;
            continue;
        }
        break;
    }
    return data_021139e8;
}

u8 *func_0206e908(void) {
    TPCalibrateParam b0;

    TP_Init();
    if (TP_GetUserInfo(&b0) == 0) {
        OS_Terminate();
    } else {
        TP_SetCalibrateParam(&b0);
    }
    data_02113994 = 0;
    return &data_02113994;
}

u8 *func_0206e8b4(void) {
    TP_RequestAutoSamplingStartAsync(0, 4, data_021139b4, 5);
    TP_WaitBusy(2);
    if (TP_CheckError(2) != 0) {
        OS_Terminate();
    }
    data_02113994 = 1;
    return &data_02113994;
}

void func_0206e77c(void) {
    TPData b0;

    data_0211399c.mUnk_08 = data_0211399c.mUnk_00;
    data_0211399c.mUnk_0a = data_0211399c.mUnk_02;
    data_0211399c.mUnk_0c = data_0211399c.mUnk_04;
    data_0211399c.mUnk_0e = data_0211399c.mUnk_06;
    if (data_02113994 == 0) {
        data_0211399c.mUnk_06 = 0;
        data_0211399c.mUnk_04 = data_0211399c.mUnk_06;
        data_0211399c.mUnk_02 = data_0211399c.mUnk_04;
        data_0211399c.mUnk_00 = data_0211399c.mUnk_02;
        return;
    }
    func_0200a46c(&b0);
    if (b0.mTouch == 0) {
        data_0211399c.mUnk_06 = 0;
        data_0211399c.mUnk_04 = data_0211399c.mUnk_06;
        data_0211399c.mUnk_02 = data_0211399c.mUnk_04;
        data_0211399c.mUnk_00 = data_0211399c.mUnk_02;
    } else {
        if (b0.mValidity != 0) {
            data_0211399c.mUnk_06 = 0;
            data_0211399c.mUnk_04 = data_0211399c.mUnk_06;
            data_0211399c.mUnk_02 = data_0211399c.mUnk_04;
            data_0211399c.mUnk_00 = data_0211399c.mUnk_02;
        } else {
            *(TPData *) &data_0211399c = b0;
        }
    }
    *(TPData *) &data_0211399c.mUnk_10 = *(TPData *) &data_0211399c;
    if (data_0211399c.mUnk_0c == 1) {
        data_0211399c.mUnk_14 = 0;
    }
    func_0206e6a4();
}

struct Unk0211399c *func_0206e770(void) {
    return &data_0211399c;
}

struct Unk021139ac *func_0206e764(void) {
    return (struct Unk021139ac *) &data_0211399c.mUnk_10;
}

void func_0206e6a4(void) {
    s32 v1;
    s32 v2;
    s32 v3;
    s32 v4;
    s32 v5;

    v1 = data_0211399c.mUnk_04;
    data_02113998 = 0;
    if (v1 == 0) {
        return;
    }
    if (data_0211399c.mUnk_0c == 0) {
        return;
    }
    if (data_0211399c.mUnk_06 != 0) {
        return;
    }
    if (data_0211399c.mUnk_0e != 0) {
        return;
    }
    v2 = data_0211399c.mUnk_08;
    v3 = data_0211399c.mUnk_00;
    if (v3 > v2 + 1) {
        data_02113998 |= 8;
    } else if (v3 < v2 - 1) {
        data_02113998 |= 4;
    }
    v4 = data_0211399c.mUnk_0a;
    v5 = data_0211399c.mUnk_02;
    if (v5 > v4 + 1) {
        data_02113998 |= 2;
        return;
    }
    if (v5 < v4 - 1) {
        data_02113998 |= 1;
    }
}
