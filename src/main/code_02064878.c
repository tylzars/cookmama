#include "main/code_02064878.h"
#include "code_020015b0.h"
#include "code_020084c8.h"
#include "fixed_arctangent.h"
#include "main/code_02000b44.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c690.h"
#include "main/code_02020c84.h"
#include "main/code_0202a2a0.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202c648.h"
#include "main/code_0202d308.h"
#include "main/code_0202dfd8.h"
#include "main/code_0202ec14.h"
#include "main/code_02037b8c.h"
#include "main/code_020517bc.h"
#include "main/code_020590d4.h"
#include "main/code_0205b34c.h"
#include "main/code_02062f34.h"
#include "main/code_02063be0.h"
#include "main/code_0206ce88.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"
#include "registers.h"

struct Unk020d34c4 data_02112a64[1];

void (*data_02112acc)();
s32 data_02112ad0;
struct Unk020d34c4 data_02112ad4;
struct Unk020d34c4 data_02112b3c;

void func_02065420(void) {
    struct Unk020651b4X *v1;
    struct Unk020d3328 *v2;
    s32 v3;
    s32 v4;
    s32 v5;

    v1 = GetCurrentTask();
    v2 = func_020197fc();
    if (v1->mUnk_58 == 0) {
        if (v2->mUnk_16 == 4) {
            v2->mUnk_30.mUnk_02 = v1->mUnk_54;
            v2->mUnk_30.mUnk_04 = 2;
            func_02019818(0);
        } else {
            v3 = v1->mUnk_5c;
            v4 = v1->mUnk_54;
            if (v4 == v3) {
                func_02019818(0);
            } else {
                v5 = v3 << 3;
                if (v4 >= v5 / 0xa) {
                    func_02019818(1);
                } else {
                    func_02019818(2);
                }
            }
        }
    }
    v1->mUnk_58 = v1->mUnk_58 + 1;
    if (func_02019808() == 3) {
        data_02112acc = func_02019c34;
        v1->mUnk_10 = 1;
    }
}

void func_020651b4(void) {
    struct Unk020651b4X *v1;
    s32 v2;
    struct Unk0211399c *v3;
    s32 v4;
    s32 v5;
    s32 v6;
    struct Unk0210bc6c *v7;
    struct Unk0210bc6c *v8;
    struct Unk0210bc6c *v9;
    s32 v10;

    v1 = GetCurrentTask();
    v3 = func_0206e770();
    v2 = v1->mUnk_44;
    if (v2 == 0) {
        if (func_0202acbc(v1->mUnk_1c[1], 0) == 0) {
            return;
        }
        v1->mUnk_44 = 1;
        v1->mUnk_50 = func_02065170(v3->mUnk_00 - 0x80, v3->mUnk_02 - 0x60);
        v1->mUnk_1c[1]->mUnk_06 = 0x7c;
        v1->mUnk_38->mUnk_20 = 1;
        return;
    }
    if (v2 == 1) {
        if (v3->mUnk_04 == 1) {
            v4 = func_02065170(v3->mUnk_00 - 0x80, v3->mUnk_02 - 0x60);
            v1->mUnk_1c[1]->mUnk_10 = v4;
            v5 = v1->mUnk_40;
            v6 = v1->mUnk_50 - v4;
            if (v6 < 0) {
                v6 = -v6;
            }
            v1->mUnk_40 = v5 + v6;
            if (v6 > 0x1999) {
                PlaySoundEffect(0x71);
            }
            if (v1->mUnk_40 >= 0xa0000) {
                v1->mUnk_40 = 0;
                v1->mUnk_1c[1]->mUnk_10 = 0;
                v1->mUnk_44 = 2;
                PlaySoundEffect(0x72);
                if (data_02112ad0 == 1) {
                    func_0202c03c(v1->mUnk_1c[1], 3);
                    func_0202c03c(v1->mUnk_1c[0], 2);
                    v7 = func_0202b024(1, &data_02112ad4, 0, 0, 0x40);
                    v7->mUnk_06 = 0x80;
                    v7->mUnk_08 = 0x60;
                } else {
                    v8 = func_0202b024(1, &data_02112ad4, 0, 0, 0x40);
                    v8->mUnk_06 = 0x78;
                    v8->mUnk_08 = 0x60;
                }
            }
            v1->mUnk_50 = v4;
            return;
        }
        v1->mUnk_1c[1]->mUnk_06 = 0x80;
        v1->mUnk_1c[1]->mUnk_10 = 0;
        v1->mUnk_44 = 0;
        v1->mUnk_38->mUnk_20 = 3;
        return;
    }
    v1->mUnk_58 = v1->mUnk_58 + 1;
    v9 = v1->mUnk_1c[1];
    v9->mUnk_06 = v9->mUnk_06 - 2;
    v10 = v1->mUnk_58 * 0x1f;
    v1->mUnk_1c[1]->mUnk_1a = 0x1f - v10 / 0x20;
    if (v1->mUnk_58 != 0x20) {
        return;
    }
    v1->mUnk_44 = 0;
    v1->mUnk_58 = 0;
    if (data_02112ad0 != 0) {
        v1->mUnk_3c = 5;
        return;
    }
    v1->mUnk_3c = v1->mUnk_3c + 1;
    v1->mUnk_38->mUnk_20 = 4;
}

s32 func_02065170(s32 a0, s32 a1) {
    u32 v1;
    u16 v2;

    v1 = FX_Atan2Idx(a1, a0);
    if (v1 < 0x7800) {
        return 0xf800;
    }
    if (v1 > 0x8800) {
        v2 = 0x800;
    } else {
        v2 = v1 + 0x8000;
    }
    return v2;
}

void func_02064fa4(void) {
    struct Unk020651b4X *v1;
    s32 v2;
    s32 v3;
    struct Unk0211399c *v4;
    s32 v5;
    s32 v8;
    s32 v9;

    v1 = GetCurrentTask();
    v4 = func_0206e770();
    v2 = v1->mUnk_3c;
    v3 = v1->mUnk_44;
    v5 = v2 + 1;
    if (v3 == 0) {
        if (func_0202ac30(v1->mUnk_1c[v5], 0) == 0) {
            return;
        }
        v1->mUnk_44 = 1;
        v1->mUnk_4c = v4->mUnk_02;
        if ((v1->mUnk_3c & 1) == 1) {
            v1->mUnk_1c[v5]->mUnk_08 = 0x62;
        } else {
            v1->mUnk_1c[v5]->mUnk_08 = 0x5c;
        }
        v1->mUnk_38->mUnk_20 = 1;
        return;
    }
    if (v3 == 1) {
        if (v4->mUnk_04 == 1) {
            if ((v2 & 1) == 1) {
                if (v4->mUnk_02 - v1->mUnk_4c <= 0x18) {
                    return;
                }
                PlaySoundEffect(0x72);
                v1->mUnk_44 = 2;
                return;
            }
            if (v1->mUnk_4c - v4->mUnk_02 <= 0x18) {
                return;
            }
            PlaySoundEffect(0x72);
            v1->mUnk_44 = 2;
            return;
        }
        v1->mUnk_1c[v5]->mUnk_08 = 0x60;
        v1->mUnk_44 = 0;
        v1->mUnk_38->mUnk_20 = 3;
        return;
    }
    v1->mUnk_58 = v1->mUnk_58 + 1;
    if ((v1->mUnk_3c & 1) == 1) {
        v1->mUnk_1c[v5]->mUnk_08 += 2;
    } else {
        v1->mUnk_1c[v5]->mUnk_08 -= 2;
    }
    v8 = v1->mUnk_58 * 0x1f;
    v1->mUnk_1c[v5]->mUnk_1a = 0x1f - v8 / 0x20;
    if (v1->mUnk_58 != 0x20) {
        return;
    }
    v1->mUnk_44 = 0;
    v1->mUnk_58 = 0;
    v1->mUnk_3c = v1->mUnk_3c + 1;
    v9 = v1->mUnk_3c;
    if (v9 != 5) {
        v1->mUnk_38->mUnk_20 = v9 + 3;
    }
}

void func_02064d30(void) {
    struct Unk020651b4X *v1;
    struct Unk0211399c *v3;
    s32 v2;
    u16 v4;
    s32 v5;

    v1 = GetCurrentTask();
    v3 = func_0206e770();
    v2 = v1->mUnk_44;
    if (v2 == 0) {
        if (func_0202ac30(v1->mUnk_1c[6], 0) == 0) {
            return;
        }
        v1->mUnk_44 = 1;
        v1->mUnk_48 = v3->mUnk_00;
        v1->mUnk_1c[6]->mUnk_06 = 0x84;
        return;
    }
    if (v2 == 1) {
        if (v3->mUnk_04 == 1) {
            v4 = FX_Atan2Idx(v3->mUnk_02 - 0x60, v3->mUnk_00 - 0x80) + 0x4000;
            if (v4 < 0x3800) {
                v1->mUnk_1c[6]->mUnk_10 = 0xf800;
            } else if (v4 > 0x4800) {
                v1->mUnk_1c[6]->mUnk_10 = 0x800;
            } else {
                v1->mUnk_1c[6]->mUnk_10 = v4 - 0x4000;
            }
            if (v3->mUnk_00 <= v1->mUnk_48) {
                return;
            }
            if (v3->mUnk_00 - v1->mUnk_48 <= 0x18) {
                return;
            }
            if (v4 >= 0x3800 && v4 <= 0x4800) {
                v1->mUnk_1c[6]->mUnk_10 = 0;
                v1->mUnk_44 = 2;
                return;
            }
            v1->mUnk_50 = v4;
            v1->mUnk_44 = 3;
            return;
        }
        v1->mUnk_1c[6]->mUnk_06 = 0x80;
        v1->mUnk_1c[6]->mUnk_08 = 0x60;
        v1->mUnk_1c[6]->mUnk_10 = 0;
        v1->mUnk_44 = 0;
        return;
    }
    if (v2 == 2) {
        v1->mUnk_58++;
        v1->mUnk_1c[6]->mUnk_06 += 2;
        v5 = v1->mUnk_58 * 0x1f;
        v1->mUnk_1c[6]->mUnk_1a = 0x1f - v5 / 0x20;
    } else if (v2 == 3) {
        v1->mUnk_58++;
        v1->mUnk_1c[6]->mUnk_06 = v1->mUnk_58 * ((s16 *) data_0207c53c)[(v1->mUnk_50 >> 4) * 2] * 2 / 0x1000 + 0x80;
        v1->mUnk_1c[6]->mUnk_08 =
            v1->mUnk_58 * -((s16 *) data_0207c53c)[(v1->mUnk_50 >> 4) * 2 + 1] * 2 / 0x1000 + 0x60;
        v5 = v1->mUnk_58 * 0x1f;
        v1->mUnk_1c[6]->mUnk_1a = 0x1f - v5 / 0x20;
    }
    if (v1->mUnk_58 == 0x20) {
        v1->mUnk_44 = 0;
        v1->mUnk_58 = 0;
    }
}

void func_02064cc0(void) {
    struct Unk0205ba0cY *v1;

    v1 = GetCurrentTask();
    v1->mUnk_1c = func_0202b024(1, &data_02112b3c, 0, 0, 0);
    v1->mUnk_1c->mUnk_06 = 0x60;
    v1->mUnk_1c->mUnk_08 = 0x60;
    v1->mUnk_1c->mUnk_1a = 0;
    v1->mUnk_14 = func_02064b7c;
    v1->mUnk_00 = func_02064b8c;
}

void func_02064b8c(void) {
    struct Unk0205ba0cY *v1;
    s32 v2;
    s32 v3;
    s32 v4;

    v1 = GetCurrentTask();
    v2 = v1->mUnk_20;
    if (v2 > 0) {
        if (v2 == 1) {
            v1->mUnk_1c->mUnk_1a = 0;
            v1->mUnk_20 = v1->mUnk_20 + 1;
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
        if ((v2 & 1) == 0) {
            func_0202bda4(v1->mUnk_1c);
            func_0202c03c(v1->mUnk_1c, 1);
            v1->mUnk_1c->mUnk_08 = 0x80;
        } else {
            func_0202bda4(v1->mUnk_1c);
            func_0202c03c(v1->mUnk_1c, 0);
            v1->mUnk_1c->mUnk_08 = 0x48;
        }
        if (v1->mUnk_20 < 6) {
            v1->mUnk_1c->mUnk_06 = 0x80;
        } else {
            v1->mUnk_1c->mUnk_06 = 0x98;
        }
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

void func_02064b7c(struct Unk0205ba0cY *a0) {
    func_0202b1a0(&a0->mUnk_1c);
}

void func_02064ab0(void) {
    struct Unk0202f834Z *v1;
    struct Unk020d3328 *v2;
    s32 v3;

    v1 = GetCurrentTask();
    v2 = func_020197fc();
    data_0211298c = 0;
    if (v2->mUnk_16 == 4) {
        v2->mUnk_30.mUnk_01 = 0xa;
        data_02112990 = 0;
    } else {
        v3 = v2->mUnk_14;
        data_02112990 = v3;
        if (v3 >= 4) {
            data_02112990 = 0;
        }
    }
    func_020649d0();
    func_0206491c();
    AddTask(func_0202caf0, 0xff01);
    AddTask(func_0206e77c, 5);
    AddTask(func_0206e494, 5);
    AddCommonTasks(1);
    AddTask(func_02064878, 0x10);
    v1->mUpdateCallback = func_02064a74;
    v1->mExitCallback = func_02064a58;
    func_0202c1a0(1);
}

void func_02064a74(void) {
    struct Unk0202f834Z *v1;
    void (*v2)();

    v1 = GetCurrentTask();
    v2 = data_0211298c;
    if (v2 != 0) {
        v1->mNextSceneFunc = v2;
        v1->mUpdateCallback = FadeOutToNextScene;
        data_0211298c = 0;
    }
}

void func_02064a58(void) {
    func_0202dd48();
    func_0202b0f0();
    func_020648e8();
}

s32 func_020649d0(void) {
    s32 v1;
    struct Unk02019338 b4 = {
        {3, "data/com/bg/MG_bg02_b00a.NCGR", "data/com/bg/MG_bg02_b00a.NCLR", "data/com/bg/MG_bg02_b01a.NSCR"},
        0,
        0,
        1};

    func_0202c490();
    func_0202c3c4();
    LoadBackground(&b4, 0);
    func_02038554();
    reg_GX_DISPCNT = (reg_GX_DISPCNT & ~0x1f00) | 0x1900;
    G2x_SetBlendAlpha_(&reg_G2_BLDCNT, 0, 8, 0, 0);
    v1 = reg_GX_POWCNT & ~0x8000;
    reg_GX_POWCNT = v1;
    return v1;
}

void func_0206491c(void) {
    struct Unk020226d0 b0[2] = {
        {{0, 0, "data/yama/sp/MG038_sp01.NCBR", "data/yama/sp/MG038_sp01.NCER", "data/yama/sp/MG038_sp01.NANR",
          "data/yama/sp/MG038_sp01.NCLR"}},
        {{0, 0, "data/com/obj/MG_b_ksp01.NCBR", "data/com/obj/MG_b_ksp01.NCER", 0, "data/com/obj/MG_b_ksp01.NCLR"}},
    };

    b0[0].mUnk_00.mUnk_08[0x16] = data_02112990 + 0x30;
    b0[0].mUnk_00.mUnk_0c[0x16] = data_02112990 + 0x30;
    b0[0].mUnk_00.mUnk_10[0x16] = data_02112990 + 0x30;
    b0[0].mUnk_00.mUnk_14[0x16] = data_02112990 + 0x30;
    LoadPictureFiles(&b0[0], &data_02112994);
    LoadPictureFiles(&b0[1], &data_021129fc);
    func_020383bc(0);
    func_0206df2c();
    func_0206ea34(2, data_02112a64);
}

void func_020648e8(void) {
    s32 v2;
    struct Unk020d34c4 *v1;

    v1 = &data_02112994;
    v2 = 0;
    do {
        ReleasePictureFiles(v1);
        v2++;
        v1++;
    } while (v2 < 3);
}

void func_02064878(void) {
    void (**v1)();

    v1 = GetCurrentTask();
    func_02019b4c(data_02112a64);
    AddTask(func_02038288, 0x15);
    if (func_020197fc()->mUnk_16 == 4) {
        func_02038394(0xe10);
    } else {
        func_02038394(0x708);
    }
    func_0206d550(0x26, 5);
    func_020646ec();
    *v1 = func_020645fc;
}
