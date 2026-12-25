#include "main/code_0206aa8c.h"
#include "fixed_arctangent.h"
#include "main/code_02000b44.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201d884.h"
#include "main/code_02020c84.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202dfd8.h"
#include "main/code_0202ec14.h"
#include "main/code_02037b8c.h"
#include "main/code_020517bc.h"
#include "main/code_02055e74.h"
#include "main/code_020590d4.h"
#include "main/code_0206ce88.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"

void (*data_0211337c)();
struct Unk020d34c4 data_02113380;
struct Unk020d34c4 data_021133e8[1];
struct Unk020d34c4 data_02113450[1];

void (*data_020be964[6])() = {func_0206b464, func_0206b3b8, func_0206b364, func_0206b12c, func_0206b090, func_0206b084};

void func_0206b624(void) {
    struct Unk0206b12cW *v1;
    struct Unk0210bc6c *v2;

    v1 = GetCurrentTask();
    v2 = func_0202b024(1, &data_02113380, 0, -1, 0);
    v2->mUnk_06 = 0x80;
    v2->mUnk_08 = 0x60;
    v2->mUnk_0a = 0x3c;
    v1->mUnk_1c = func_0202b024(1, data_021133e8, 6, -1, 0x10);
    v1->mUnk_1c->mUnk_06 = -0x18;
    v1->mUnk_1c->mUnk_08 = 0x80;
    v1->mUnk_1c->mUnk_0a = 0xf;
    v1->mUnk_1c->mUnk_1a = 0;
    v1->mUnk_20 = func_0202b024(1, data_02113450, 0x11, -1, 0);
    v1->mUnk_20->mUnk_06 = 0x80;
    v1->mUnk_20->mUnk_08 = 0x60;
    v1->mUnk_20->mUnk_0a = 0xa;
    v1->mUnk_20->mUnk_1a = 0;
}

void func_0206b5f4(void) {
    void (**v1)();

    v1 = GetCurrentTask();
    if (func_0201e140() != 0) {
        return;
    }
    func_02038384(1);
    *v1 = func_0206b594;
}

void func_0206b594(void) {
    struct Unk0206b12cW *v1;

    v1 = GetCurrentTask();
    data_020be964[v1->mUnk_28]();
    if (v1->mUnk_28 == 4) {
        return;
    }
    if (func_02038374() != 2 && v1->mUnk_28 != 5) {
        return;
    }
    v1->mUnk_34 = 0;
    func_02038384(0);
    v1->mUnk_00 = func_0206b4b8;
}

void func_0206b4b8(void) {
    struct Unk0206b12cW *v1;
    struct Unk020d3328 *v2;
    s32 v3;

    v1 = GetCurrentTask();
    v2 = func_020197fc();
    if (v1->mUnk_34 == 0) {
        if (v2->mUnk_16 == 4) {
            v2->mUnk_30.mUnk_02 = v2->mUnk_30.mUnk_00;
            if (v1->mUnk_30 == 4) {
                if (v2->mUnk_30.mUnk_00 == v2->mUnk_30.mUnk_01 - 1) {
                    v2->mUnk_30.mUnk_04 = 2;
                }
                func_02019818(0);
            } else {
                v2->mUnk_30.mUnk_04 = 1;
                func_02019818(2);
            }
        } else {
            v3 = v1->mUnk_30;
            if (v3 == 4) {
                func_02019818(0);
            } else if (v3 >= 3) {
                func_02019818(1);
            } else {
                func_02019818(2);
            }
        }
    }
    v1->mUnk_34 = v1->mUnk_34 + 1;
    if (func_02019808() == 3) {
        data_0211337c = func_02019c34;
        v1->mUnk_10 = 1;
    }
}

void func_0206b464(void) {
    struct Unk0206b12cW *v1;

    v1 = GetCurrentTask();
    if (v1->mUnk_34 == 0) {
        AddTask(func_0206ac34, 0x11)->mUnk_20 = (struct Unk0206c5e8W *) v1;
        v1->mUnk_34 = 1;
    }
    if (v1->mUnk_2c != 0) {
        v1->mUnk_2c = 0;
        v1->mUnk_34 = 0;
        v1->mUnk_28 = 1;
    }
}

void func_0206b3b8(void) {
    struct Unk0206b12cW *v1;
    s32 v2;
    s32 v3;

    v1 = GetCurrentTask();
    if (v1->mUnk_34 == 0) {
        v1->mUnk_1c->mUnk_1a = 0x10;
    }
    v1->mUnk_34 = v1->mUnk_34 + 1;
    v2 = v1->mUnk_34;
    v3 = data_0207c53c[(v2 << 0xe) / 0x1e >> 4].mUnk_00[0] * 0x58;
    v1->mUnk_1c->mUnk_06 = v3 / 0x1000 - 0x18;
    if (v1->mUnk_34 != 0x1e) {
        return;
    }
    v1->mUnk_34 = 0;
    v1->mUnk_28 = 2;
    v1->mUnk_20->mUnk_1a = 0x1f;
}

void func_0206b364(void) {
    struct Unk0206b12cW *v1;

    v1 = GetCurrentTask();
    if (func_0206e53c() < 0xa) {
        return;
    }
    v1->mUnk_38 = 0;
    v1->mUnk_20->mUnk_1a = 0;
    func_0202bfe4(v1->mUnk_1c, 1);
    PlaySoundEffect(0x3e);
    v1->mUnk_1c->mUnk_1a = 0x1f;
    v1->mUnk_28 = 3;
}

void func_0206b12c(void) {
    struct Unk0206b12cW *v1;
    struct Unk0211399c *v2;
    s32 v3;
    s32 v4;
    s32 v5;
    u32 v6;
    s32 v7;
    s32 v8;
    s32 v9;

    v1 = GetCurrentTask();
    v2 = func_0206e770();
    if (v1->mUnk_34 == 0) {
        v1->mUnk_24->mUnk_20 = v1->mUnk_2c + 4;
    }
    v1->mUnk_34 = v1->mUnk_34 + 1;
    v3 = v1->mUnk_3c;
    if (v3 == 0) {
        if (v2->mUnk_04 != 1) {
            return;
        }
        v5 = (v1->mUnk_2c << 4) + 0x60;
        v4 = v2->mUnk_00;
        if (v4 < v5 - 0x18) {
            return;
        }
        if (v4 > v5 + 0x18) {
            return;
        }
        v6 = v2->mUnk_02;
        if (v6 > 0x30) {
            return;
        }
        if (v6 < 0x20) {
            return;
        }
        v1->mUnk_24->mUnk_20 = 1;
        v1->mUnk_3c = 1;
        v1->mUnk_42 = v2->mUnk_02;
        return;
    }
    if (v3 == 1) {
        if (v2->mUnk_04 != 1) {
            v1->mUnk_3c = 0;
            v1->mUnk_24->mUnk_20 = 3;
            return;
        }
        v8 = (v1->mUnk_2c << 4) + 0x60;
        v7 = v2->mUnk_02;
        if (v7 < v1->mUnk_42) {
            v1->mUnk_3c = 0;
            v1->mUnk_24->mUnk_20 = 3;
            return;
        }
        v9 = v2->mUnk_00;
        if (v9 >= v8 - 0x18 && v9 <= v8 + 0x18) {
            if ((u32) v7 >= 0x98) {
                PlaySoundEffect(0x7d);
                v1->mUnk_3c = 2;
                v1->mUnk_38 = 1;
            }
            v1->mUnk_42 = v2->mUnk_02;
            return;
        }
        v1->mUnk_3c = 0;
        v1->mUnk_24->mUnk_20 = 3;
        return;
    }
    v1->mUnk_34 = 0;
    v1->mUnk_3c = 0;
    v1->mUnk_38 = 0;
    func_0202bda4(v1->mUnk_1c);
    StopSound(0x3e);
    func_0202c03c(v1->mUnk_1c, 6);
    v1->mUnk_1c->mUnk_1a = 0x10;
    v1->mUnk_28 = 2;
    v1->mUnk_2c = v1->mUnk_2c + 1;
    if (v1->mUnk_2c == 5) {
        v1->mUnk_2c = 0;
        v1->mUnk_30 = v1->mUnk_30 + 1;
        if (v1->mUnk_30 == 4) {
            v1->mUnk_28 = 4;
        } else {
            v1->mUnk_20->mUnk_1a = 0x1f;
        }
        return;
    }
    v1->mUnk_20->mUnk_1a = 0x1f;
}

void func_0206b090(void) {
    struct Unk0206b12cW *v1;
    s32 v2;
    s32 v3;

    v1 = GetCurrentTask();
    if (v1->mUnk_34 == 0) {
        v1->mUnk_1c->mUnk_1a = 0x10;
    }
    v1->mUnk_34 = v1->mUnk_34 + 1;
    v2 = v1->mUnk_34;
    v3 = data_0207c53c[(v2 << 0xe) / 0x1e >> 4].mUnk_00[0] * 0x58;
    v1->mUnk_1c->mUnk_06 = 0x40 - v3 / 0x1000;
    if (v1->mUnk_34 == 0x1e) {
        v1->mUnk_34 = 0;
        v1->mUnk_28 = 5;
    }
}

void func_0206b084(void) {
    GetCurrentTask();
}

void func_0206af60(void) {
    struct Unk0206af00X *v1;
    s32 v2;
    s32 v3;
    s32 v4;

    v1 = GetCurrentTask();
    v1->mUnk_1c = func_0202b024(1, data_02113450, 0, -1, 0);
    v1->mUnk_20 = func_0202b024(1, data_02113450, 1, -1, 0);
    v2 = v1->mUnk_28;
    if (v2 >= 4) {
        v2 -= 4;
        v3 = 8;
        v4 = 0x20;
    } else {
        v3 = 4;
        v4 = 0x10;
    }
    v1->mUnk_1c->mUnk_06 = v4 * ((s16 *) data_0207c53c)[(u16) ((v2 << 0x10) / v3) >> 4 << 1] / 0x1000 + 0x80;
    v1->mUnk_1c->mUnk_08 = v4 * ((s16 *) data_0207c53c)[((u16) ((v2 << 0x10) / v3) >> 4 << 1) + 1] / 0x1000 + 0x60;
    v1->mUnk_1c->mUnk_0a = 0x28;
    v1->mUnk_20->mUnk_06 = v1->mUnk_1c->mUnk_06;
    v1->mUnk_20->mUnk_08 = v1->mUnk_1c->mUnk_08;
    v1->mUnk_20->mUnk_0a = 0x32;
    v1->mUnk_00 = func_0206af00;
}

void func_0206af00(void) {
    struct Unk0206af00X *v1;
    struct Unk0210bc6c *v2;

    v1 = GetCurrentTask();
    v2 = v1->mUnk_1c;
    if (0x10000 - FX_Atan2Idx(v2->mUnk_08 - 0x60, v2->mUnk_06 - 0x80) > v1->mUnk_24->mUnk_38) {
        return;
    }
    func_0202c03c(v1->mUnk_1c, 3);
    func_0202c03c(v1->mUnk_20, 4);
    v1->mUnk_00 = func_0206add4;
}

void func_0206add4(void) {
    struct Unk0206af00X *v1;
    s32 v3;
    struct Unk0206b12cW *v2;
    s32 v4;
    s32 v5;
    s32 v6;
    s32 v7;

    v1 = GetCurrentTask();
    v2 = v1->mUnk_24;
    v3 = 0;
    if (v2->mUnk_28 < 3) {
        return;
    }
    if (v2->mUnk_38 == 0) {
        return;
    }
    v4 = v2->mUnk_2c;
    switch (v4) {
        case 0:
            if (v1->mUnk_28 == 0xa) {
                v3 = 1;
            }
            break;
        case 1:
            v5 = v1->mUnk_28;
            if (v5 == 9 || v5 == 3 || v5 == 0xb) {
                v3 = 1;
            }
            break;
        case 2:
            v6 = v1->mUnk_28;
            if (v6 == 8 || v6 == 2 || v6 == 0 || v6 == 4) {
                v3 = 1;
            }
            break;
        case 3:
            v7 = v1->mUnk_28;
            if (v7 == 7 || v7 == 1 || v7 == 5) {
                v3 = 1;
            }
            break;
        case 4:
            if (v1->mUnk_28 == 6) {
                v3 = 1;
            }
            break;
    }
    if (v3 == 0) {
        return;
    }
    func_0202c03c(v1->mUnk_1c, v2->mUnk_30 * 3 + 6);
    func_0202c03c(v1->mUnk_20, v1->mUnk_24->mUnk_30 * 3 + 7);
    v1->mUnk_00 = func_0206add4;
}

void func_0206ad64(void) {
    struct Unk0206ac78Y *v1;

    v1 = GetCurrentTask();
    v1->mUnk_1c = func_0202b024(1, &data_02113380, 7, -1, 0);
    v1->mUnk_1c->mUnk_06 = 0x60;
    v1->mUnk_1c->mUnk_08 = 0x60;
    v1->mUnk_1c->mUnk_1a = 0;
    v1->mUnk_20 = 2;
    v1->mUnk_00 = func_0206ac78;
}

void func_0206ac78(void) {
    struct Unk0206ac78Y *v1;
    s32 v2;
    s32 v3;
    s32 v4;

    v1 = GetCurrentTask();
    v2 = v1->mUnk_20;
    if (v2 != 0) {
        if (v2 == 1) {
            v1->mUnk_1c->mUnk_1a = 0;
            v1->mUnk_20 = 2;
            return;
        }
        if (v2 == 3) {
            v1->mUnk_24 = 0;
            v1->mUnk_20 = 0;
            return;
        }
        if (v2 < 4) {
            return;
        }
        v1->mUnk_1c->mUnk_06 = (v2 - 4 << 4) + 0x60;
        v1->mUnk_24 = 0;
        v1->mUnk_20 = 0;
        return;
    }
    v1->mUnk_24 = v1->mUnk_24 + 1;
    if (v1->mUnk_24 >= 0x20) {
        v1->mUnk_24 = 0;
    }
    v3 = v1->mUnk_24 << 0xf;
    v4 = data_0207c53c[v3 / 32 >> 4].mUnk_00[0] * 0x1f;
    v1->mUnk_1c->mUnk_1a = v4 / 0x1000;
}

void func_0206ac34(void) {
    void (**v1)();

    v1 = GetCurrentTask();
    func_0206d914(0, &data_02113380, 0xe0, 0x20, 4);
    *v1 = func_0206abe4;
}

void func_0206abe4(void) {
    struct Unk0206abe4Z *v1;

    v1 = GetCurrentTask();
    if (func_02038374() == 0) {
        return;
    }
    if (func_0206d7c8() != 0) {
        return;
    }
    PlaySoundEffect(0x40);
    AddTask(func_0206ab88, 0x11)->mUnk_20 = v1->mUnk_20;
    v1->mUnk_10 = 1;
}

void func_0206ab88(void) {
    struct Unk0206aa8cX *v1;

    v1 = GetCurrentTask();
    v1->mUnk_1c = func_0202b024(1, data_021133e8, 0, 0, 0);
    v1->mUnk_1c->mUnk_06 = 0xd0;
    v1->mUnk_1c->mUnk_08 = 0x60;
    v1->mUnk_00 = func_0206aa8c;
}

void func_0206aa8c(void) {
    struct Unk0206aa8cX *v1;
    s32 v2;
    const struct Unk0207c53c *v3;
    s32 v4;
    s32 v5;

    v1 = GetCurrentTask();
    v1->mUnk_24 = v1->mUnk_24 + 1;
    v2 = v1->mUnk_24;
    v1->mUnk_20->mUnk_38 = (v2 << 0x10) / 0x78;
    v3 = data_0207c53c;
    v4 = v3->mUnk_00[((u16) v1->mUnk_20->mUnk_38 >> 4 << 1) + 1] * 0x30;
    v1->mUnk_1c->mUnk_06 = v4 / 0x1000 + 0xa0;
    v5 = v3->mUnk_00[(u16) v1->mUnk_20->mUnk_38 >> 4 << 1] * 0x30;
    v1->mUnk_1c->mUnk_08 = 0x60 - v5 / 0x1000;
    if (v1->mUnk_24 != 0x78) {
        return;
    }
    StopSound(0x40);
    v1->mUnk_20->mUnk_2c = 1;
    func_0202b1a0(&v1->mUnk_1c);
    v1->mUnk_10 = 1;
}
